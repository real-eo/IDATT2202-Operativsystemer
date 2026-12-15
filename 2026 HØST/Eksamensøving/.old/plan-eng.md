# 1. What you need to know

## Module 1 - Introduction (Ch. 1)
- [ ] What an OS is: **abstraction**, **multiplexing**, **isolation**
- [ ] Why isolation is necessary (buggy/malicious code must not be able to take down the system)
- [ ] **Policy vs. mechanism** - why they are separated
- [ ] OS structures: monolithic, microkernel, layered, modular, hybrid - pros/cons

## Module 2 - The kernel abstraction (Ch. 2)
- [ ] The process concept, PCB, the running/ready/blocked states
- [ ] **Dual-mode** (ring 0/ring 3), privileged instructions
- [ ] Mode transfer: interrupt vs. trap vs. exception
- [ ] Safe user $\rightarrow$ kernel transition: separate kernel stack, trap table, validation, copy-in/copy-out
- [ ] System call implementation (arguments in registers, return value, `sysret`/`iret`)
- [ ] `fork` / `execve` / `exit` / `wait` - precise semantics
- [ ] **Upcall** (signals, scheduler activations)
- [ ] Boot sequence: firmware $\rightarrow$ bootloader $\rightarrow$ kernel $\rightarrow$ `init`
- [ ] Virtual machines: trap-and-emulate, sensitive instructions, VT-x/EPT

## Module 3 - The programming interface (Ch. 3)
- [ ] Process management: `fork`, `exec`, `wait`, `exit`, `getpid`
- [ ] I/O: fd, `open`/`read`/`write`/`close`/`lseek`/`dup`/`dup2`
- [ ] fd $\rightarrow$ open file description $\rightarrow$ inode (three levels, sharing and offset)
- [ ] Shell: fork+exec+wait, pipes, redirection, `waitpid`
- [ ] IPC: pipe, socket, shared memory, message queue, signal - cost and hazards
- [ ] Why IPC is expensive compared to function calls / threads

## Module 4 - Threads (Ch. 4)
- [ ] Thread vs. process: shared vs. private state
- [ ] **TCB** - why one per thread
- [ ] `pthread_create` / `pthread_join` / `pthread_exit` / `pthread_detach`
- [ ] The thread life cycle
- [ ] User-level vs. kernel-level threads, many-to-many
- [ ] Cooperative vs. preemptive threading
- [ ] Multithreading vs. multiprocessing - when to choose which
- [ ] **Amdahl's law**

## Module 5 - Synchronisation (Ch. 5)
- [ ] Race condition, critical section, entry/exit/remainder
- [ ] Three requirements: **mutual exclusion, progress, bounded waiting**
- [ ] Atomic instructions: test-and-set, exchange, compare-and-swap
- [ ] Spinlock vs. blocking lock - when to choose which
- [ ] Mutex (ownership)
- [ ] **Condition variables**: wait/signal/broadcast, Mesa semantics, `while` loop
- [ ] **Semaphores**: P/V, binary vs. counting
- [ ] Monitor
- [ ] Producer–consumer / bounded buffer (both semaphores and mutex+CV)
- [ ] Readers–writers (three variants)
- [ ] Lost wakeup, spurious wakeup, barging
- [ ] Why semaphores are "harmful" compared to mutex+CV

## Module 6 - Multi-object synchronisation (Ch. 6)
- [ ] Lock contention, cache-line ping-pong, **false sharing**, memory ordering/fences
- [ ] Lock design patterns: coarse vs. fine-grained, lock ordering, lock hierarchy
- [ ] **MCS lock** (FIFO queue, O(1) per acquisition)
- [ ] **RCU** (read-copy-update, grace period)
- [ ] Deadlock vs. starvation vs. livelock
- [ ] **Coffman's four conditions**
- [ ] Prevention / avoidance / detection / recovery
- [ ] Wait-for graph, the reduction algorithm, **Banker's algorithm**
- [ ] Priority inversion and priority inheritance

## Module 7 - Scheduling (Ch. 7)
- [ ] Metrics: response, turnaround, throughput, waiting time, fairness
- [ ] FIFO/FCFS, SJF, STCF, RR, priority, **MLFQ**
- [ ] When FIFO is optimal, the convoy effect, the significance of the quantum
- [ ] Multiprocessor: global vs. per-core queue, **work stealing**, cache affinity, load balancing
- [ ] Real-time: Rate Monotonic vs. EDF

## Module 8 - Address translation (Ch. 8)
- [ ] Virtual vs. physical address, MMU
- [ ] Base-and-bound, segmentation, paging - strengths/weaknesses
- [ ] Page table, PTE, multi-level table, inverted table
- [ ] **TLB**, TLB flush on context switch
- [ ] Page fault, demand paging
- [ ] **Copy-on-write**
- [ ] Protection bits, valid/dirty/reference bit
- [ ] ASLR, why address 0 is unmapped
- [ ] Calculation exercises: number of pages, PTE size, table size

## Module 9 - Caching and virtual memory (Ch. 9)
- [ ] The cache principle, temporal and spatial locality
- [ ] Memory hierarchy
- [ ] Direct-mapped / set-associative / fully associative
- [ ] Replacement: optimal, LRU, FIFO, random, clock
- [ ] Write-through vs. write-back
- [ ] **Belady's anomaly**, stack algorithms
- [ ] Working set, **thrashing**
- [ ] Memory-mapped files, page cache, swap

## Module 10 - File systems (Ch. 10)
- [ ] Design factors: performance vs. reliability
- [ ] Metadata, inode, directory, dentry
- [ ] **FAT**, **FFS/ext4** (cylinder groups, extents, delayed allocation), **NTFS** (MFT, resident/non-resident, runlists)
- [ ] Hard link vs. soft link, link count ($2+n$)
- [ ] **Journaling** (write-ahead log, `data=ordered/writeback/journal`)
- [ ] **Copy-on-write** file systems (ZFS/btrfs), atomic root pointer, checksums, snapshots
- [ ] Crash consistency, fsck, write ordering
- [ ] VFS, page cache, buffer cache
- [ ] Calculation exercises: metadata size for large files, number of I/Os

## Module 11 - Storage systems (Ch. 11)
- [ ] Disk geometry: seek, rotational latency ($\frac{60}{2\cdot\text{RPM}}$), transfer
- [ ] Disk scheduling: FCFS, SSTF, SCAN, C-SCAN
- [ ] **RAID 0/1/4/5/6**, parity, write hole
- [ ] Flash/SSD: erase blocks, FTL, wear leveling, **write amplification**, TRIM

## Module 12 - Security (Hailperin Ch. 11)
- [ ] Authentication vs. authorisation
- [ ] Passwords: salt, rainbow tables, slow KDF (bcrypt/scrypt/Argon2), pepper
- [ ] **Setuid**, effective UID, `/etc/shadow`, the risk of setuid programs
- [ ] Access control: ACL vs. capabilities, DAC vs. MAC
- [ ] **Buffer overflow**, `gets` vs. `fgets`, canary, NX, ASLR, ROP
- [ ] **TOCTOU**, confused deputy
- [ ] Least privilege, **TCB**, microkernel security
- [ ] Crypto: symmetric/asymmetric, hash, MAC, digital signature, TLS
- [ ] DoS/DDoS, malware, sandboxing

---

# 2. Concepts and definitions

### Basic concepts
| Concept | Definition |
|---|---|
| **Operating system** | Software that abstracts the hardware, multiplexes resources and isolates processes |
| **Kernel** | The part that runs in kernel mode with full hardware access |
| **Policy vs. mechanism** | *What* should be done vs. *how* it is done |
| **TCB** | Trusted Computing Base - all code/hardware that must be correct for security to hold |
| **System call** | Trap into the kernel for a privileged service (`read`, `fork`, `mmap`) |
| **Upcall** | Call from the kernel into user code (signal, scheduler activation) |
| **Trap** | Synchronous transition to the kernel initiated by the program |
| **Interrupt** | Asynchronous hardware event (timer, disk, network) |
| **Exception** | Synchronous fault in an instruction (page fault, divide by zero) |
| **Dual-mode** | The CPU has at least two privilege levels (ring 0 = kernel, ring 3 = user) |
| **Privileged instruction** | Instruction that can only run in kernel mode (I/O, CR3, `hlt`, `iret`) |

### Processes and threads
| Concept | Definition |
|---|---|
| **Process** | A program in execution with its own address space and resources |
| **Thread** | Unit of execution within a process; shares the address space, has its own stack and registers |
| **PCB** | Process Control Block - the kernel's data structure for a process |
| **TCB** | Thread Control Block - per-thread execution state (PC, SP, registers, priority) |
| **Context switch** | Saving/restoring execution state to switch thread/process |
| **Running / Ready / Blocked** | Running now / could run / waiting for an event |
| **Zombie** | Terminated process that has not been reaped by its parent |
| **Orphan** | Process whose parent has terminated; adopted by `init` |
| **fork** | Creates a copy of the process (COW); returns 0 in the child, PID in the parent |
| **exec** | Replaces the process's program and address space |
| **Copy-on-write** | Pages are shared read-only until someone writes; then they are copied |
| **Cooperative threading** | The thread voluntarily gives up the CPU (`yield`) |
| **Preemptive threading** | The OS can interrupt the thread at any time (timer) |
| **Amdahl's law** | $S=\frac{1}{(1-p)+p/N}$ - the serial fraction sets the ceiling |

### Synchronisation
| Concept | Definition |
|---|---|
| **Race condition** | Correctness depends on the timing of concurrent accesses to shared state |
| **Critical section** | Code that accesses a shared resource and must run by at most one at a time |
| **Mutual exclusion** | At most one thread inside the critical section |
| **Progress** | If the section is free, a waiting thread must be able to enter |
| **Bounded waiting** | No thread can starve |
| **Atomic operation** | Indivisible read-modify-write (test-and-set, CAS, exchange) |
| **Spinlock** | Lock that busy-waits with an atomic test |
| **Busy waiting** | The thread spins in the running state, burning CPU |
| **Blocking lock** | The thread is put in blocked and woken on release |
| **Mutex** | Mutual-exclusion lock with ownership |
| **Condition variable** | Wait object for "the predicate becomes true"; used with a mutex |
| **Mesa semantics** | `signal` is a hint; the woken thread must re-test the predicate (`while`) |
| **Hoare semantics** | The woken thread runs immediately |
| **Lost wakeup** | A signal is sent between the predicate check and `wait` and is lost |
| **Spurious wakeup** | `wait` returns without anyone having signalled |
| **Semaphore** | Counter with atomic P (wait) and V (post) |
| **Binary semaphore** | Semaphore with value 0/1 - a mutex without ownership |
| **Monitor** | Mutex + CVs + shared state encapsulated |
| **Readers–writers** | Many readers or one writer |
| **Barging** | A new thread takes the lock ahead of one that was just woken |
| **False sharing** | Two variables on the same cache line cause coherence traffic without logical sharing |
| **MCS lock** | Queue-based spinlock, FIFO, O(1) coherence traffic |
| **RCU** | Read-copy-update: readers do not lock, writers copy and publish atomically |

### Deadlock
| Concept | Definition |
|---|---|
| **Deadlock** | Cyclic waiting where no one can proceed without intervention |
| **Starvation** | Indefinite postponement; the system makes progress, the process does not |
| **Livelock** | The processes run and change state but make no real progress |
| **Coffman's conditions** | Mutual exclusion, hold-and-wait, no preemption, circular wait |
| **Prevention** | Remove one condition structurally (e.g. lock ordering) |
| **Avoidance** | Refuse requests that lead to an unsafe state (Banker's) |
| **Detection** | Discover deadlock after the fact (wait-for graph, reduction) |
| **Safe state** | There exists a sequence in which all processes can finish |
| **Priority inversion** | High priority is blocked indirectly by low via a medium-priority thread |
| **Priority inheritance** | The low thread inherits the high priority while holding the lock |

### Scheduling
| Concept | Definition |
|---|---|
| **Response time** | Time from the job becoming ready to its first CPU allocation |
| **Turnaround time** | Time from submission to completion |
| **Throughput** | Completed jobs per unit time |
| **Quantum / time slice** | How long a job runs before preemption |
| **FIFO/FCFS** | Runs in arrival order, non-preemptive |
| **SJF** | Shortest job first; optimal for response when all are available |
| **STCF** | Preemptive SJF; optimal for turnaround |
| **Round Robin** | Rotates with a fixed quantum; good response, poor turnaround |
| **MLFQ** | Multiple priority queues with demotion and aging |
| **Convoy effect** | A long job ahead of short ones delays everyone |
| **Work stealing** | An idle core steals from the tail of another's deque |
| **Cache affinity** | The thread should run on the same core as last time |
| **EDF** | Earliest Deadline First - dynamic, optimal at utilisation ≤ 1 |
| **Rate Monotonic** | Shortest period = highest priority, static |

### Memory
| Concept | Definition |
|---|---|
| **MMU** | The hardware that translates virtual to physical addresses |
| **Base-and-bound** | A single (base, bound) pair per process |
| **Segmentation** | Variable-size segments with (base, limit) |
| **Paging** | Fixed pages and frames; a page table maps them |
| **PTE** | Page Table Entry - frame number + flags (valid, dirty, accessed, protection) |
| **Multi-level page table** | Tree table that only allocates the parts in use |
| **Inverted page table** | One entry per physical frame, hashed |
| **TLB** | Cache for address translations |
| **Page fault** | The page is not in memory; trap to the kernel |
| **Demand paging** | Pages are loaded only on first access |
| **Internal fragmentation** | The last page is partly unused |
| **External fragmentation** | Free memory exists, but not contiguously |
| **ASLR** | Randomisation of the address-space layout |
| **Working set** | The pages referenced in the last time window $\Delta$ |
| **Thrashing** | Sum of working sets > physical memory; all time goes to paging |
| **Belady's anomaly** | More frames give more page faults (FIFO) |
| **Stack algorithm** | The pages with $N$ frames are a subset of those with $N+1$ (LRU) |
| **Write-through / write-back** | Write to all levels / write only to cache and mark dirty |

### File systems and storage
| Concept | Definition |
|---|---|
| **Inode** | Metadata + block pointers for a file; the name lives in the directory |
| **Dentry** | Directory entry: name $\rightarrow$ inode number |
| **Hard link** | Directory entry to the same inode; shares data, increments the link count |
| **Soft link** | A separate file whose content is a path string |
| **Link count** | Number of directory entries pointing at the inode; directory = $2+n$ |
| **FAT** | Table with one entry per cluster, a linked list |
| **FFS** | Cylinder groups, inodes, bitmaps, indirect blocks, locality |
| **Extent** | Description of a contiguous run (logical, length, physical) |
| **NTFS MFT** | Master File Table with attributes, resident or non-resident |
| **Runlist** | List of (VCN, LCN, length) for a non-resident attribute |
| **Journaling** | Write-ahead log; redo/undo at startup |
| **Copy-on-write FS** | Never write in place; atomic root pointer, checksums, snapshots |
| **fsck** | Consistency check of the file system |
| **VFS** | Common interface over different file systems |
| **Page cache** | The kernel's cache of file pages |
| **RAID 0/1/5/6** | Striping / mirroring / distributed parity / double parity |
| **Write hole** | An interrupted stripe update leaves parity inconsistent |
| **FTL** | Flash Translation Layer - logical $\rightarrow$ physical mapping on SSD |
| **Wear leveling** | Spreads writes across flash blocks |
| **Write amplification** | Physically written bytes / logically written bytes |

### Security
| Concept | Definition |
|---|---|
| **Authentication** | Proving identity |
| **Authorisation** | Deciding what the identity is allowed to do |
| **Salt** | Unique random value per password hash; prevents rainbow tables |
| **KDF** | Key derivation function; deliberately slow (bcrypt, scrypt, Argon2) |
| **Setuid** | Run with the file owner as the effective UID |
| **ACL** | Access Control List - who has which rights to the object |
| **Capability** | Unforgeable ticket to an object |
| **DAC / MAC** | The owner decides / system policy decides |
| **Buffer overflow** | Writing past the buffer boundary; overwrites the return address |
| **Stack canary** | Guard value that detects overwriting before return |
| **NX/DEP** | Pages can be marked non-executable |
| **ROP** | Return-oriented programming - reuses existing code |
| **TOCTOU** | Time-of-check to time-of-use - state changes between check and use |
| **Confused deputy** | A privileged program is tricked into using its right for the attacker |
| **Least privilege** | Every component has only the rights it needs |

---

# 3. 100 questions with answers

## Part 1 - Introduction and OS structure (1–5)

**1. What is an operating system, and what are its three main tasks?**
An OS sits between the applications and the hardware. It (1) **abstracts** the hardware into a simpler interface (processes, files, sockets), (2) **multiplexes** physical resources (CPU, memory, disk, network) among many processes and users, and (3) **isolates** processes from each other and from the kernel, so that a faulty or malicious process cannot destroy the rest.

**2. What is the difference between policy and mechanism?**
Mechanism is *how* something is done (e.g. how a context switch is performed); policy is *what* should be done (which thread should run). Separating them makes the kernel flexible: the same mechanism can serve different policies, and the policy can change without changing the kernel.

**3. What characterises a monolithic kernel?**
The entire OS - scheduler, memory management, file systems, drivers, network stack - runs in kernel mode in one address space. That gives high performance (function calls instead of IPC), but a large TCB and poor fault isolation: a bug in a driver can take down the whole machine. Linux and Windows are monolithic (Windows more hybrid).

**4. What characterises a microkernel?**
Only minimal mechanism - address-space management, thread scheduling and IPC - lives in kernel mode. Drivers, file systems and the network stack run as unprivileged user processes that talk to the kernel via IPC. That gives a small TCB, fault isolation and the possibility of formal verification (seL4), but historically higher IPC cost.

**5. What is a virtual machine, and what is a hypervisor?**
A VM is an emulated machine that runs a complete OS. The hypervisor (VMM) multiplexes the physical machine among several VMs. Type 1 runs directly on the hardware (ESXi, Xen, KVM); type 2 runs as an application on a host OS (VirtualBox). Virtualisation requires trap-and-emulate of sensitive instructions, or hardware support (VT-x/AMD-V) with two levels of page tables (EPT/NPT).

## Part 2 - The kernel abstraction (6–14)

**6. What is a process?**
An instance of a program in execution. It consists of an address space (text, data, bss, heap, stack), one or more threads each with its own execution state, and kernel resources such as file descriptors, UID/GID and signal masks. The process is both a **protection unit** and a **scheduling unit**.

**7. What is in a PCB?**
Process ID, parent ID, state (running/ready/blocked/zombie), saved CPU context (PC, SP, registers), pointer to the address space (page table), open file descriptors, UID/GID, signal handlers and masks, scheduling info (priority, CPU time) and a list of TCBs.

**8. What is the difference between running, ready and blocked?**
Running = executing on a CPU now. Ready = could run, but waiting for the scheduler. Blocked = cannot run until an event occurs (I/O complete, lock released, signal). The running $\rightarrow$ blocked transition is always initiated by the process itself (system call); running $\rightarrow$ ready is typically a timer interrupt (preemption).

**9. What is dual-mode operation, and why is it needed?**
The CPU has at least two privilege levels (x86-64: ring 0 = kernel, ring 3 = user). In kernel mode all instructions are allowed, including privileged ones (I/O, changing CR3, masking interrupts, changing the privilege level). In user mode, attempting a privileged instruction raises a general protection fault. That gives **protection** (cannot read others' memory), **control** (everything privileged must go through system calls that the kernel validates) and **stability** (a bug can only crash the process itself).

**10. What is the difference between interrupt, trap and exception?**
An **interrupt** is asynchronous and comes from the hardware (timer, disk, network) - unrelated to the instruction being executed. A **trap** is synchronous and initiated by the program, typically a system call (`syscall`). An **exception** is synchronous and caused by a fault in the instruction (page fault, divide by zero, illegal instruction). All three transfer control to the kernel via the trap table, but only trap and exception are tied to a specific instruction.

**11. How is a safe transition from user to kernel implemented?**
The hardware switches to kernel mode, saves PC/SP/flags and jumps to an address from the trap table (which only the kernel has set up). The kernel switches to its own kernel stack (the user's stack is untrusted), saves the user registers and validates the system call number against a table. The arguments must be validated: pointers from the user cannot be dereferenced directly - the kernel uses copy-in/copy-out (`copy_from_user`) which checks that the address lies in the user's address space and handles page faults. Return happens with a privileged return instruction (`sysret`/`iret`) that restores the user context and lowers the privilege.

**12. What is an upcall?**
A call from the kernel into user code - the opposite of a system call. It is used when the kernel must notify the process of an event it cannot handle itself, e.g. a signal (SIGSEGV, SIGALRM) or scheduler activations. The kernel sets up the user's stack and PC so that the process starts in the signal handler when it returns to user mode.

**13. What happens step by step when a program is started with `execve`?**
(1) The kernel validates the file format (ELF, otherwise `ENOEXEC`). (2) It tears down the old address space from `fork` and builds a new one: a new page table, with the `PT_LOAD` segments (.text, .data, .bss) mapped lazily via demand paging. (3) For dynamically linked binaries, the interpreter from `PT_INTERP` (`ld-linux.so`) is mapped in. (4) The user stack is set up with `argc`, `argv[]`, `envp[]` and the auxiliary vector, and the PC is set to the entry point (`_start`, which calls `main`). (5) Return to user mode with `sysret`/`iret`. The PID, open file descriptors (without `CLOEXEC`) and signal masks are preserved.

**14. What happens during the boot of a kernel?**
The hardware starts in firmware (BIOS or UEFI), which initialises minimally and loads the bootloader. The bootloader (GRUB, systemd-boot) reads the kernel image from disk, sets up a temporary page table and jumps to the kernel's entry point. The kernel initialises the trap table, MMU, scheduler and drivers (via device tree or ACPI), mounts the root file system and starts the first user process (`init`/systemd, PID 1), which starts services and login.

## Part 3 - The programming interface and IPC (15–24)

**15. What does `fork()` do, and what does it return?**
`fork()` creates a new process that is an almost exact copy of the parent: the same address space (copied with copy-on-write), the same open file descriptors (shared open file description, so the file offset is shared) and the same signal handlers. It returns **0 in the child**, **the child's PID in the parent** and **-1 on error**. The order between parent and child is not deterministic.

**16. What does the `exec` family do, and what is preserved?**
`execve(path, argv, envp)` replaces the process's address space and program with a new program from disk. The PID, parent, priority and open file descriptors (unless `FD_CLOEXEC` is set) are preserved; the address space, heap, stack, signal handlers (back to default) and memory mappings disappear. On success, `exec` never returns.

**17. What is a zombie and an orphan?**
A **zombie** is a process that has terminated but has not been "reaped" by its parent with `wait()`; it remains in the process table with its exit status. An **orphan** is a process whose parent has terminated; it is adopted by `init`/systemd (PID 1), which reaps it.

**18. What is the difference between an fd, an open file description and an inode?**
A **file descriptor (fd)** is a small integer that indexes the process's fd table. The entry points to an **open file description** in the kernel, which holds the file offset, access mode and status flags. That in turn points to the **inode**, which is the file's metadata and block pointers on disk. `fork` shares the open file description (shared offset); `dup` creates a new fd to the same description; two separate `open` calls give two descriptions with separate offsets.

**19. How does a shell implement a pipeline like `ls | grep .c`?**
The shell calls `pipe()` and gets two fds. For each command: `fork()`, in the child `dup2()` the write end to stdout (for `ls`) or the read end to stdin (for `grep`), close the unused ends, and `execve()`. The parent closes both ends and `waitpid()`s on both children. The kernel copies bytes through the pipe buffer, and `grep` gets EOF when all write ends are closed.

**20. What is the difference between a pipe and a socket?**
A pipe is a one-way byte stream between related processes on the same machine, with a kernel buffer (typically 64 KiB on Linux). A socket is a two-way endpoint addressed by (IP, port) or a UNIX-domain path, can be used between unrelated processes and across a network, and has separate send and receive buffers. Both are byte streams without message boundaries (unless `SOCK_DGRAM`/`SOCK_SEQPACKET` is used).

**21. What is shared memory, and what responsibility comes with it?**
`shmget`/`shmat` or `mmap(MAP_SHARED)` maps the same physical pages into two or more address spaces, so the processes read and write the same bytes without copying. It is the fastest form of IPC, but the kernel provides no ordering or mutual exclusion - the processes must use semaphores/mutexes themselves. It also breaks isolation: a bug in one process corrupts the other's data.

**22. Why is IPC more expensive than a function call?**
Every `read`/`write` is a system call: mode switch, saving/restoring context, validating arguments and a copy between user and kernel space. In addition comes blocking/waking (two context switches) when the buffer is empty or full. A function call is just a jump costing nanoseconds; a system call typically costs hundreds of nanoseconds to a couple of microseconds.

**23. What is a signal, and which signals cannot be caught?**
A signal is an asynchronous notification from the kernel or another process (SIGINT, SIGTERM, SIGSEGV, SIGCHLD). The process can install a handler, ignore it (where permitted) or use the default (terminate/core dump/ignore). **`SIGKILL` and `SIGSTOP`** can be neither caught, ignored nor blocked - they give the administrator a guaranteed escape.

**24. What is the difference between a blocked and an interrupted system call?**
A **blocked** system call waits for an event (e.g. `read` on an empty pipe) and is woken when it occurs. An **interrupted** system call returns `-1` with `errno = EINTR` because a signal was delivered while the process was waiting; the program must then typically retry (or use `SA_RESTART`).

## Part 4 - Threads (25–33)

**25. What is the difference between a process and a thread?**
A process has its own address space and resources; a thread is a unit of execution inside a process. Threads in the same process share the address space, heap, global variables and open files, but each has its own stack, registers, PC and scheduling state. Communication between threads is therefore cheap (shared memory), but a bug in one thread can break all of them. Processes are isolated and must use IPC.

**26. Why is a TCB needed per thread?**
Because each thread is a separate scheduling unit with private execution state. The TCB stores the CPU context (PC, SP, registers), state (running/ready/blocked), priority, stack pointer and per-thread kernel data (signal mask, thread ID). On a context switch, the outgoing thread's registers are saved in its TCB and the incoming thread's are restored. Without TCBs, threads would overwrite each other's state.

**27. What is the difference between cooperative and preemptive threading?**
**Cooperative:** the thread runs until it voluntarily gives up the CPU (`yield()`, blocking on I/O or a lock). Cheap, but a thread that does not yield can starve all others. **Preemptive:** the OS can interrupt at any time, typically by timer interrupt when the quantum expires or a higher-priority thread becomes ready. Requires explicit synchronisation because the switch can happen in the middle of a shared update.

**28. What do `pthread_create`, `pthread_join` and `pthread_exit` do?**
`pthread_create(&tid, attr, start_routine, arg)` makes a new thread ready to begin in `start_routine(arg)`. `pthread_join(tid, &retval)` blocks until the thread terminates, retrieves the return value and frees the thread's resources (stack, TCB). `pthread_exit(retval)` terminates the calling thread and delivers the return value to whoever joins. A thread that terminates without being joined becomes a zombie thread.

**29. What is the thread life cycle?**
Ready $\rightarrow$ Running (the scheduler picks it) $\rightarrow$ Blocked (waiting for I/O, lock, CV) $\rightarrow$ Ready (the event occurred) $\rightarrow$ Running $\rightarrow$ Terminated. In addition, Running $\rightarrow$ Ready can happen on preemption. A terminated thread is no longer schedulable, but its resources are only freed on join (or detach).

**30. What is the difference between user-level and kernel-level threads?**
**User-level threads** are scheduled by a library in user space without the kernel's knowledge; switching is cheap (no mode switch), but a blocking system call blocks the whole process, and the threads cannot run in parallel on multiple cores. **Kernel-level threads** are visible to the kernel and scheduled individually; they can run in parallel and block independently, but switching costs a system call. Many-to-many (scheduler activations) combines both.

**31. When should you choose multithreading over multiprocessing?**
**Threads** when the tasks must share a lot of state and communicate closely (games: rendering, physics, input; servers with a shared cache), because shared memory is cheap. **Processes** when the tasks are independent, CPU-bound or require fault/security isolation (web server with worker processes, scientific computing, robotics where a crashed driver must not take down the motor controller).

**32. What does Amdahl's law say?**
The speedup with $N$ processors when a fraction $p$ can be parallelised is $S = \frac{1}{(1-p) + p/N}$. The limit as $N \to \infty$ is $\frac{1}{1-p}$, so the serial part sets a hard ceiling. With 10 % serial code, the maximum speedup is 10× regardless of how many cores you have.

**33. What is a context switch, and what does it cost?**
Saving the running thread's/process's context (registers, PC, SP, FPU state) and restoring another's. The direct cost is a few hundred instructions; the indirect cost is that cache and TLB go cold (especially on a process switch, which also switches the page table and therefore flushes the TLB). That is why thread switches are cheaper than process switches.

## Part 5 - Synchronisation (34–47)

**34. What is a race condition?**
A situation where the program's correctness depends on the relative order of concurrent accesses to shared state, where at least one is a write. `counter++` is three instructions (load, add, store), and the scheduler can switch between them, so two threads can both read the same value and one update is lost.

**35. What is a critical section, and what three requirements apply to a solution?**
Code that accesses a shared resource and therefore cannot be executed by more than one thread/process at a time. The requirements are: (1) **mutual exclusion** - at most one inside at a time; (2) **progress** - if the section is free, a waiting thread must be able to enter, and the choice cannot be postponed indefinitely by threads in their remainder; (3) **bounded waiting** - no thread can starve.

**36. Can a process be interrupted inside a critical section?**
Yes. A critical section is a software convention; the CPU does not know about it. A timer interrupt, page fault, I/O completion or preemption can occur at any instruction boundary. That is why the section must be protected by an atomic protocol (a lock), not by assuming it runs undisturbed. The only way to actually prevent interruption is to mask interrupts, which only works on a single core and destroys responsiveness.

**37. What is a spinlock, and when is it the right choice?**
A lock where waiting threads busy-wait: they loop and test the lock word with an atomic read-modify-write (test-and-set, exchange, CAS) until they get it. It is cheap when the critical section is shorter than two context switches, and it is the only option where you cannot sleep (interrupt handlers, the scheduler, while holding another lock). The wrong choice for long waits and on a single core without preemption (it deadlocks there).

**38. What is the difference between busy waiting and blocking?**
**Busy waiting** keeps the thread in the running state and burns CPU in a loop; latency is minimal (no context switch), but CPU is wasted. **Blocking** gives up the CPU: the thread is put in blocked, removed from the ready queue and woken by a wakeup when the lock is released. No CPU is wasted regardless of wait time, but it costs two context switches and two kernel entries. Rule of thumb: spin if the expected wait < the cost of a context switch and a core is available; otherwise block.

**39. What is a mutex, and how does it differ from a spinlock?**
A mutex is a mutual-exclusion lock that **blocks** (sleeps) when taken, instead of spinning. It has **ownership**: only the thread that locked it can unlock it (unlike a semaphore). Implementations are often adaptive: spin briefly, then block (futex on Linux).

**40. What is a condition variable, and why must it be used with a mutex?**
A CV lets a thread wait for a predicate to become true without spinning. `wait(cv, mutex)` releases the mutex and blocks **atomically**, and reacquires the mutex on wakeup; `signal(cv)` wakes one waiter, `broadcast(cv)` wakes all. The mutex is needed because the predicate is shared state: without it, a signal between the check and the wait could be lost (lost wakeup), and the predicate could change while it is being tested.

**41. What is Mesa semantics, and why use `while` around `wait`?**
Under Mesa semantics (what POSIX and most systems use), `signal` is only a hint: the woken thread must compete for the mutex again, and the predicate may have become false again (barging, spurious wakeup). Therefore you always write `while (!predicate) cond_wait(...)`, never `if`. Hoare semantics, where the woken thread runs immediately, is easier to reason about but harder to implement efficiently.

**42. What is a semaphore, and what do P and V mean?**
A semaphore is an integer variable with two atomic operations: **P**/`wait`/`sem_wait` decrements and blocks if the value would become negative; **V**/`signal`/`sem_post` increments and wakes a waiter. A binary semaphore (0/1) is a mutex without ownership; a counting semaphore is used to count available resources (e.g. slots in a buffer).

**43. How do you solve producer–consumer with semaphores?**
Three semaphores: `empty = N` (free slots), `full = 0` (filled slots), `mutex = 1` (the buffer). Producer: `P(empty); P(mutex); put(); V(mutex); V(full);`. Consumer: `P(full); P(mutex); get(); V(mutex); V(empty);`. The order is critical: taking `mutex` before `empty`/`full` deadlocks when the buffer is full/empty.

**44. What is the problem with semaphores compared to mutex + CV?**
Semaphores are unstructured: they have no ownership, they can be used both for mutual exclusion and for signalling, and `V` can be called by a different thread than the one that called `P`. That makes programs hard to read and easy to get wrong (forgotten `V`, wrong order, deadlock). Anderson & Dahlin argue in "Semaphores considered harmful" that mutex + CV (monitors) is safer because it separates the two uses and provides ownership.

**45. What is a monitor?**
An abstraction that combines a mutex and one or more condition variables with shared state: only one thread can be inside the monitor at a time, and waiting happens on CVs inside the monitor. Java `synchronized` and `wait`/`notify` are a monitor. It provides encapsulation and makes it harder to forget the lock.

**46. What is the readers–writers problem, and what are the three variants?**
Several readers can read concurrently, but a writer must have exclusive access. The **first variant** (readers preference) gives readers priority - writers can starve. The **second variant** (writers preference) gives writers priority - readers can starve. The **third variant** gives FIFO fairness. The solution uses a mutex for the reader counter, a "turnstile" semaphore to block new readers while a writer waits, and a semaphore for the resource itself.

**47. What is false sharing?**
Two independent variables that lie on the same cache line (typically 64 B) are shared between cores. When one core writes to its variable, the whole line is invalidated in the others, even though they never touch the other's variable. The result is coherence traffic and a performance loss with no logical sharing. The solution is padding/alignment so that each variable gets its own cache line.

## Part 6 - Deadlock (48–54)

**48. What is the difference between deadlock and starvation?**
**Deadlock** is a permanent standstill where a cycle of processes each hold a resource and wait for another, so none can proceed without outside intervention. **Starvation** is indefinite postponement: the process is runnable and would proceed if the others finished, but the policy keeps passing it over (low priority, readers preference). The system makes progress under starvation, but not under deadlock; deadlock requires a cycle, starvation does not.

**49. What are Coffman's four necessary conditions?**
(1) **Mutual exclusion** - the resource is non-shareable and held exclusively. (2) **Hold-and-wait** - a process holds one resource while requesting another. (3) **No preemption** - the resource is released only voluntarily. (4) **Circular wait** - there is a cycle of holders and waiters. All four must hold simultaneously; breaking one makes deadlock impossible. Mutual exclusion and no preemption are largely inherent in the resource; hold-and-wait and circular wait are policy choices and are what prevention attacks.

**50. What is the difference between prevention, avoidance and detection?**
**Prevention** removes one of the four conditions structurally (e.g. global lock ordering against circular wait, or all-at-once allocation against hold-and-wait). **Avoidance** uses future information to refuse a request that would lead to an unsafe state (Banker's algorithm). **Detection** lets deadlock happen and finds it afterwards with a wait-for graph or a reduction algorithm, and recovers by killing or rolling back a process.

**51. How does the OS detect a deadlock?**
It builds a **wait-for graph** where nodes are processes and an edge $P_i \to P_j$ means $P_i$ is waiting for a resource $P_j$ holds. With one instance per resource, a cycle is necessary and sufficient. With multiple instances, a cycle is only necessary, not sufficient - a process outside the cycle may hold a free instance and release it. Then you must run a **reduction algorithm** that repeatedly satisfies requests from available instances and marks processes that can finish; a deadlock exists if some remain unmarked.

**52. What is Banker's algorithm?**
An avoidance algorithm that requires each process to declare its maximum resource need in advance. On each request, the OS simulates the allocation and checks whether the system is still in a **safe state** - that is, whether there is a sequence in which all processes can finish with the available resources. If not, the request is postponed. It is safe but conservative and rarely used in practice because maximum needs are seldom known.

**53. What is priority inversion, and how is it solved?**
A high-priority thread is blocked indirectly by a low-priority thread holding a lock it needs, while a medium-priority thread preempts the low one and prolongs the blocking. Known from Mars Pathfinder. The solution is **priority inheritance** (the low thread inherits the high one's priority while holding the lock) or **priority ceiling** (the lock is raised to the highest priority that can use it).

**54. How do you avoid deadlock in practice?**
Global lock ordering (always take lock A before B), take all the locks you need at once, use timeouts/`try_lock` with rollback, keep critical sections short and never call unknown code while holding a lock, and use tools like `lockdep` in Linux that detect cycles in the lock graph at runtime.

## Part 7 - Scheduling (55–64)

**55. Which metrics are used to evaluate a scheduler?**
**Response time** (time from the job becoming ready to its first CPU allocation), **turnaround time** (from submission to completion), **throughput** (jobs per unit time), **waiting time** (total time in the ready queue), CPU utilisation and **fairness**. You cannot optimise all of them at once - there is always a trade-off, typically response vs. throughput.

**56. What is FIFO/FCFS, and when is it optimal?**
First-In-First-Out runs the jobs in arrival order, non-preemptively. It is optimal for average response time **only** in the special case where all jobs arrive at the same time and have equal length - then every ordering gives the same average. As soon as the lengths vary, SJF is better, and with different arrival times FIFO suffers from the **convoy effect**: a long job at the head of the queue delays all the short ones behind it.

**57. What are SJF and STCF?**
**Shortest Job First** is non-preemptive and picks the job with the shortest total run time; it is optimal for average response time when all jobs are available at once. **STCF** (Shortest Time-to-Completion First, preemptive SJF) picks the job with the shortest remaining time and preempts when a shorter one arrives; it is optimal for average turnaround time. Both require the run time to be known in advance, which it rarely is - so one estimates with exponential smoothing.

**58. What is Round Robin, and what is the trade-off?**
RR gives each job a fixed quantum (typically 1–100 ms) and rotates through the ready queue, preemptively on timer interrupt. It gives good response time and fairness, but poor turnaround because all jobs drag each other out in time. A short quantum gives better response but more overhead from context switches; a long quantum approaches FIFO.

**59. What is the convoy effect?**
When a CPU-bound job sits ahead of many I/O-bound jobs in the queue, all the short ones must wait for the long one, and both the CPU and the I/O devices go idle in periods. That gives poor utilisation and high average response time. The solution is to give I/O-bound jobs higher priority or run them first (as MLFQ does).

**60. How does MLFQ combine FIFO, SJF and RR?**
Several queues at different priority levels, served in priority order. New jobs start in the top queue, which runs **round robin** with a small quantum, so interactive and short jobs get fast response. If a job uses up its quantum, it is demoted to the next level with a larger quantum, so CPU-bound jobs sink. The bottom queue runs **FIFO**. This approximates **SJF** (short jobs finish before they are demoted), with RR fairness at the top and FIFO at the bottom. **Aging** promotes starving jobs back up.

**61. What are the problems with MLFQ?**
It is a heuristic with many parameters (number of queues, quantum per level, demotion and promotion rules) and gives no guarantee of fairness or optimality. It can be gamed: a process that yields just before its quantum expires keeps its high priority, and a process with alternating I/O and CPU phases can be misclassified. Without aging, low priorities starve; with aging, the promotion policy can undo the priority ordering.

**62. Why is a uniprocessor scheduler bad on multicore?**
(1) **Lock contention**: one global run queue means all cores serialise on the same lock. (2) **Lost cache affinity**: a migrated thread finds its working set cold and its TLB empty. (3) **Load imbalance**: one global queue gives a picture that is stale by the time it is used, so some cores go idle while others have a backlog. The scheduler itself becomes a serialisation point that does not scale.

**63. What is work stealing?**
Each core has its own run queue, typically a deque. A core takes work from the **head** of its own deque (recently created, warm in cache) without a global lock. When it runs out, it becomes a "thief" and steals from the **tail** of another core's deque. Only the victim's deque is touched, and only when a steal happens, so contention is low and the design scales. The price is that stolen work is cold in the thief's cache, and that the deque needs its own synchronisation.

**64. What is the difference between EDF and Rate Monotonic in real-time scheduling?**
**Rate Monotonic** is static priority: the shortest period gets the highest priority. **EDF** (Earliest Deadline First) is dynamic: the job with the nearest deadline runs first. EDF is optimal for a uniprocessor as long as utilisation $\sum C_i/T_i \le 1$; RM only guarantees up to about 69 % utilisation for arbitrary periods, but is simpler and more predictable.

## Part 8 - Address translation (65–73)

**65. Why is address translation needed?**
To give each process its own virtual address space, so that (1) **isolation** is achieved - a process cannot address another's or the kernel's memory, (2) physical memory can be shared and over-committed, (3) programs can be linked to fixed virtual addresses regardless of where they are loaded, and (4) you get benefits such as demand paging, COW and memory-mapped files.

**66. What is base-and-bound, and what are the limitations?**
Each process gets a **base** (physical start address) and a **bound** (length). The MMU checks that the virtual address $< bound$ and adds the base. It is simple and fast, but requires contiguous physical allocation, gives **external fragmentation**, makes sharing and growth difficult, and the whole process must be in memory.

**67. What is segmentation?**
The address space is divided into variable-size segments (text, data, stack, heap), each with its own (base, limit). A virtual address is a (segment, offset) pair; the MMU looks up the segment table and checks the offset against the limit. It gives logical structure and per-segment sharing, but variable size gives external fragmentation and demanding allocation.

**68. What is paging, and what is internal fragmentation?**
Physical memory is divided into fixed **frames** and virtual memory into equally sized **pages** (typically 4 KiB). A page table maps virtual page numbers to physical frame numbers, and the offset is the same in both. Paging gives no external fragmentation and makes allocation trivial, but a file that is 1 byte uses a whole page - that is **internal fragmentation** (on average half a page per object).

**69. How do you calculate the size of a page table?**
Number of virtual pages $= 2^{\text{VA bits}} / 2^{\text{offset bits}}$. With a 32-bit VA and 4 KiB pages, the offset is 12 bits, so there are $2^{20}$ pages. With 4-byte PTEs the table becomes $2^{20} \times 4 = 4$ MiB per process - which is why multi-level tables are needed.

**70. How does a multi-level page table save space?**
A single-level table must cover the entire virtual address space, including the enormous holes. A multi-level table splits the index into pieces and lets each level point to a table that is only allocated if it is in use. For a sparse address space (typically: text, data, stack, heap) only a few tables are allocated, so memory use becomes proportional to what is actually mapped. The price is several memory accesses per translation - hence the TLB.

**71. What is a TLB?**
The **Translation Lookaside Buffer** is a small, fast, fully associative cache in the MMU for recent address translations (typically 16–512 entries). A hit costs ~1 cycle; a miss costs a page-table walk (several memory accesses). On a context switch the TLB must be flushed or tagged with ASID/PCID, otherwise processes would see each other's translations.

**72. What happens on a page fault?**
The MMU finds no valid PTE and raises a trap to the kernel. The kernel checks whether the address is legal for the process (otherwise SIGSEGV), finds a free frame (or evicts a page via the replacement policy, writing it back if dirty), reads the page from disk/swap, updates the PTE, flushes the TLB entry and restarts the faulting instruction. The process notices nothing.

**73. What is copy-on-write?**
On `fork`, the pages are not copied; both processes map the same physical frames read-only. When one of them writes, a page fault is raised, the kernel copies the page to a new frame, gives the writer write access and lets the other keep the original. That makes `fork` cheap when the child immediately calls `exec` (which discards everything), and saves memory as long as the pages are not modified.

## Part 9 - Caching and virtual memory (74–80)

**74. What is the principle behind a cache, and what is locality?**
A cache is a small, fast store that holds a subset of the data from a larger, slower store, based on the fact that programs have locality. **Temporal locality**: recently used data is used again soon (loops, variables). **Spatial locality**: data near each other is used together (arrays, sequential instructions). The hit rate determines whether the cache helps.

**75. What is the difference between direct-mapped, set-associative and fully associative cache?**
**Direct-mapped**: each block has exactly one slot, so the index determines the placement - simple and cheap, but conflict misses when two blocks map to the same slot. **Fully associative**: a block can go anywhere - no conflict misses, but requires parallel search of all ways (expensive). **Set-associative**: $N$ ways per set, the compromise between the two; typically 4–16 ways.

**76. Which replacement policies exist, and what are their properties?**
**Optimal (MIN)** evicts the one used furthest in the future - best, but requires the future, so reference only. **LRU** evicts the least recently used - near optimal, but hard to implement exactly; approximated with clock/second-chance. **FIFO** evicts the oldest - simple, but can suffer Belady's anomaly. **Random** is simple and surprisingly competitive. For page replacement, clock or working-set-based is often used.

**77. What is Belady's anomaly?**
With FIFO page replacement, the number of page faults can **increase** when you give the process more frames. That breaks the intuition that more memory is better. LRU and other **stack algorithms** do not have the anomaly, because the pages in memory with $N$ frames are always a subset of the pages with $N+1$ frames.

**78. What is the difference between write-through and write-back?**
**Write-through** writes every write both to the cache and to the level below - simple and consistent, but generates a lot of traffic. **Write-back** writes only to the cache and marks the line **dirty**; it is written back only when replaced. That gives fewer writes and better performance, but requires handling write-back on eviction and coherence between cores.

**79. What is the working set, and what is thrashing?**
The **working set** is the set of pages a process has referenced in the last time window $\Delta$ - an approximation of how much memory it needs to avoid many page faults. **Thrashing** is when the sum of the working sets exceeds physical memory: every run causes page faults that evict pages others need, so the system spends all its time paging and almost none on useful work. The solution is to reduce the degree of multiprogramming or add memory.

**80. What is a memory-mapped file?**
`mmap` maps a file's pages into the process's address space, so the file is read and written with ordinary memory operations instead of `read`/`write`. The pages are loaded lazily on page fault, and shared mappings (`MAP_SHARED`) are written back to the file on eviction or `msync`. It gives fast access, sharing between processes and easy structuring of large files, but an access error gives SIGBUS/SIGSEGV instead of error codes.

## Part 10 - File systems (81–90)

**81. What are the two most important design factors for a file system?**
**Performance** and **reliability**, and they pull against each other. Performance is about the number of I/Os: block size (large blocks give good sequential throughput but internal fragmentation), allocation policy (contiguous vs. scattered), caching/read-ahead and directory structure. Reliability is about surviving a crash at any moment: journaling or copy-on-write, checksums, atomic metadata updates, write ordering and fsck - all of which cost extra writes.

**82. What is file metadata, and give examples?**
Everything about the file except its content: name and inode number, type (regular, directory, symlink, device, socket, FIFO), size and number of blocks, owner UID/GID, permission bits (including setuid/setgid/sticky), ACLs and xattrs, timestamps (`atime`, `mtime`, `ctime`, `crtime`), link count, flags and checksum. NTFS adds the MFT record number, sequence number and alternate data streams.

**83. What is an inode?**
The inode is the file system's metadata structure for a file: type, permissions, owner, size, timestamps, link count and pointers to the data blocks (direct, indirect, double/triple indirect, or extents). **The file name is not in the inode**, but in the directory entry that maps name $\rightarrow$ inode number. That is why several names can point to the same inode (hard links).

**84. What is the difference between a hard link and a symbolic link?**
A **hard link** is a directory entry that points directly to the same inode number - no copy, shared inode and data, and the link count increases. All hard links are equal; the data is freed when the count reaches 0. It cannot cross file system boundaries (an inode number is only unique within one file system) and cannot be created for directories (it would create cycles). A **symlink** is a separate file with its own inode whose content is a path string; it can cross file systems, point to directories and become dangling. `lstat` shows the link, `stat` follows it.

**85. Why does a directory have at least 2 links, and what is the count with 5 subdirectories?**
The directory has `.` pointing to itself, and one entry in the parent that names it - two hard links. Each subdirectory contributes `..`, which is a hard link to the parent, so a directory with $n$ subdirectories has $2+n$ links. With 5 subdirectories that becomes **7**. The root directory is the exception: it has no parent entry and `..` points to itself.

**86. How does FFS achieve spatial locality?**
The disk is divided into **cylinder groups** (block groups in ext2/3/4), each with its own copy of the superblock, inode bitmap, block bitmap and a slice of the inode table. **Block placement** keeps a file's data blocks in the same group as its inode and places consecutive blocks close together, so sequential reading avoids seeks. **Inode placement** puts new directories in groups with a low directory-to-free ratio and puts the files' inodes in the same group as the directory, so `ls` reads one contiguous region. A small fraction of each group is reserved for future allocation.

**87. How do FAT, FFS and extents differ?**
**FAT** maps one entry per cluster in a table followed as a linked list - simple, but many dependent I/Os and no permissions. **FFS** uses an inode with direct and indirect blocks - one pointer per block, so metadata grows with file size. **Extents** describe a contiguous run with one descriptor (logical start, length, physical start), so a fully contiguous 1 GiB file needs one descriptor instead of ~1 MiB of pointers. That gives fewer I/Os, contiguity-aware allocation, cheap sparse files and 64-bit addressing.

**88. What is journaling, and how does it give crash consistency?**
Journaling is a **write-ahead log**: before metadata (or data) is changed in its final place, the change is written to a journal on disk and committed with a checksum. After a crash the kernel replays the journal (redo) or rolls back (undo), and the file system is consistent without a full fsck. ext4 has three modes: `data=journal` (both data and metadata journaled - safest, slowest), `data=ordered` (only metadata journaled, but data is written before metadata is committed - default), and `data=writeback` (only metadata - fastest, can leave old data in new files).

**89. How do copy-on-write file systems protect against corruption?**
Data is never overwritten in place. A change writes new blocks and updates the pointers in the parent node, recursively up to the root. The commit itself is **one atomic write of the root pointer** in the superblock: crash before it and the old tree is intact; crash after it and the new tree is intact - there is no intermediate state. Torn writes are harmless because the new block is not yet referenced. Checksums in the parent node make corruption detectable and repairable, and snapshots are just a saved root pointer. The price is more fragmentation and extra writes.

**90. What are VFS and the page cache?**
**VFS** (Virtual File System) is the kernel's abstraction layer that provides one common interface (`open`, `read`, `write`, `readdir`) over different file systems (ext4, NTFS, NFS, tmpfs) via the object types superblock, inode, dentry and file. The **page cache** is the kernel's cache of file pages in free RAM; reads hit the cache, and writes go to the cache and are written back asynchronously (write-back). It is crucial for performance and is shared with memory-mapped files.

## Part 11 - Storage systems (91–94)

**91. What does the access time of a hard disk consist of?**
**Seek time** (moving the arm to the right track), **rotational latency** (waiting for the sector to rotate under the head - on average half a revolution, $\frac{60}{2 \cdot \text{RPM}}$ seconds) and **transfer time** (reading the data). Seek and rotation dominate, which is why sequential access is enormously cheaper than random, and why block size and placement matter so much.

**92. What is the difference between RAID 0, 1, 5 and 6?**
**RAID 0** stripes data across the disks without redundancy - maximum performance and capacity, but one disk failure loses everything. **RAID 1** mirrors - full redundancy and double read performance, but half the capacity. **RAID 5** stripes at block level with distributed parity - tolerates one disk failure, good read performance, but writing costs a read-modify-write. **RAID 6** has two parity blocks - tolerates two failures, but even more expensive writes. RAID is not backup.

**93. What is the RAID write hole?**
When updating a stripe in RAID 4/5/6, data and parity must be written; if this is interrupted by a power failure, the parity can become inconsistent with the data, and a later disk failure gives corruption that RAID cannot repair. Copy-on-write file systems avoid the problem because a stripe is never partially overwritten - it is either entirely old or entirely new.

**94. How does flash/SSD work, and what is write amplification?**
Flash can be read and written in **pages**, but erased only in whole **erase blocks**. An **FTL** (Flash Translation Layer) maps logical blocks to physical ones and handles the fact that a page must be written to a new location because it cannot be overwritten before the block is erased (out-of-place update). **Wear leveling** spreads writes across the blocks because each block tolerates a limited number of cycles. **Write amplification** is the ratio of physically written bytes to logically written bytes - it increases when garbage collection must copy valid pages out of a block before erasing it. **TRIM** helps the FTL know which pages are free.

## Part 12 - Security (95–100)

**95. What is the difference between authentication and authorisation?**
**Authentication** is proving who you are (password, key, biometrics, certificate). **Authorisation** is deciding what you are allowed to do (permissions, ACLs, capabilities). Authentication comes first; authorisation presupposes an identity.

**96. Why do you salt password hashes?**
Without a salt, the same password gives the same hash, so an attacker can build one **rainbow table** and look up every hash in every stolen database. With a unique, random salt per user (typically 16 bytes), the hash must be computed separately per user, and precomputation costs as much as brute-forcing that one user. The salt also hides that two users have the same password. The salt is not secret - it sits next to the hash. A salt does not help against targeted brute force; that is the job of a **slow KDF** (bcrypt, scrypt, Argon2, PBKDF2).

**97. How can an ordinary user modify `/etc/shadow`?**
`/etc/shadow` is owned by root with mode 0600/0640, so the user cannot write it. `/usr/bin/passwd` has the **setuid bit** set (`-rwsr-xr-x`), so when a user runs it, the kernel sets the process's **effective UID** to the file's owner (root). The program therefore runs with root privileges, verifies the old password, hashes the new one with a salt and a slow KDF, locks the database (`lckpwdf`) and writes atomically. The risk is that the whole program is root - any bug (buffer overflow, format string, path traversal) is a root compromise, so setuid programs must be small, audited and drop privileges early.

**98. What is a buffer overflow, and what defences exist?**
A buffer overflow happens when a program writes more data than the buffer can hold, overwriting adjacent memory - on the stack typically the saved frame pointer and the **return address**. The attacker can overwrite the return address with the address of shellcode or a ROP chain and take control. `gets()` is classically unsafe because it does not know the buffer bound; `fgets(buf, sizeof buf, stdin)` is safe. Defences: **stack canaries** (detect overwriting before return), **NX/DEP** (the stack cannot be executed), **ASLR** (randomises addresses) and bounds checking/CFI. None of them is watertight alone.

**99. What is TOCTOU, and how do you avoid it?**
**Time-of-check to time-of-use**: the program checks a condition (e.g. that a file is readable by the user) and acts on it later, and in the meantime the attacker can change the state (replace the file with a symlink). It is a race condition in security-critical code. The solution is to make check and use atomic - open the file once and use the file descriptor (`openat` with `O_NOFOLLOW`), or use `fstat` on the opened fd instead of `stat` on the path.

**100. What is the principle of least privilege, and what is the TCB?**
**Least privilege** means every component should have only the rights it needs for the task, and no more - a browser should not be able to write to `/etc`, and a driver should not run in ring 0 if it can run in user space. The **TCB** (Trusted Computing Base) is the totality of code and hardware that must be correct for the security policy to hold - the kernel, the MMU and everything running in kernel mode. The smaller the TCB, the fewer places a bug can become a security breach; that is the core argument for microkernels (seL4 ~10k lines vs. Linux tens of millions).

---

## Final tips before the exam

- **Calculation exercises** are almost guaranteed: page-table size, TLB hits, average rotational latency, metadata size for large files (FAT vs. FFS vs. extents), directory link counts, CPU utilisation in scheduling.
- **Code exercises** from previous exams: `fork`/`exec`/`wait` shell, pthreads with mutex, semaphore deadlock (see `sem-deadlock.c`), `fops` (open/write/fsync/unlink), signal handler.
- **Always justify** with *why* - examiners look for mechanism + consequence, not just the definition.
- Use `OBL1-OS.md`, `OBL2-OS.md`, `OBL3-OS.md` and `OS-OBL4.md` as the answer key - they cover almost the entire curriculum with good phrasing.

---

To save this over `plan.md`, switch to Agent mode (or another agent with write access) and ask me to write it.