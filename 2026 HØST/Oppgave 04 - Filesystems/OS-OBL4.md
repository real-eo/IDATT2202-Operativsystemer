# OBL4-OS

## 1. File systems
### 1. Two factors that are important in the design of a file system
The two most important factors are performance and reliability. They pull in opposite directions, so every design has to balance them.

Performance is about how many I/Os a workload generates. The file system sits between the application and a block device that is orders of magnitude slower. The block size is the central trade-off. Large blocks give good sequential throughput and fewer metadata entries. They also waste space through internal fragmentation, because a 1-byte file still consumes a whole block. Small blocks reduce that waste, but they multiply the metadata and the number of I/Os. The allocation policy decides whether a file ends up contiguous or scattered. A contiguous file is fast to read sequentially. A scattered file is fast for random access, but it needs compaction over time. Caching and read-ahead hide latency. The directory structure decides whether a lookup is a linear scan, a B-tree descent, or a hash probe.

Reliability is about surviving a crash at any instant. A power loss or a kernel panic can happen in the middle of an update. The file system must still come back to a consistent state. That drives journaling or copy-on-write, checksums, atomic metadata updates, write ordering, and fsck. Every one of those costs extra writes. The design therefore has to choose where on the performance and durability spectrum it wants to sit. ext4 exposes that choice directly through `data=ordered`, `data=writeback`, and `data=journal`.

Space efficiency, scalability, security, and compatibility are secondary factors. They are still what separates a general-purpose file system from a special-purpose one.

### 2. Examples of file metadata
Metadata is everything about a file except its contents. In an inode-based file system such as ext4 it covers several groups of information.

The first group is name and location. It holds the directory entry name, the inode number, and the block pointers or extents that map logical offsets to physical blocks.

The second group is type and size. It holds the file type, which can be a regular file, a directory, a symlink, a device, a socket, or a FIFO. It also holds the logical size in bytes and the number of blocks actually allocated.

The third group is ownership and access. It holds the owner UID, the group GID, the permission bits, the setuid, setgid, and sticky bits, ACLs, and extended attributes.

The fourth group is timestamps. It holds `atime` for the last access, `mtime` for the last data modification, `ctime` for the last inode change, and on some file systems `crtime` for creation.

The fifth group is link count and flags. It holds the number of directory entries that point at the inode, plus flags such as immutable and append-only, the inode generation number, and checksums. NTFS adds the MFT record number, the sequence number, and the alternate data streams.

## 2. Files and directories

### 1. Fast File System (FFS) like Linux's ext4

#### Hard link versus soft link
A hard link is a directory entry whose name maps directly to an inode number. It is not a copy. The inode and the data blocks are shared, and the inode's link count records how many directory entries point at it. All hard links to a file are equal, so there is no original. The data is freed only when the last name is removed and the count reaches zero. A hard link cannot cross a file system boundary, because an inode number is only unique within one file system. On Linux it also cannot be created for a directory, because that would create cycles that `fsck` cannot resolve.

A soft link is a separate file with its own inode. Its data is a pathname string. It is a pointer by name, not by inode, so the kernel re-resolves the path on every access. The link can therefore cross file systems, point to a directory, and dangle when the target disappears. `lstat` shows the link itself, while `stat` follows it.

The length of the content of a soft link is the length of the target pathname in bytes, excluding the terminating NUL. `stat` reports it as `st_size`. A link to `/tmp/myfolder` is $13$ bytes. In ext4 a target of at most $60$ bytes is stored inline in the inode's `i_block` area. That is called a fast symlink, and no data block is allocated. A longer target gets a data block of its own.

#### The minimum number of references for a folder
The minimum is $2$. Every directory contains a `.` entry that points back to itself. It also has one entry in its parent directory that names it. Those are two hard links to the same inode, so the count can never drop below two for a live directory.

The count grows with subdirectories. Each subdirectory contributes a `..` entry that is a hard link to its parent. A directory with $n$ subdirectories therefore has $2 + n$ references. The root directory is the exception. It has no parent entry, and its `..` points to itself.

#### A folder with five subfolders
With five subdirectories the count is $2 + 5 = 7$. That is the `.` entry, the entry in the parent, and one `..` from each of the five children.

```sh
loginstud04:~$ mkdir -p /tmp/myfolder/{a,b,c,d,e}
loginstud04:~$ ls -ld /tmp/myfolder
drwxr-xr-x 7 reale reale 4096 Nov 15 18:02 /tmp/myfolder
```

>[!NOTE]
>The second column of `ls -ld` is the link count, and it reads $7$ as predicted. Removing one subdirectory drops it to $6$.

#### How spatial locality is achieved in FFS
FFS introduced the cylinder group, which is called a block group in ext2, ext3, and ext4. The disk is divided into groups. Each group has its own copy of the superblock, an inode bitmap, a block bitmap, and a slice of the inode table. Locality then comes from two placement policies. Both exploit the fact that a seek and a rotational delay cost far more than a block transfer.

Block placement keeps a file's data blocks in the same group as its inode. Consecutive blocks are placed close together, ideally in the same cylinder, so a sequential read stays within one track and pays no seek. FFS also spreads a single large file across several cylinders once it has consumed a threshold of the group. That stops one file from monopolizing a group and starving the files that live there. A small fraction of each group is reserved for future allocation. That keeps locality intact as the disk fills, instead of forcing every new block into the last free group.

Inode placement puts a new directory in a group with a low ratio of directories to free inodes and free blocks. It also puts the inodes of the files inside a directory in the same group as the directory. The result is that `ls` reads one contiguous region of the inode table. The data blocks of those files are physically nearby, so listing a directory and opening its files costs a handful of seeks instead of one per file.

ext4 keeps the block-group structure and adds extents, the multi-block allocator `mballoc`, delayed allocation, and the Orlov allocator. The Orlov allocator spreads directories across groups, but it keeps each file close to its parent directory. Delayed allocation helps locality because the allocator sees the whole write. It can then place the write as one contiguous run instead of deciding block by block.

### 2. NTFS - flexible tree with extents

#### Resident versus non-resident attributes
NTFS does not have a fixed inode layout. Every file is a set of attributes stored in a record in the Master File Table. Each attribute header carries a flag saying whether its value is resident or non-resident.

A resident attribute stores its value directly inside the MFT record, in the space that follows the header. This is used for small values. Examples are the standard information with timestamps and flags, the file name, the security descriptor, and small data streams that fit in the few hundred bytes left in a $1$ KiB record. The benefit is that one read of the MFT record returns both the metadata and the data. There is no separate allocation and no runlist to interpret.

A non-resident attribute stores only a runlist in the MFT record. The runlist is a list of (VCN, LCN, length) triples that map virtual cluster numbers to logical cluster numbers. The record also holds the allocated size, the real size, and the initialized size. The actual data lives in clusters elsewhere on the volume. This is used for large data and for any attribute that outgrows the record.

The distinction matters because the MFT record is fixed size. When a resident attribute grows past the free space, NTFS converts it to non-resident and moves the value out. When it shrinks, it can be converted back. A file can also have several non-resident attributes at once. That is how alternate data streams and sparse files are represented. The runlist itself becomes non-resident when it is too long to fit.

#### The benefits of NTFS-style extents
The three schemes differ in the unit they map. FAT maps one cluster per entry. FFS maps one block per pointer. An extent maps one contiguous run per descriptor.

```txt
FAT:    file -> [c17] -> [c4] -> [c91] -> ...                 one entry per cluster
FFS:    inode -> [d0..d11] -> [indirect] -> [double] -> ...   one pointer per block
ext4:   inode -> extent { logical 0, length 262144, physical 8192 }   one descriptor per run
```

| | FAT | FFS / ext2 | ext4 extents |
|---|---|---|---|
| Unit of mapping | one cluster per FAT entry | one block per pointer | one contiguous run per extent |
| Metadata for a contiguous $1$ GiB file | $262144 \times 4$ B $= 1$ MiB | $262144 \times 4$ B $= 1$ MiB, in $257$ pointer blocks | one $12$ B descriptor |
| Finding the data | follow the chain, one hop per cluster | walk the indirect tree | read one descriptor |
| Contiguity | none guaranteed | allocator tries, but per block | explicit, and the allocator can reserve large runs |
| Maximum file size | $4$ GiB (FAT32) | limited by the pointer tree and 32-bit block numbers | 64-bit, effectively unlimited |

The first consequence is that metadata size scales with fragmentation, not with file size. A fully contiguous $1$ GiB file needs one extent, so the block map fits in the inode and is read with it. FAT and FFS need about $1$ MiB of mapping information for the same file. That is extra I/O before the first data byte is read.

The second consequence is fewer I/Os to locate data. Following a FAT chain is a dependent read per cluster. Walking a triple-indirect tree costs several pointer-block reads. An extent is a single descriptor, so the read can be issued immediately and the whole run can be read with one large request.

The third consequence is that the allocator can be contiguity-aware. Because a run is described as a unit, the file system can reserve a large contiguous region up front with `fallocate` and describe it cheaply. That is what makes sequential throughput and low fragmentation achievable on a nearly full disk.

The fourth consequence is that sparse files and holes are cheap. An extent can be marked uninitialized or absent, so a hole costs one descriptor instead of a chain of zero blocks.

The fifth consequence is that it scales to large volumes. A 64-bit extent descriptor covers runs far beyond the 32-bit cluster numbers of FAT32. The depth of the mapping structure also stops growing with file size.

### 3. How copy-on-write guards against data corruption
Copy-on-write means that live data is never overwritten in place. When a block is to be modified, the file system allocates a new block and writes the new contents there. It then updates the pointer in the parent node to reference the new block. The old block is freed only after the new tree is committed. The same rule applies recursively up to the root of the tree. A write to one data block therefore produces a new path of metadata blocks from that block to the root.

```txt
      old version                       new version
   root -> A -> B                  root' -> A' -> B'
                \                                 \
                 C  <-- shared, never modified     C
```

The protection comes from the fact that the on-disk state is always a complete, consistent tree.

Atomic commit is the first part. The switch from the old tree to the new one is a single pointer write, which is the root pointer in the superblock. A crash before that write leaves the old tree intact. A crash after it leaves the new tree intact. There is no intermediate state in which half the update is visible. The file system can therefore be mounted immediately without replaying a journal.

Torn writes are harmless is the second part. If a power failure tears a write to a new block, that block is not yet referenced by anything. The damage is invisible, and the old version is still valid. In an in-place file system the same torn write would corrupt live data.

Checksums make corruption detectable and repairable is the third part. COW file systems such as ZFS and btrfs store a checksum of each child block in its parent. A corrupted block is detected when it is read. The parent still points at a valid version or a replica, so the block can be reconstructed. The checksum tree is self-validating, so a bad block cannot silently propagate into the file.

Snapshots are free and consistent is the fourth part. Old blocks are never modified, so a snapshot is just a saved root pointer. That gives a point-in-time image that can be used to roll back after a bad upgrade, a ransomware attack, or an application that wrote garbage.

No RAID write hole is the fifth part. In RAID 5 and RAID 6 an interrupted partial-stripe update can leave parity inconsistent with data. COW never overwrites a stripe in place, so a stripe is either entirely old or entirely new. The parity stays consistent.

The costs are real. New blocks are allocated elsewhere, so a COW file system fragments more than an in-place one. Each write costs the data block plus the metadata path plus the deferred free of the old blocks. The free-space accounting must itself be transactional. COW also protects consistency, not availability. It does not help against a failed disk, so it is a complement to redundancy and backups rather than a replacement.

## 3. Security

### 1. Authentication

#### Why hash passwords with a unique salt
A salt is a random value generated per user and regenerated on every password change. It is stored next to the hash. It does not need to be secret, because its only job is to be unique.

Without a salt the same password always produces the same hash. An attacker who steals the password database can then precompute a rainbow table once and look up every hash in it. The table is built once and amortized over every account in every database the attacker ever steals. With a unique salt the hash is computed over the salt concatenated with the password. The attacker must then run the hash function separately for each user. A precomputed table would have to be rebuilt per salt, which costs exactly as much as brute-forcing that one password. The attack cost therefore scales with the number of users instead of with the size of the password space.

Salting also hides equality. Two users who choose the same password get different hashes. The attacker cannot tell that they share a password, and cannot crack one hash and apply it to many accounts. The salt must be long enough to make collisions unlikely, where $16$ bytes is typical. It must also come from a cryptographically secure random source.

What a salt does not do is slow down a targeted attack on one account. That is the job of a deliberately slow key-derivation function such as bcrypt, scrypt, Argon2, or PBKDF2 with a high iteration count. A pepper can be added on top. It is a secret key stored outside the database, so a stolen database alone is not enough to mount an offline attack.

#### Updating the password database without permissions
The password database `/etc/shadow` is owned by root and mode `0640` or `0600`. An ordinary user can therefore neither read nor write it. The mechanism that lets a user change their own password is the setuid root bit on `/usr/bin/passwd`.

```sh
loginstud04:~$ ls -l /usr/bin/passwd
-rwsr-xr-x 1 root root 68208 Nov 15 18:02 /usr/bin/passwd
```

The `s` in the owner's execute position means that when any user executes the file, the kernel sets the process's effective UID to the file owner, which is root. That holds for the lifetime of the process. The program therefore runs with root privileges and can write `/etc/shadow`, even though the user who invoked it cannot. The program asks for the old password and verifies it against the stored hash, so a user cannot change another user's password. It reads the new password twice with terminal echo disabled and checks its quality. It computes a new salted hash with a slow KDF. It locks the database with `lckpwdf`, writes the new entry, and unlocks. Finally it drops privileges and exits.

The caveats all follow from the fact that the entire program runs as root. Any bug is a root compromise. A buffer overflow, a format-string bug, a path traversal, or an unchecked environment variable in a setuid program gives the attacker root. Setuid programs must therefore be small and audited, and they must drop privileges as early as possible. They must not trust the environment, the locale, or the terminal.

The setuid bit is also a permanent attack surface. Any local user can run the program at any time, so every input path must be validated. Concurrency and crash safety matter as well. Two simultaneous `passwd` runs can race on the file. A crash in the middle of a write can truncate or corrupt `/etc/shadow` and lock every user out. The program must therefore lock the database and write atomically with a temporary file plus `rename`.

Secrets must not leak either. The password must not appear on the command line where `ps` can see it, in the environment, in a core dump, or in swap. The buffer should be zeroed after use. Modern systems also delegate the policy to PAM, whose modules run as root. A misconfigured PAM stack is a root hole just as surely as a bug in `passwd` itself. The mechanism is fragile too. Mounting the file system with `nosuid` or clearing the bit silently disables password changes for everyone. Finally it only protects against non-root users, since root can write the file directly.

The least-privilege alternative is a small privileged daemon or a polkit action. It exposes only the narrow "change my own password" operation over a socket. The privileged code is then a few hundred lines instead of a full program that parses user input.

### 2. Software vulnerabilities

#### The problem with `gets()`
`gets(char *s)` reads a line from `stdin` into `s` until a newline or EOF. It has no way to know how large `s` is. It cannot bound the number of characters it writes, so a line longer than the destination buffer overflows it and overwrites whatever follows in memory. On the stack that means the saved frame pointer and the saved return address. The attacker controls those bytes completely. The classic exploit is to overwrite the return address with the address of injected shellcode or of a ROP gadget. The function also cannot distinguish EOF from an empty line. It is impossible to use safely, which is why it was removed from C11 and is deprecated in C99. Compilers emit a warning, and some libc implementations abort on it.

```c
char buf[64];
gets(buf);              // a 100-byte line overwrites 36 bytes past buf
```

The safe alternative is `fgets`. It takes the buffer size and never writes more than `size - 1` characters plus the NUL terminator.

```c
char buf[64];
if (fgets(buf, sizeof buf, stdin) == NULL) {
    /* EOF or error */
}
```

The caveats are that `fgets` stops at a newline, which it keeps in the buffer, or at `size - 1` characters. A long line is therefore split across calls, and the remainder stays in the stream. The caller must check the return value and strip the trailing newline. `getline` is the better choice when the line length is unknown, since it allocates and grows the buffer itself. `scanf` with an explicit width such as `%63s` also works, but the width must be kept in sync with the buffer size by hand.

#### Why a microkernel is statistically more secure than a monolithic kernel
The argument is about the size and privilege of the trusted computing base. That is the code that runs in kernel mode and that a bug can turn into full control of the machine.

The first point is a much smaller TCB. A microkernel keeps only the minimal mechanisms in kernel mode, which are address-space management, thread scheduling, and IPC. That is typically tens of thousands of lines, where seL4 is around $10$k lines. A monolithic kernel such as Linux contains tens of millions of lines, including every driver, file system, and network stack. The number of exploitable bugs grows with the amount of code. A smaller TCB therefore has fewer attack surfaces, and it is small enough to be formally verified. seL4 carries a machine-checked proof of functional correctness and integrity.

The second point is least privilege and isolation. Drivers, file systems, and network stacks run as unprivileged user-space servers, each in its own address space. A bug in a driver crashes or compromises only that server, not the whole system, and the kernel can restart it. Drivers account for the majority of kernel vulnerabilities, so this removes most of the risk. In a monolithic kernel the same bug runs in ring 0 with access to all physical memory.

The third point is a narrow interface. The kernel exposes a small, well-defined API of IPC plus a few object operations. The boundary that untrusted code can cross is therefore narrow and auditable. A monolithic kernel exposes hundreds of system calls plus `ioctl` paths. Each of those is an entry point that must validate its arguments.

The fourth point is fault isolation and recovery. A failed server can be restarted without rebooting. A compromised server cannot read another server's memory, because the MMU and the kernel's capability system enforce isolation.

The word statistically is doing real work here, because the claim is empirical and not a proof. Most kernel vulnerabilities are found in drivers and less-audited subsystems, so moving them out of ring 0 removes most of the risk. It does not remove all of it. The IPC path is performance-critical and must itself be correct. A bug in the microkernel is still fatal. The user-space servers still parse untrusted input and must be hardened. Historically IPC overhead also made microkernels slower, which is why the argument is about security rather than about performance.