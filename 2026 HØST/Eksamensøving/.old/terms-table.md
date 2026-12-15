# Part 0 - Foundations

## 0.1 Hardware

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Computer system | CPU(s) + memory + I/O devices + buses + the software running on them | vs. CPU: the CPU is one component | A laptop, a server, a phone |
| ISA | The contract between hardware and software: instructions, registers, privilege levels, memory model | vs. microarchitecture: ISA is *what* you program, microarchitecture is *how* it is built | x86-64, ARMv8, RISC-V |
| Microarchitecture | The concrete implementation of an ISA: pipeline, caches, out-of-order width | vs. ISA: two chips can share an ISA and differ completely inside | Zen 4, Golden Cove, Apple M-series |
| CPU / processor | The unit that fetches, decodes and executes instructions | vs. core: a package holds several cores | One socket with 32 cores |
| Core | One independent execution pipeline with its own register file and L1 | vs. hardware thread: SMT interleaves two register sets on one pipeline | 8-core CPU |
| Hardware thread (SMT) | A second logical CPU presented by one core, sharing its execution units and caches | vs. core: SMT gives ~20-30 % extra throughput, not 100 % | Intel Hyper-Threading, AMD SMT |
| Socket | The physical CPU package and its motherboard connector | vs. core: one socket holds many cores | 2-socket server = 64 cores |
| NUMA | Multiprocessor where each socket has local DRAM and remote access is slower | vs. UMA: all memory equidistant | Thread migration across sockets costs latency |
| SMP | All CPUs identical, sharing one physical address space and one OS image | vs. AMP: one master CPU runs the OS, others run bare-metal tasks | Standard multicore Linux |
| Cache hierarchy | L1 per core (~32 KiB, 4 cyc), L2 per core (~256 KiB-2 MiB, 12 cyc), L3 per socket (tens of MiB, 40 cyc), DRAM (~250 cyc) | vs. TLB: the TLB caches translations, not data | Working set larger than L3 → DRAM-bound |
| RAM / DRAM | Volatile byte-addressable main memory holding code and data | vs. storage: RAM is volatile and byte-addressable; storage is persistent and block-addressable | 32 GiB DDR5 |
| Volatile / non-volatile | Loses / retains contents without power | - | DRAM vs. flash, HDD, NVRAM |
| Peripheral / I/O device | Anything outside CPU and RAM | vs. controller: the device's own embedded processor speaking the bus protocol | Disk, NIC, GPU, timer |
| Bus | Shared interconnect carrying addresses, data and control | vs. fabric: PCIe is switched point-to-point, not a shared bus | PCIe, memory bus, DMI |
| DMA | A device transfers data directly to/from RAM without CPU involvement, then interrupts | vs. PIO: the CPU copies each word itself | NIC DMAs a packet into a ring buffer |
| MMIO | Device registers appear at physical addresses, accessed with ordinary load/store | vs. port I/O: a separate 64 KiB address space with `in`/`out` | Writing a NIC register |
| Interrupt controller | Hardware collecting device interrupt lines and delivering them to a CPU | vs. interrupt vector: the number identifying the handler | APIC (x86), GIC (ARM) |
| Timer | Hardware raising a periodic interrupt, giving the kernel its preemption tick | vs. TSC: a free-running cycle counter read with `rdtsc` | 100-1000 Hz tick |
| MMU | Hardware translating every virtual address to physical and enforcing protection | vs. TLB: the MMU's translation cache | Page-table walk on a TLB miss |
| IOMMU | An MMU for devices: translates the addresses a device DMAs to | vs. MMU: protects memory from devices, not from the CPU | Intel VT-d, AMD-Vi; safe VM passthrough |
| Sector | The smallest unit a disk can physically read or write | vs. block: the file system's allocation unit, a multiple of the sector | 512 B or 4 KiB ("4Kn") |
| Page / frame | A page is a fixed-size virtual unit; a frame is a physical unit of the same size | vs. segment: variable size | 4 KiB pages, 2 MiB huge pages |

## 0.2 Software

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Program | A passive file on disk containing instructions and initial data | vs. process: a program *in execution* with state | `/bin/ls` |
| Kernel | The privileged core running in kernel mode that owns the hardware | vs. OS: the OS includes libraries, daemons and utilities | Linux `vmlinuz` |
| Operating system | Kernel + system libraries + daemons + utilities forming the platform | vs. shell: the shell is an ordinary user program | Ubuntu, Windows, macOS |
| Shell | A user-space command interpreter that reads commands and starts processes | vs. kernel: not privileged, not part of the kernel | `bash`, `zsh`, `fish` |
| Firmware | Software in non-volatile memory running before/independently of the OS | vs. bootloader: firmware loads the bootloader | UEFI, SSD controller firmware |
| Bootloader | Loads the kernel into memory and jumps to it | vs. firmware: runs after firmware, before the kernel | GRUB, systemd-boot, U-Boot |
| Hypervisor / VMM | Software that creates and runs virtual machines | vs. container runtime: containers share the host kernel | KVM, Xen, ESXi |
| Userland | Everything running outside kernel mode | vs. kernel: unprivileged | init, daemons, applications |
| Library | Reusable code linked into programs | vs. syscall: a library call may never enter the kernel | `strlen` vs. `open` |
| libc | The C standard library implementation | vs. kernel: implements the user-side of the syscall ABI | glibc, musl, bionic |
| API | Source-level contract: names, types, semantics | vs. ABI: binary-level contract - calling convention, struct layout, syscall numbers | Same API, different ABI |
| ABI | Binary-level contract between compiled code and the system | vs. API: source compatibility without binary compatibility | x86-64 System V ABI |
| POSIX | IEEE 1003 standards defining the Unix API surface | vs. Linux: Linux is mostly POSIX-compliant, not certified | `fork`, `open`, `pthread_*` |
| Syscall interface | The kernel's ABI: numbered entry points invoked by a specific instruction | vs. library API: one layer below it | `syscall` (x86-64), `svc` (ARM64) |
| Policy vs. mechanism | Mechanism = the primitive capability; policy = the decision of when and for whom | Separating them lets one kernel serve many policies | Mechanism: context switch; policy: CFS vs. EDF |
| Orthogonality | Features do not interfere; changing one does not force changes in another | vs. coupling: coupled features must change together | `fork` and `exec` are orthogonal |
| TCB (Trusted Computing Base) | All hardware and software that must be correct for the security policy to hold | vs. TCB (Thread Control Block): same acronym, unrelated | Microkernel TCB ≈ 10 kLOC |
| Reference monitor | The component that mediates every access, is tamper-proof and verifiable | vs. security kernel: the reference monitor's implementation | Kernel permission checks on `open` |

---

# Part 1 - OS structure

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Monolithic kernel | All OS services in one binary in one kernel address space | vs. microkernel: no isolation inside | Linux, BSD, MS-DOS |
| Microkernel | Only address spaces, threads, IPC and scheduling in kernel mode; the rest as user servers | vs. monolithic: tiny TCB, IPC overhead | seL4, QNX, MINIX 3 |
| Hybrid kernel | Monolithic kernel with some subsystems structured as servers or message-passing | vs. microkernel: still mostly in kernel mode | Windows NT, macOS XNU |
| Layered OS | Strict hierarchy where layer *n* calls only layer *n-1* | vs. monolithic: clean but slow | THE system (Dijkstra) |
| Modular kernel / LKM | Monolithic kernel whose components load and unload at runtime, still in kernel mode | vs. user-space driver: a module bug is fatal | Linux `.ko`, `modprobe` |
| Exokernel | Kernel only multiplexes raw hardware securely; libraries implement abstractions | vs. microkernel: even less in the kernel | MIT Exokernel, Nemesis |
| Unikernel | Single-address-space image with the app plus only the OS code it needs, on a hypervisor | vs. container: no shared kernel, but no isolation inside | MirageOS, IncludeOS |
| Virtual machine | A complete emulated computer running an unmodified OS | vs. container: a VM has its own kernel | VirtualBox guest |
| Type-1 hypervisor | Runs directly on hardware; guests run in a less-privileged mode | vs. type-2: no host OS underneath | Xen, ESXi, Hyper-V, KVM |
| Type-2 hypervisor | Runs as an application on a host OS | vs. type-1: extra layer, slower | VirtualBox, VMware Workstation |
| Trap-and-emulate | Run guest privileged instructions unprivileged so they trap, then emulate the effect | Requires all sensitive instructions to be privileged | Classic x86 virtualisation |
| Binary translation | Rewrite guest code on the fly to replace sensitive instructions | vs. trap-and-emulate: works when instructions are sensitive but not privileged | Early VMware on x86 |
| Paravirtualisation | The guest is modified to issue hypercalls instead of sensitive instructions | vs. full virtualisation: needs a modified guest, much faster I/O | Xen PV, virtio |
| Hardware-assisted virtualisation | CPU support for running guests natively (VT-x/AMD-V, EPT/NPT) | vs. shadow page tables: no software maintenance | `VMXON`, `VMLAUNCH` |
| Shadow page table | Hypervisor copy mapping guest-virtual to machine-physical, kept in sync by write protection | Superseded by EPT/NPT | Older VMware/Xen |
| VM exit / entry | Transition guest → hypervisor and back | Cost ~1-2 µs | Reason I/O-heavy guests use virtio |
| Container | Isolated process group sharing the host kernel, confined by namespaces and cgroups | vs. VM: no hypervisor, weaker isolation | Docker, Podman |
| Namespace | Kernel object giving a process its own view of a global resource | vs. cgroup: namespaces control *visibility*, cgroups control *usage* | `CLONE_NEWPID`, `CLONE_NEWNET` |
| Cgroup | Kernel mechanism accounting for and limiting resource usage of a process group | vs. namespace: limits, not visibility | `memory.max`, `cpu.weight` |

---

# Part 2 - The kernel abstraction

## 2.1 Modes and transitions

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Mode / privilege level | The CPU's current authority level | vs. mode bit: a single flag some architectures expose | x86 rings 0-3; ARM EL0-EL3 |
| Kernel mode | All instructions permitted; full access to memory and devices | vs. user mode: privileged instructions fault | Running a syscall handler |
| User mode | Privileged instructions fault; memory filtered by the MMU | vs. kernel mode: the only exit is a trap | Any application |
| Privileged instruction | An instruction that faults in user mode | vs. sensitive instruction: sensitive ⊃ privileged, not always equal | `hlt`, `cli`, `mov cr3`, `in`/`out` |
| Sensitive instruction | An instruction whose behaviour depends on privilege or configuration registers | vs. privileged: the set that must trap for virtualisation | `popf` on old x86 |
| Trap | Synchronous transfer to the kernel caused by the executing instruction | vs. interrupt: asynchronous, device-caused | `syscall`, `int3` |
| Interrupt | Asynchronous hardware signal causing a jump to a handler | vs. trap: unrelated to the current instruction | Timer, disk completion, NIC |
| Exception | Synchronous condition detected while executing an instruction | Umbrella term covering faults, traps and aborts | Page fault, divide by zero |
| Fault | An exception where the instruction can be restarted after the handler fixes the cause | vs. trap: saved PC points at the *faulting* instruction | Page fault, alignment fault |
| Trap (CPU sense) | An exception reported after the instruction completes | vs. fault: saved PC points at the *next* instruction | Breakpoint, syscall |
| Abort | An unrecoverable exception | vs. fault: cannot be restarted | Machine check, double fault |
| Signal | A software notification delivered to a process | vs. interrupt: delivered on return to user mode, not immediately | SIGSEGV, SIGINT, SIGCHLD |
| Upcall | A call from the kernel into user code | vs. syscall: the opposite direction | Signal handler, scheduler activation |
| System call | A controlled entry into the kernel to request a service | vs. function call: changes mode, stack and validation | `read`, `fork`, `mmap` |
| Trap table / IDT | Kernel-configured array mapping vector numbers to handlers | vs. GDT: describes segments, not handlers | Loaded with `lidt` |
| Interrupt vector | The index identifying the cause | vs. IRQ: the hardware line number, mapped to a vector | 14 = page fault, 128 = legacy syscall |
| ISR / handler | The kernel function that runs on a trap | vs. bottom half: deferred work that may sleep | Timer ISR, page-fault handler |
| Bottom half | Deferred interrupt work (softirq, tasklet, workqueue) | vs. ISR: runs later, may sleep (workqueues) | Network receive processing |
| Kernel stack | A per-thread stack in kernel memory used in kernel mode | vs. user stack: untrusted, may be anywhere | 16 KiB per thread on x86-64 |
| copy_from_user / copy_to_user | Kernel helpers copying across the boundary while validating pointers and handling faults | vs. raw dereference: never safe on user pointers | `read(fd, buf, n)` copying out |
| Argument validation | Checking every syscall argument: ranges, lengths, flags, fd validity, permission | vs. trusting the caller: a classic vulnerability | `EFAULT` on a bad pointer |
| Return convention | Linux returns the result in `rax`; `[-4095,-1]` encodes `-errno` | vs. errno directly: libc translates | `return -1; errno = E...` |
| errno | A thread-local integer set by libc on failure | vs. return value: the value says *that* it failed, errno says *why* | `EINTR`, `EAGAIN`, `ENOENT` |
| Mode switch | The CPU changing privilege level | vs. context switch: mode switch need not change threads | A fast syscall returns to the same thread |
| Context switch | Saving one thread's state into its TCB and restoring another's | vs. process switch: additionally changes the address space | Thread switch inside one process |
| Process switch | A context switch that also changes CR3, invalidating the TLB | vs. thread switch: no address-space change | Switching between two programs |
| Preemption | Forcibly taking the CPU away from a running thread | vs. cooperative yield: voluntary | Timer expiry |
| Timer tick / jiffy / HZ | The periodic timer interrupt; `HZ` is its frequency; a jiffy is one period | vs. tickless: the timer is programmed only when needed | `HZ=250` → 4 ms jiffies |

## 2.2 Process abstraction

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Process | A program in execution: address space + threads + kernel state | vs. thread: the unit of scheduling inside it | A running `bash` |
| Address space | The set of addresses a process may reference, with mappings and permissions | vs. physical memory: the virtual view | text, data, bss, heap, stack, mmap |
| Text segment | Executable machine code; read-only and shareable | vs. data: not writable | `.text` |
| Data segment | Initialised globals and statics with non-zero values | vs. BSS: occupies space in the file | `int x = 5;` |
| BSS | Zero-initialised or uninitialised globals and statics | vs. data: occupies no file space, zero-filled at load | `int big[1000000];` |
| Heap | Dynamically allocated memory growing upward | vs. stack: manual lifetime, outlives the call | `malloc`, `new` |
| Stack | Per-thread LIFO region of call frames | vs. heap: automatic, freed on return | Locals, return addresses |
| Guard page | An unmapped page below the stack so overflow faults | vs. canary: detects overwrite, does not prevent it | Stack overflow → SIGSEGV |
| Null page | Address 0 deliberately unmapped | vs. guard page: catches NULL dereferences | `*NULL` → immediate crash |
| PCB | The kernel's per-process record | vs. TCB: per-thread record | Linux `task_struct` |
| TCB (Thread Control Block) | The per-thread record: registers, kernel stack, state, priority | vs. PCB: per-thread, not per-process | Saved context on a switch |
| Ready | Runnable, waiting for a CPU | vs. running: not executing yet | In the run queue |
| Running | Executing on a CPU now | vs. ready: has the CPU | At most one per core |
| Blocked / waiting | Cannot run until an event occurs | vs. ready: not runnable | Waiting on `read` |
| Terminated / zombie | Finished, awaiting reaping | vs. orphan: still alive | Exit status not yet collected |
| Zombie | A terminated process whose status has not been collected | vs. orphan: dead vs. alive | Parent never calls `wait` |
| Orphan | A process whose parent died | vs. zombie: still running | Re-parented to PID 1 |
| Daemon | A long-lived background process detached from any terminal | vs. service: a daemon managed by systemd | `sshd`, `cron` |
| PID / TGID / PPID | Process ID; thread-group ID; parent PID | In Linux every thread has a TID but shares the TGID | `getpid()` returns the TGID |
| Process group / session | A set of processes signalled together; a set of groups tied to one terminal | vs. thread group: kernel-level, not job-control | `Ctrl-C` signals the foreground group |
| fork() | Creates a child that is a copy of the parent (COW) | vs. `vfork`: shares the address space | Returns 0 in child, PID in parent |
| vfork() | Child shares the parent's address space; parent is suspended until exec/exit | vs. `fork`: no page-table copy | Avoids copy cost before `exec` |
| clone() | The Linux primitive behind both fork and pthread_create, parameterised by `CLONE_*` flags | vs. fork: explicit control over what is shared | `CLONE_VM`, `CLONE_THREAD` |
| exec family | Replaces the process's program image | vs. fork: fork copies, exec replaces | `execve`, `execvp` |
| exit() / _exit() | Terminate the process, leaving a zombie with the status | `exit` flushes stdio and runs atexit; `_exit` does not | `_exit` is async-signal-safe |
| wait() / waitpid() | Block until a child changes state, reap it, return its status | vs. `waitid`: more options | `WIFEXITED`, `WEXITSTATUS` |
| Spawn | The fork+exec idiom | vs. `posix_spawn`: a single optimised call | Shell starting a command |
| Process creation cost | Copying page tables, allocating task_struct and kernel stack, duplicating the fd table | vs. thread creation: no address-space copy | `fork` is ~100 µs, a thread ~10 µs |

## 2.3 Boot and virtualisation

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Boot sequence | Power-on → firmware → bootloader → kernel → init | vs. resume: restoring from hibernation | Cold boot |
| BIOS vs. UEFI | 16-bit real mode with MBR vs. 32/64-bit with GPT, EFI executables and Secure Boot | vs. each other: UEFI is the modern replacement | UEFI Secure Boot |
| initramfs | A small in-memory root file system with the drivers needed to mount the real root | vs. initrd: a compressed image rather than a mounted fs | LUKS unlock at boot |
| Device tree / ACPI | Two ways to describe hardware to the kernel | Device tree for ARM/embedded, ACPI for x86 servers | `.dtb`, AML bytecode |
| Kernel module | Loadable kernel code | vs. user-space driver: a module bug is fatal | `nvme.ko`, `ext4.ko` |

---

# Part 3 - The programming interface

## 3.1 File descriptors and I/O

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| File descriptor | A small integer indexing the process's fd table | vs. OFD: the fd is an index, the OFD is the object | 0, 1, 2 = stdin, stdout, stderr |
| fd table | Per-process array of pointers to open file descriptions | vs. system-wide file table: per-process | Inherited across `fork` |
| Open file description | The kernel object created by `open`: offset, flags, mode, inode pointer | vs. inode: the OFD is per-open, the inode is per-file | `fork` shares the OFD |
| Inode | The metadata record for a file | vs. dentry: the name lives in the dentry | `st_ino` |
| File offset | Position of the next read/write within the OFD | vs. file size: independent | Advanced by `read` |
| dup / dup2 / dup3 | Create a new fd referring to the same OFD | vs. `open`: a new OFD with a new offset | Shell redirection |
| fcntl | Multiplexed fd operation: duplicate, flags, locks, async notification | vs. `ioctl`: device-specific | `F_SETFL`, `F_SETLK` |
| O_CLOEXEC | Close the fd automatically on `exec` | vs. `FD_CLOEXEC`: the same flag set after the fact | Prevents fd leaks into children |
| open flags | `O_RDONLY`, `O_CREAT`, `O_EXCL`, `O_TRUNC`, `O_APPEND`, `O_NONBLOCK`, `O_SYNC`, `O_DIRECT`, `O_NOFOLLOW` | `O_EXCL` gives atomic create-if-not-exists | Lock files |
| Buffered vs. unbuffered I/O | Buffered absorbs the operation in libc or the page cache; unbuffered forces the device | `write` returning does not mean durable | `fsync` for durability |
| Blocking I/O | The call sleeps until it can complete | vs. non-blocking: returns `EAGAIN` | Default for files and pipes |
| Non-blocking I/O | Returns immediately with `EAGAIN` if it cannot proceed | vs. async I/O: no completion notification | `O_NONBLOCK` |
| Asynchronous I/O | The call returns immediately; completion is signalled later | vs. non-blocking: you are told when it finishes | POSIX AIO, `io_uring` |
| Level-triggered | You are told whenever the fd *is* ready | vs. edge-triggered: told only when it *becomes* ready | `epoll` default |
| Edge-triggered | You are told only on a readiness transition, so you must drain fully | vs. level-triggered: partial reads hang forever | `EPOLLET` |
| select / poll / epoll | Readiness notification for many fds | `select` O(n) with a limit; `epoll` O(1) per event | Event loops |
| ioctl | A catch-all syscall for device-specific operations | vs. `read`/`write`: not data transfer | Set terminal size, NIC flags |
| mmap | Map a file or anonymous memory into the address space | vs. `read`: avoids the copy, shares the page cache | `MAP_SHARED`, `MAP_PRIVATE` |
| brk / sbrk | Grow/shrink the heap by moving the program break | vs. `mmap`: contiguous, limited | glibc small allocations |
| malloc / free | User-space heap allocator | vs. `mmap`: sub-page granularity | `malloc(64)` |
| Memory leak | Allocated memory becomes unreachable without being freed | vs. use-after-free: the opposite error | Detected by Valgrind/ASan |
| Stack overflow | Exhausting the stack via recursion or a huge local array | vs. buffer overflow: writing past a buffer's end | SIGSEGV on the guard page |

## 3.2 IPC

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| IPC | Any kernel-mediated mechanism for isolated processes to exchange data or synchronise | vs. threads: threads share memory directly | Pipes, sockets, shared memory |
| Pipe | A unidirectional byte stream with a kernel buffer | vs. FIFO: only between related processes | `ls \| grep` |
| FIFO / named pipe | A pipe with a name in the file system | vs. pipe: unrelated processes can open it | `mkfifo /tmp/f` |
| Socket | A bidirectional endpoint addressed by family and address | vs. pipe: two-way, possibly networked | `AF_INET`, `AF_UNIX` |
| UNIX domain socket | A socket addressed by a filesystem path or abstract name | vs. TCP loopback: skips the network stack | systemd, Docker |
| Message queue | A kernel queue of discrete messages | vs. pipe: preserves message boundaries | POSIX `mq_open` |
| Shared memory | The same physical pages mapped into several address spaces | vs. message passing: zero copy, no synchronisation | `shm_open` + `mmap` |
| Semaphore (IPC) | A kernel-persistent counting semaphore usable across processes | vs. pthread mutex: process-private unless in shared memory | POSIX `sem_open` |
| Signal handler | A function that runs on signal delivery | vs. thread: interrupts any instruction | Must be async-signal-safe |
| Signal mask | Per-thread set of signals whose delivery is deferred | vs. handler: mask blocks, handler handles | Protect critical sections |
| SIGKILL / SIGSTOP | Cannot be caught, blocked or ignored | vs. SIGTERM: catchable | Guaranteed termination |
| EINTR | A syscall returned early because a signal was delivered | vs. EAGAIN: would block, not interrupted | Retry or use `SA_RESTART` |
| SIGPIPE | Raised when writing to a pipe with no reader | vs. EPIPE: the errno if SIGPIPE is ignored | Why `head` terminates the writer |
| IPC cost | At least one syscall, often two context switches | vs. function call: ~1 ns vs. ~1-20 µs | Why threads beat processes for shared data |
| Framing | A byte stream has no message boundaries | vs. datagrams: boundaries preserved | Length prefixes, delimiters |

## 3.3 The shell

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Shell | A user-space command interpreter | vs. kernel: not privileged | `bash` |
| Builtin | A command implemented inside the shell process | vs. external command: needs fork+exec | `cd`, `export` |
| Pipeline | `a \| b \| c`: n-1 pipes, n children, dup2 and exec | vs. redirection: files instead of pipes | `ps aux \| grep ssh` |
| Redirection | `>`, `>>`, `<`, `2>` via `open` + `dup2` in the child | vs. pipeline: file target | `cmd > out.txt` |
| Job control | Foreground/background jobs via process groups and SIGTSTP/SIGCONT | vs. session: a group of jobs | `Ctrl-Z`, `fg`, `bg` |
| Exit status | An 8-bit value; 0 conventionally means success | vs. errno: per-call, not per-process | `$?` |
| Environment | The `envp` array inherited across `exec` | vs. shell variable: not exported | `PATH`, `HOME` |
| PATH | Colon-separated directories searched for bare command names | vs. absolute path: no search | A `PATH` containing `.` is a security risk |

---

# Part 4 - Threads and concurrency

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Thread | The unit of execution and scheduling inside a process | vs. process: shares the address space | `pthread_create` |
| Concurrency | Several tasks logically in progress at once | vs. parallelism: physically simultaneous | Interleaving on one core |
| Parallelism | Several tasks executing literally at the same instant | vs. concurrency: requires multiple cores | Two threads on two cores |
| Task / job | A unit of schedulable work | In Linux `task` = `task_struct` = thread | A runnable entity |
| Kernel-level thread | A thread the kernel schedules individually | vs. user-level: visible to the kernel | Linux `clone(CLONE_THREAD)` |
| User-level thread / green thread | Threads managed by a user-space library | vs. kernel thread: no syscall per switch, no parallelism | Early Java green threads |
| M:N threading | M user threads multiplexed onto N kernel threads | vs. 1:1: better scalability of creation | Go goroutines, Java virtual threads |
| Scheduler activations | Kernel upcalls telling the library when a kernel thread blocks or a CPU appears | vs. pure user-level: avoids one block stalling all | Mach, NetBSD |
| pthreads | The POSIX thread API | vs. C11 threads: newer, thinner | `pthread_create`, `pthread_mutex_lock` |
| pthread_create | Makes a new thread ready at `start_routine(arg)` | vs. `fork`: no address-space copy | Returns 0 or an error code |
| pthread_join | Blocks until the target terminates, retrieves its value, frees resources | vs. `pthread_detach`: automatic cleanup | `pthread_join(tid, &ret)` |
| Joinable vs. detached | Joinable must be joined or leaks; detached cleans up itself | vs. each other | Detached worker threads |
| pthread_exit | Terminates the calling thread only | vs. `exit`: terminates the whole process | Delivers the value to a joiner |
| Thread-local storage | Per-thread variables | vs. globals: shared | `errno`, `__thread` |
| Reentrant function | Safe to call again before a previous call returns | vs. thread-safe: safe concurrently, may use locks | `strtok_r` vs. `strtok` |
| Thread safety | Correct behaviour under concurrent calls | vs. reentrancy: thread-safe need not be reentrant | Guarded by a mutex |
| Thread pool | A fixed set of workers consuming a task queue | vs. thread-per-request: bounds concurrency | Web server workers |
| Fork-join | Split work, run in parallel, join and combine | vs. pipeline: stages vs. divide-and-conquer | `ForkJoinPool`, OpenMP |
| Data parallelism | The same operation over different data elements | vs. task parallelism: different operations | SIMD, GPU kernels |
| Task parallelism | Different operations running concurrently | vs. data parallelism: different code | Render thread + physics thread |
| Pipeline parallelism | Stages run concurrently on different items | vs. data parallelism: staged flow | CPU pipeline, media pipeline |
| Embarrassingly parallel | No dependencies between units, near-linear speedup | vs. tightly coupled: communication-bound | Rendering independent frames |
| Amdahl's law | $S = 1/((1-p) + p/N)$; the serial fraction caps speedup | vs. Gustafson: fixed problem size | 5 % serial → max 20× |
| Gustafson's law | $S = (1-p) + pN$; scaled speedup with a growing problem | vs. Amdahl: fixed time, not fixed size | HPC scaling studies |
| Strong scaling | Fixed problem, more processors, measure time | vs. weak scaling: problem grows with processors | Benchmarking |
| Weak scaling | Problem grows proportionally with processors | vs. strong scaling: measures overhead growth | HPC |
| Speedup / efficiency | $S = T_1/T_N$; $E = S/N$ | Efficiency < 1 from serial parts, contention, imbalance | 8 cores, 6× speedup → E = 0.75 |
| Granularity | Work between synchronisation points | Fine: more parallelism, more overhead | Coarse: less overhead |
| Cache affinity | Benefit of running a thread on the core holding its working set | vs. load balance: competing goals | Avoid unnecessary migration |
| Thread migration | Moving a thread to another core | Cost: cold caches, lost TLB entries, NUMA distance | Load balancing |
| Gang scheduling | Scheduling related threads simultaneously on different cores | vs. independent scheduling: avoids waiting for an unscheduled partner | MPI rank groups |
| BSP | Bulk Synchronous Parallel: alternating compute and barrier phases | vs. asynchronous: no global barrier | MapReduce, GPU kernels |

---

# Part 5 - Synchronisation

## 5.1 The problem

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Race condition | Correctness depends on the relative timing of concurrent accesses to shared state, at least one a write | vs. data race: the formal subset with no synchronisation | `counter++` losing an increment |
| Data race | Two threads access the same location concurrently, at least one writes, with no ordering | Undefined behaviour in C/C++/Java | Detected by ThreadSanitizer |
| Atomicity | An operation appears instantaneous; no intermediate state is observable | vs. indivisible instruction: atomicity is a property, not an instruction | `atomic_fetch_add` |
| Critical section | Code accessing a shared resource that must run by at most one thread at a time | vs. remainder section: no shared access | Updating a shared counter |
| Mutual exclusion | At most one thread inside the critical section | vs. progress: exclusion alone is not enough | A lock |
| Progress | If the section is free and someone wants in, one must be admitted | vs. bounded waiting: progress allows starvation | Rules out a thread outside blocking others |
| Bounded waiting | A bound on how many others may enter before a waiter gets in | vs. progress: stronger, rules out starvation | FIFO ticket lock |
| Starvation | Runnable but never selected | vs. deadlock: the system still progresses | Low priority under a strict priority scheduler |
| Livelock | Threads keep executing and changing state but make no real progress | vs. deadlock: not blocked, just useless | Two threads retrying and colliding |
| Deadlock | A cycle of threads each waiting for a resource held by another | vs. starvation: no cycle, no permanent standstill | Two locks taken in opposite orders |

## 5.2 Hardware primitives

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Atomic instruction | A single indivisible read-modify-write with respect to all cores | vs. a lock: the primitive locks are built from | `lock xchg` |
| Test-and-set | Atomically writes 1 and returns the old value | vs. CAS: no expected value | Simplest spinlock |
| Test-and-test-and-set | Spin on a plain read, then attempt TAS | vs. TAS: avoids hammering the bus | Common spinlock form |
| Compare-and-swap | If `*p == expected`, set `*p = new`; else fail | vs. LL/SC: CAS suffers ABA | Universal primitive |
| Fetch-and-add | Atomically adds and returns the previous value | vs. CAS: no retry loop needed | Ticket locks, counters |
| LL/SC | Load-linked marks the line; store-conditional fails if any write intervened | vs. CAS: immune to ABA | ARM, POWER, RISC-V |
| Ticket lock | `ticket = FAA(&next); while (now_serving != ticket);` | vs. TAS: FIFO fairness, but one contended word | Simple fair spinlock |
| MCS lock | Each waiter enqueues its own node and spins on a flag in that node | vs. ticket lock: no coherence traffic while spinning | Scalable kernel spinlock |
| CLH lock | Queue-based, spinning on the predecessor's node | vs. MCS: better for NUMA | Linux `qspinlock` lineage |
| Backoff | Wait a random increasing delay after a failed attempt | vs. spinning: decorrelates contenders | Exponential backoff |
| Cache coherence | The protocol keeping per-core caches consistent | vs. consistency: coherence is per-location ordering | MESI, MOESI |
| False sharing | Independent variables on one cache line cause invalidation traffic | vs. true sharing: no logical sharing | Pad to 64 B |
| True sharing | Genuine sharing of the same variable | vs. false sharing: unavoidable traffic | Shared counter |
| Memory model | The rules for how one core's loads/stores may be observed out of order by another | x86: TSO; ARM: weak | A lock correct on x86 can break on ARM |
| Fence / barrier | An instruction forcing memory ordering | vs. compiler barrier: only stops the compiler | `mfence`, `dmb ish` |
| Acquire / release | Acquire prevents later ops moving before it; release prevents earlier ops moving after it | vs. seq_cst: weaker, cheaper | Lock acquire is acquire |
| Sequential consistency | One global total order consistent with program order | vs. acquire/release: strongest, most expensive | `memory_order_seq_cst` |
| volatile | Tells the compiler the value may change externally | NOT a synchronisation primitive in C/C++ | MMIO, signal flags |
| ABA problem | A CAS succeeds because the value changed A→B→A | vs. LL/SC: immune | Fixed by tagged pointers |

## 5.3 Software constructs

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Lock | An object with acquire and release | vs. semaphore: locks have ownership | `pthread_mutex_t` |
| Spinlock | A lock whose waiters busy-wait | vs. blocking lock: burns CPU, lower latency | Kernel short critical sections |
| Blocking lock | A lock whose waiters sleep and are woken on release | vs. spinlock: two context switches per acquisition | User-space mutex |
| Adaptive mutex | Spins briefly, then blocks | vs. pure spinlock: handles both regimes | Linux futex mutex |
| Futex | Fast userspace mutex: uncontended is a pure user-space atomic; only contention enters the kernel | vs. a syscall-based mutex: far cheaper uncontended | glibc `pthread_mutex` |
| Mutex | Mutual-exclusion lock with ownership | vs. binary semaphore: only the owner may unlock | `pthread_mutex_lock` |
| Semaphore | A counter with atomic P (wait) and V (post) | vs. mutex: no ownership | `sem_wait`, `sem_post` |
| Binary semaphore | A semaphore with value 0/1 | vs. mutex: no ownership, any thread may post | Signalling |
| Counting semaphore | A semaphore with value N modelling N resources | vs. binary: counts | Buffer slots |
| Condition variable | A wait queue for a predicate over shared state | vs. semaphore: waits for a condition, not a count | `pthread_cond_wait` |
| Predicate | The condition a thread waits for | vs. the CV: the CV is the mechanism, the predicate is the meaning | `!queue_empty` |
| Mesa semantics | `signal` only makes a waiter runnable; it must re-check | vs. Hoare: no immediate handoff | POSIX, Java |
| Hoare semantics | `signal` transfers control immediately to the waiter | vs. Mesa: easier to reason about, more switches | Rarely implemented |
| Lost wakeup | A signal sent between the predicate check and the wait | vs. spurious wakeup: a signal that never happened | Prevented by holding the mutex |
| Spurious wakeup | `wait` returns without any signal | vs. lost wakeup: extra wakeup vs. missing wakeup | Handled by the `while` loop |
| Barging | A new thread takes the lock ahead of a just-woken thread | vs. starvation: bounded, but unfair | Why `while` is mandatory |
| Monitor | Mutex + shared state + CVs, with only one thread active inside | vs. raw mutex+CV: encapsulated and harder to misuse | Java `synchronized` |
| Readers-writers lock | Concurrent readers or one exclusive writer | vs. mutex: allows read parallelism | `pthread_rwlock_t` |
| Reader preference | New readers may enter while a writer waits | vs. writer preference: writers starve | Read-heavy workloads |
| Writer preference | Once a writer waits, new readers block | vs. reader preference: readers starve | Write-heavy workloads |
| Fair / FIFO rwlock | Arrival order, no starvation | vs. preference schemes: lower concurrency | General purpose |
| Barrier | N threads must all arrive before any proceeds | vs. join: join waits for termination | `pthread_barrier_wait` |
| Seqlock | Readers check a sequence counter before and after and retry if it changed | vs. rwlock: readers never block or write | Read-mostly kernel data |
| RCU | Readers lock nothing; writers copy, publish atomically, free after a grace period | vs. rwlock: readers pay nothing | Linux routing tables |
| Grace period | The interval a writer waits until all pre-existing readers finish | vs. quiescent state: the marker that ends it | `synchronize_rcu()` |
| Quiescent state | A point where a thread provably holds no RCU references | vs. grace period: the state vs. the interval | Context switch, return to user |
| Lock-free | At least one thread always makes progress | vs. wait-free: every thread does | Treiber stack |
| Wait-free | Every thread makes progress in a bounded number of steps | vs. lock-free: stronger | Reference-counted reads |
| Obstruction-free | Progress if run in isolation | vs. lock-free: weaker | Transactional memory |
| Optimistic concurrency | Read without a lock, validate, retry on conflict | vs. pessimistic: lock first | CAS loops, TM |
| Transactional memory | Atomic, isolated, rollback-capable regions | vs. locks: composable | Intel TSX |
| Lock elision | Using HTM to skip taking a lock when uncontended | vs. plain locking: transparent speedup | `-fgnu-tm` |
| Priority inversion | High priority blocked by low via a medium-priority thread | vs. priority inheritance: the fix | Mars Pathfinder |
| Priority inheritance | The low holder temporarily inherits the highest waiter's priority | vs. priority ceiling: boost to a fixed level | `PTHREAD_PRIO_INHERIT` |
| Priority ceiling | The lock is assigned the priority of its highest possible user | vs. inheritance: static, no chain walking | Real-time kernels |
| Lock ordering | A global rule fixing the acquisition order | vs. try_lock: structural vs. dynamic | The practical deadlock fix |
| try_lock / timeout | Attempt without blocking, or with a deadline, then roll back | vs. blocking acquire: avoids hold-and-wait | Deadlock avoidance |
| Lock convoy | Many threads contending on one lock, collapsing throughput | vs. contention: pathological form | Fix with finer locks or RCU |
| Lock granularity | Coarse: one lock for a big structure; fine: many locks | vs. each other: simplicity vs. concurrency | Per-bucket locks in a hash table |

---

# Part 6 - Deadlock

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Deadlock | A permanent standstill from a cycle of holders and waiters | vs. starvation: no cycle, system progresses | Two locks in opposite order |
| Coffman's conditions | Mutual exclusion, hold-and-wait, no preemption, circular wait - all four required | vs. each other: breaking any one prevents deadlock | The analytical framework |
| Mutual exclusion | The resource is non-shareable and held exclusively | Largely inherent in the resource | A printer, a lock word |
| Hold-and-wait | A thread holds one resource while requesting another | A policy choice | Removable by all-at-once allocation |
| No preemption | A resource is released only voluntarily | Largely inherent | Cannot snatch a lock mid-section |
| Circular wait | A cycle of holders and requesters | A policy choice | Removable by lock ordering |
| Resource allocation graph | Bipartite graph of processes and resource types with request and assignment edges | vs. wait-for graph: the collapsed form | Single-instance analysis |
| Wait-for graph | Nodes are processes; edge Pi→Pj means Pi waits for something Pj holds | vs. allocation graph: simpler, single-instance only | Cycle = deadlock |
| Reduction algorithm | Repeatedly satisfy requests from available instances and mark finishable processes | vs. wait-for graph: handles multiple instances | Unmarked processes are deadlocked |
| Prevention | Structurally eliminate one Coffman condition | vs. avoidance: no runtime decisions | Global lock ordering |
| Avoidance | Refuse requests that would lead to an unsafe state | vs. prevention: needs future knowledge | Banker's algorithm |
| Safe state | Some ordering exists in which all processes can finish | vs. unsafe: may deadlock, not necessarily will | The safety check |
| Banker's algorithm | Simulate each request and grant only if the result is safe | vs. detection: proactive | $O(n^2 m)$ |
| Detection and recovery | Let deadlock happen, detect it, then kill, roll back or preempt | vs. avoidance: reactive | Periodic wait-for graph scan |
| Ostrich algorithm | Ignore deadlock because it is rare and detection is expensive | vs. prevention: no cost, no guarantee | What Linux and Windows do |
| lockdep | A Linux runtime validator that reports lock-order cycles | vs. static analysis: catches real execution paths | Kernel development |
| Preemptable resource | Can be taken away without harm | vs. non-preemptable: cannot | Memory vs. a printer |

---

# Part 7 - Scheduling

## 7.1 Metrics

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Arrival time | When a job becomes ready | vs. submission: may differ | Job enters the queue |
| Burst time | How long the job needs the CPU | vs. remaining time: after partial execution | 8 ms |
| Completion time | When it finishes | vs. turnaround: measured from arrival | Clock time |
| Response time | Arrival → first CPU allocation | vs. turnaround: first run vs. completion | What interactive users feel |
| Turnaround time | Arrival → completion | vs. response: total vs. first | What batch users care about |
| Waiting time | Total time in the ready queue | Turnaround - burst | Sum of queue waits |
| Throughput | Jobs completed per unit time | vs. latency: aggregate vs. per-job | Jobs/second |
| CPU utilisation | Fraction of time the CPU does useful work | vs. throughput: time-based vs. count-based | 95 % busy |
| Fairness | Comparable jobs get comparable service | vs. predictability: repeatability | No starvation |
| Predictability | A job's timing is repeatable | vs. fairness: determinism | Real-time systems |
| Overhead | Time spent scheduling rather than running | vs. useful work | Context switches |
| Response/throughput trade-off | RR gives response but poor turnaround; FIFO the reverse | Cannot optimise both | Choose by workload |

## 7.2 Algorithms

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| FIFO / FCFS | Run in arrival order, non-preemptive | vs. SJF: ignores length | Batch queues |
| LIFO | Last in, first out | vs. FIFO: starves early arrivals | Caches, stacks |
| SJF | Non-preemptive shortest total burst | vs. STCF: non-preemptive | Optimal response when all available |
| SRTF / STCF | Preemptive SJF: least remaining work | vs. SJF: preempts on a shorter arrival | Optimal turnaround |
| Exponential averaging | $\tau_{n+1} = \alpha t_n + (1-\alpha)\tau_n$ to estimate burst time | vs. exact knowledge: SJF needs the future | Predicting the next burst |
| Round Robin | Fixed quantum, rotate on expiry | vs. FIFO: preemptive and fair | Time-sharing |
| Quantum | How long a job runs before preemption | Small: good response, high overhead | 10 ms typical |
| Priority scheduling | Always run the highest-priority ready job | vs. RR: no rotation | Real-time, nice |
| Aging | Gradually raise the priority of waiting jobs | vs. static priority: prevents starvation | MLFQ promotion |
| MLFQ / MFQ | Several priority queues: RR at the top, FIFO at the bottom, demotion on quantum expiry, aging to promote | vs. RR: adapts to behaviour | Approximates SJF without knowing bursts |
| Lottery scheduling | Random ticket draw each quantum | vs. stride: probabilistic vs. deterministic | Proportional share |
| Stride scheduling | Smallest pass value runs next, then adds its stride | vs. lottery: deterministic | Proportional share |
| WFQ | Weighted fair queueing | vs. RR: arbitrary weights | Network and hypervisor scheduling |
| CFS | Linux's red-black tree keyed by vruntime; always run the smallest | vs. MLFQ: no explicit queues | Linux 2.6.23-6.5 |
| EEVDF | Earliest Eligible Virtual Deadline First; Linux's default since 6.6 | vs. CFS: adds latency targets | Modern Linux |
| nice value | -20 (highest) to +19 (lowest) weight | vs. priority: a weight, not a strict order | `nice -n 10 cmd` |
| SCHED_FIFO | RT: run until it blocks or a higher RT task arrives | vs. SCHED_RR: no rotation | RT threads |
| SCHED_RR | RT with round robin | vs. SCHED_FIFO: rotates among equals | RT threads |
| SCHED_DEADLINE | EDF with CBS bandwidth enforcement | vs. SCHED_FIFO: deadline-driven | RT workloads |
| RT throttling | Reserves ~5 % of CPU for non-RT tasks | vs. no throttling: an RT spin starves everything | Linux default |
| Rate Monotonic | Static priority: shorter period = higher priority | vs. EDF: static vs. dynamic | Periodic RT tasks |
| EDF | Dynamic priority: nearest deadline first | vs. RM: optimal at U ≤ 1 | Periodic RT tasks |
| LLF | Least laxity first | vs. EDF: more preemptions | Theoretical |
| Hard real-time | Missing a deadline is a system failure | vs. soft: quality degrades | Flight control |
| Firm real-time | The result is worthless after the deadline but the system survives | vs. hard: no failure | Video frames |
| Soft real-time | Quality degrades on a miss | vs. firm: still useful | Audio |
| WCET | Worst-case execution time | vs. average: the bound used for guarantees | Static analysis |
| Utilisation bound | Maximum total utilisation with a guarantee | RM ≈ 0.693, EDF = 1 | Schedulability test |

## 7.3 Multiprocessor scheduling

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Global run queue | One queue shared by all cores under one lock | vs. per-core: perfect balance, poor scaling | Early SMP schedulers |
| Per-core run queue | Each core has its own queue | vs. global: no lock, needs balancing | Modern schedulers |
| Load balancing | Moving tasks from loaded to idle cores | vs. work stealing: push vs. pull | Periodic balancer |
| Push migration | A balancer moves tasks to idle cores | vs. pull: initiated by the source | `load_balance` |
| Pull migration | An idle core takes work | vs. push: initiated by the destination | Idle CPU pulls |
| Work stealing | Take from your own head; steal from another's tail when empty | vs. load balancing: decentralised | Go, Java ForkJoinPool, Cilk |
| Processor affinity | Pinning a thread to a set of CPUs | Hard: enforced; soft: a hint | `sched_setaffinity` |
| NUMA-aware scheduling | Prefer cores near the thread's memory | vs. affinity: memory-driven | Large servers |
| Scheduling anomaly | Adding a processor can increase the makespan | vs. intuition: dependencies reorder | Graham's anomaly |
| Energy-aware scheduling | DVFS, big.LITTLE, race-to-idle | vs. throughput-only: power as a constraint | Mobile SoCs |

---

# Part 8 - Address translation

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Virtual address | The address a program uses; interpreted by the MMU | vs. physical: never sent directly to memory | `0x7fff...` |
| Physical address | The address on the memory bus | vs. virtual: what the DRAM sees | Frame number + offset |
| Address space | The range of virtual addresses a process may use, with mappings and permissions | vs. physical memory: the virtual view | 48-bit on x86-64 |
| MMU | Hardware translating every access and enforcing protection | vs. TLB: the MMU's cache | Page-table walk |
| Translation | VPN → PFN plus permission checks | vs. relocation: translation is per-access | Every load and store |
| Base-and-bound | Base register + bound register per process | vs. paging: contiguous, no sharing | Early minicomputers |
| Static relocation | The loader patches addresses at load time | vs. dynamic: no protection, no swapping | Early systems |
| Dynamic relocation | The MMU translates at runtime | vs. static: enables protection and paging | Base-and-bound, paging |
| Segmentation | Variable-size logical segments with (base, limit) | vs. paging: external fragmentation | x86 segments |
| Paging | Fixed-size pages and frames with a page table | vs. segmentation: internal fragmentation | 4 KiB pages |
| Page | The virtual unit | vs. frame: the physical unit | 4 KiB |
| Frame | The physical unit | vs. page: physical | PFN 0x1a2b |
| Page offset | The low bits, identical in virtual and physical form | vs. VPN: the translated part | 12 bits for 4 KiB |
| PTE | One entry per virtual page: PFN + present, RW, user, accessed, dirty, NX, COW | vs. page table: the array of PTEs | 8 B on x86-64 |
| Page table | The array or tree of PTEs, one per process | vs. inverted table: per-process vs. per-frame | Pointed to by CR3 |
| Single-level page table | One flat array covering the whole address space | vs. multi-level: 4 MiB per process on 32-bit | Simple but wasteful |
| Multi-level page table | VPN split into indices; tables allocated only if used | vs. single-level: memory proportional to what is mapped | x86-64 PML4→PDPT→PD→PT |
| Inverted page table | One entry per physical frame, hashed | vs. forward table: size proportional to RAM | PowerPC, IA-64 |
| Hashed page table | A hash table keyed by VPN | vs. inverted: keyed by virtual | Sparse 64-bit spaces |
| TLB | A small fast cache of recent translations | vs. page cache: translations vs. data | 32-2048 entries |
| TLB reach | Entries × page size | vs. cache size: coverage, not capacity | 2048 × 4 KiB = 8 MiB |
| ASID / PCID | Tags letting the TLB hold several address spaces | vs. flushing: avoids a full flush per switch | KPTI mitigation |
| TLB flush / shootdown | Invalidating entries locally or on all cores via IPI | vs. ASID: flush is the alternative to tagging | `munmap` scalability |
| Page fault | A trap when a translation cannot complete | vs. SIGSEGV: a fault is recoverable, a violation is not | First touch of a page |
| Minor fault | The page is in memory but not mapped | vs. major: no disk I/O | COW, first anonymous touch |
| Major fault | The page must be read from disk or swap | vs. minor: milliseconds vs. microseconds | Demand paging |
| Page fault handler | Validates the address, finds a frame, reads the page, installs the PTE, retries | vs. the MMU: software vs. hardware | `do_page_fault` |
| Demand paging | Pages loaded only on first access | vs. prepaging: lazy vs. eager | Program start |
| Prepaging | Loading several pages at once | vs. demand: avoids a fault burst | Readahead |
| Swap | Disk backing store for evicted pages | vs. page cache: anonymous vs. file-backed | Swap partition or file |
| Dirty bit | Set by hardware on write; a dirty page must be written back | vs. reference bit: written vs. merely read | Write-back decision |
| Reference bit | Set by hardware on any access | vs. dirty: used by clock and working-set algorithms | Page aging |
| Protection bits | Read/write/execute/user permissions in the PTE | vs. mode bits: per-page vs. per-CPU | W^X |
| NX / DEP | Marks a page non-executable | vs. canary: prevents execution, not overwriting | Defeats stack shellcode |
| Copy-on-write | Shared read-only pages copied on first write | vs. eager copy: O(page tables) instead of O(memory) | `fork` |
| EPT / NPT | A second page-table level translating guest-physical to host-physical | vs. shadow tables: hardware vs. software | Nested virtualisation |
| Huge pages / THP | 2 MiB or 1 GiB pages reducing TLB pressure | vs. 4 KiB: fewer entries, more internal fragmentation | Databases, KVM |
| VMA | Linux's descriptor for one contiguous mapped region | vs. PTE: region vs. page | Code, heap, stack, each `mmap` |
| Overcommit | Allowing more virtual memory than physical + swap | vs. strict accounting: risks the OOM killer | Linux default heuristic |
| OOM killer | Kills a process when memory cannot be reclaimed | vs. swap: last resort | `oom_score` |
| ASLR | Randomising the layout base addresses each run | vs. PIE: ASLR needs relocatable code | Defeats hard-coded addresses |
| PIE | A position-independent executable | vs. non-PIE: fixed load address | `-fPIE -pie` |
| KASLR | ASLR for the kernel image | vs. ASLR: kernel vs. user | Boot-time randomisation |
| Canonical address | On x86-64, bits 63:48 must equal bit 47 | vs. non-canonical: faults | 48-bit VA |
| Page-table walk | Traversing the levels to find a PTE | vs. TLB hit: the slow path | 4 memory accesses |
| Hardware vs. software walk | x86 walks in hardware; MIPS/SPARC trap and walk in software | vs. each other: speed vs. flexibility | TLB-miss handling |

---

# Part 9 - Caching and virtual memory

## 9.1 Cache fundamentals

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Cache | A small fast store holding a subset of a larger slower store | vs. buffer: a cache is a copy, a buffer is staging | L1/L2/L3, TLB, page cache |
| Temporal locality | Recently used items are used again soon | vs. spatial: same item vs. nearby items | Loop variables |
| Spatial locality | Items near a used item are used soon | vs. temporal: address proximity | Array traversal |
| Sequential locality | A special case of spatial with stride 1 | vs. strided: constant stride > 1 | Streaming a file |
| Cache line | The unit of transfer and tag comparison | vs. sector: a line may span several sectors | 64 B |
| Hit / miss | The line is / is not present | vs. each other | Hit rate 95 % |
| Hit rate / miss rate | Fraction of accesses that hit / miss | AMAT = hit time + miss rate × penalty | 0.95 / 0.05 |
| Tag / index / offset | Offset selects the byte, index the set, tag identifies the line | vs. each other: the three address fields | 6/6/6 bits for a 4 KiB 4-way |
| Direct-mapped | One slot per index | vs. set-associative: conflict misses | Simple L1 |
| Set-associative | N ways per set, tags compared in parallel | vs. direct-mapped: fewer conflicts, slower | 4-16 ways |
| Fully associative | Any line anywhere, all tags compared | vs. set-associative: no conflict misses, expensive | TLB, victim cache |
| Way / set | A set is a group of ways sharing an index | vs. each other | 4-way set |
| Compulsory miss | First access to a line | vs. capacity: unavoidable | Cold start |
| Capacity miss | The working set exceeds the cache | vs. conflict: unavoidable without more cache | Large working set |
| Conflict miss | Evicted because another line mapped to the same set | vs. capacity: avoidable with associativity | Two hot arrays with the same index |
| Coherence miss | Another core invalidated the line | vs. conflict: inherent to sharing | Shared counter |
| Replacement policy | Which line to evict | vs. prefetch policy: what to bring in | LRU, clock, random |
| OPT / MIN / Belady | Evict the line used furthest in the future | vs. LRU: requires the future | Reference only |
| LRU | Evict the least recently used | vs. FIFO: uses recency, not age | Near-optimal |
| Clock / second chance | A circular hand with reference bits approximating LRU | vs. exact LRU: cheap approximation | Linux page reclaim |
| NRU | Not recently used, a coarse clock variant | vs. LRU: coarser | Hardware-assisted |
| FIFO | Evict the oldest | vs. LRU: can suffer Belady's anomaly | Simple caches |
| Random | Evict a random line | vs. FIFO: no anomaly, surprisingly good | Some TLBs |
| LFU | Evict the least frequently used | vs. LRU: stale popularity | Niche |
| Belady's anomaly | More frames can mean more faults under FIFO | vs. stack algorithms: impossible | FIFO only |
| Stack algorithm | The N-frame resident set is a subset of the N+1-frame set | vs. non-stack: no anomaly | LRU, OPT |
| Write-through | Write to the cache and the next level | vs. write-back: simple, high traffic | Small caches |
| Write-back | Write only to the cache, mark dirty, flush on eviction | vs. write-through: fewer writes, more complexity | L1/L2 |
| Write-allocate | On a write miss, fetch the line into the cache | vs. no-write-allocate: pairs with write-back | Usual with write-back |
| Write-around | Bypass the cache on writes | vs. write-allocate: avoids pollution | Streaming writes |
| Prefetching | Fetching lines before they are requested | vs. demand: speculative | Stride detectors, `readahead` |
| Cache pollution | Useful lines evicted by streaming data | vs. capacity miss: caused by useless data | Non-temporal stores |
| Inclusive / exclusive caches | Inclusive: L2 contains all of L1; exclusive: L2 holds only what L1 does not | vs. each other: invalidation ease vs. capacity | Intel inclusive L3 |

## 9.2 Virtual memory

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Virtual memory | A large private contiguous address space backed by RAM and disk | vs. physical memory: the abstraction | Every modern OS |
| Working set | Pages referenced in the last Δ time units | vs. resident set: needed vs. present | Working-set model |
| Resident set | Pages actually in RAM right now | vs. working set: actual vs. required | RSS in `ps` |
| RSS | Resident set size reported by the OS | vs. VSZ: resident vs. virtual size | `top` |
| Thrashing | Sum of working sets exceeds RAM; all time goes to paging | vs. swapping: the mechanism vs. the pathology | CPU idle, disk saturated |
| Working set model | Admit a process only if enough frames remain for everyone | vs. PFF: predictive vs. feedback | Classic VM |
| WSClock | A circular list with reference bits and last-use times | vs. working set model: practical approximation | BSD, Solaris |
| PFF | Page Fault Frequency: adjust frames by fault rate | vs. working set: feedback control | Modern reclaim |
| Page cache | The kernel's cache of file contents | vs. buffer cache: file pages vs. raw blocks | `read` hits the cache |
| Buffer cache | Historically a separate cache of raw disk blocks | Unified with the page cache in modern Linux | Block device I/O |
| Dentry cache | A cache of path component → inode mappings | vs. inode cache: names vs. inodes | Fast path resolution |
| Inode cache | A cache of in-memory inodes | vs. dentry cache: metadata vs. names | `stat` |
| Slab allocator | Caches of pre-initialised kernel objects | vs. buddy allocator: objects vs. pages | `task_struct` cache |
| Buddy allocator | Power-of-two free blocks; split on alloc, merge on free | vs. slab: page-level vs. object-level | Physical page allocation |
| Memory reclaim | Freeing pages under pressure: drop clean, write back dirty, swap anonymous, shrink slabs | vs. OOM kill: reclaim first | `kswapd` |
| LRU lists (active/inactive) | Two lists per cgroup; promote on second reference, demote on reclaim | vs. exact LRU: approximate | Linux page reclaim |
| Page aging | Periodically clearing reference bits so recency decays | vs. LRU lists: the mechanism | Reclaim |
| Anonymous page | A page with no file backing | vs. file-backed: must be swapped, not dropped | Heap, stack |
| File-backed page | A page backed by a file or block device | vs. anonymous: can be dropped and re-read | mmap, page cache |
| Swap-out / swap-in | Writing an anonymous page to swap / reading it back | vs. dropping: only anonymous pages need this | Memory pressure |
| Zero page | A shared read-only page of zeros | vs. anonymous page: costs no memory until written | BSS, untouched heap |
| Zero-copy | Avoiding copies between kernel and user buffers | vs. copy-based: fewer cycles, more complexity | `sendfile`, `splice` |
| fsync / fdatasync / sync | Flush a file's data and metadata / data only / everything | vs. `write`: durability vs. buffering | Databases |
| Writeback | Asynchronous flushing of dirty pages | vs. fsync: background vs. synchronous | `dirty_ratio` |
| O_DIRECT | Bypass the page cache for this file | vs. buffered: no readahead, alignment required | Databases with their own cache |

---

# Part 10 - File systems

## 10.1 Core objects

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| File | A named persistent byte sequence with metadata | vs. directory: a file whose content is a name table | `/etc/passwd` |
| Directory | A file mapping names to inode numbers | vs. folder: the same thing, GUI terminology | `/usr/bin` |
| Path | A sequence of names resolved from the root or cwd | vs. inode: a name vs. an object | `/a/b/c` |
| Root / mount point | `/`; a directory where another file system is grafted | vs. root directory of a file system: different objects | `/mnt/data` |
| VFS | The kernel's abstraction layer over all file systems | vs. a specific file system: the interface vs. the implementation | `open` works on ext4 and NFS |
| Superblock | One per mounted file system: block size, operations, flags | vs. inode: file system vs. file | `s_op` |
| Inode | The metadata record for a file | vs. dentry: metadata vs. name | `st_ino` |
| Dentry | A directory entry: name + inode number, cached in memory | vs. inode: name vs. object | Path lookup cache |
| Metadata | Everything about a file except its data | vs. data: the payload | Permissions, size, timestamps |
| Data block | The unit in which file contents are allocated | vs. sector: FS unit vs. device unit | 4 KiB |
| Extent | A descriptor for a contiguous run: (logical start, length, physical start) | vs. block pointer: one descriptor vs. one pointer per block | ext4, XFS, NTFS |
| Indirect block | A block full of pointers to data blocks | vs. extent: pointer-per-block vs. run-per-descriptor | ext2/ext3 |
| Double / triple indirect | Pointers to blocks of pointers, one and two levels deeper | vs. single indirect: scales to larger files | ext2 large files |
| FAT | A table with one entry per cluster forming a linked list | vs. inode: no permissions, chain traversal | FAT32, exFAT |
| NTFS | A B+ tree file system built on the MFT with attributes | vs. FAT: journaling, ACLs, extents | Windows |
| MFT | Master File Table: one record per file holding its attributes | vs. inode table: record-of-attributes vs. fixed struct | `$MFT` |
| MFT record | A 1 KiB structure holding a file's attributes | vs. inode: variable attributes vs. fixed fields | Resident data |
| Resident attribute | A value stored inline in the MFT record | vs. non-resident: small values | Timestamps, short names |
| Non-resident attribute | Only a runlist inline; the data lives elsewhere | vs. resident: large values | File data |
| Runlist | (VCN, LCN, length) triples mapping file offsets to volume offsets | vs. extent list: NTFS's encoding | `$DATA` attribute |
| VCN / LCN | Virtual cluster number (file-relative) / logical cluster number (volume-relative) | vs. each other: file vs. volume coordinates | Runlist entries |
| ext2 / ext3 / ext4 | Linux extended file systems: no journal / journal / extents + delalloc + mballoc | vs. each other: successive generations | Default Linux FS |
| FFS | The BSD file system introducing cylinder groups for locality | vs. ext2: the ancestor | 4.2BSD |
| Block group / cylinder group | The locality unit: superblock copy, bitmaps, inode-table slice | vs. block: a group contains many blocks | ext4 group 0 |
| Bitmap | One bit per block or inode recording free/used | vs. free list: bitmap is O(1) lookup | Block bitmap |
| Orlov allocator | Places new directories in groups with few directories but many free blocks | vs. first-fit: locality-aware | ext3/ext4 |
| Delayed allocation | Postpone block allocation until writeback so the whole write is placed contiguously | vs. immediate allocation: better extents, more data at risk | ext4 default |
| mballoc | ext4's multi-block allocator reserving contiguous runs | vs. block-at-a-time: fewer extents | ext4 |
| htree | A B-tree-indexed directory format | vs. linear directory: O(log n) lookup | `dir_index` |
| Journaling | A write-ahead log: changes written to a journal and committed before being applied in place | vs. COW: log-then-apply vs. never-overwrite | ext3/ext4, XFS, NTFS |
| data=journal | Data and metadata both journaled | vs. ordered: safest, slowest | ext4 mode |
| data=ordered | Only metadata journaled, but data written before the metadata commits | vs. writeback: prevents garbage in new files | ext4 default |
| data=writeback | Only metadata journaled, no ordering | vs. ordered: fastest, can expose stale data | ext4 mode |
| Redo vs. undo logging | Replay committed operations / roll back uncommitted ones | vs. each other | Most FS use redo |
| Checkpoint | The point where journaled changes are applied in place and journal space is reusable | vs. commit: applied vs. recorded | Journal management |
| fsck | The consistency checker: superblock, bitmaps, link counts, directories, block ownership | vs. journal replay: full scan vs. replay | `e2fsck` |
| Copy-on-write FS | Never overwrite live data; write new blocks, update parents, commit with one root-pointer write | vs. journaling: no log, atomic by construction | ZFS, btrfs, APFS, WAFL |
| Snapshot | A read-only point-in-time view, usually a saved root pointer | vs. clone: read-only vs. writable | Rollback after a bad upgrade |
| Clone / reflink | A writable snapshot of a single file | vs. snapshot: per-file vs. per-filesystem | `cp --reflink` |
| Checksum / Merkle tree | Each block's checksum stored in its parent up to the root | vs. per-block checksum: also validates metadata | ZFS, btrfs |
| Scrub | A background pass verifying every checksum and repairing from redundancy | vs. fsck: online vs. offline | `zpool scrub` |
| LFS | Log-structured file system: all writes appended to a sequential log | vs. journaling: the whole FS is the log | LFS, NILFS2, F2FS |
| F2FS | A flash-friendly file system designed around erase blocks | vs. ext4: out-of-place updates | Android |

## 10.2 Links and names

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Hard link | A directory entry pointing to an existing inode | vs. symlink: inode vs. path | `ln a b` |
| Symbolic link | A separate file whose content is a path string | vs. hard link: can cross FS, can dangle | `ln -s a b` |
| Fast symlink | A target ≤ 60 B stored inline in the inode's `i_block` area | vs. slow symlink: no data block allocated | ext4 |
| Dangling link | A symlink whose target no longer exists | vs. valid link | After `rm` of the target |
| Link count | The number of directory entries referring to an inode | vs. reference count: link count is on-disk | `st_nlink` |
| Directory link count | 2 + number of subdirectories | vs. file link count: directories have a floor of 2 | 5 subdirs → 7 |
| `.` and `..` | Self and parent entries | `..` is a hard link, which is why it affects the parent's count | Every directory |
| rename() | Atomically replaces the destination name | vs. copy+delete: atomic vs. not | Publish a file atomically |
| Path resolution | Component-by-component lookup following symlinks with a limit | vs. inode lookup: names vs. objects | `ELOOP` on a symlink loop |
| Negative dentry | A cached record that a name does not exist | vs. positive dentry: avoids repeated failed lookups | `open` of a missing file |

## 10.3 Permissions and attributes

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Permission bits | rwx for owner, group, other | vs. ACL: nine bits vs. arbitrary lists | `0644` |
| umask | A mask subtracted from the default creation mode | vs. chmod: creation vs. after the fact | `umask 022` |
| setuid | Run with the file owner's effective UID | vs. setgid: user vs. group | `/usr/bin/passwd` |
| setgid | Run with the file's group; on a directory, new files inherit the group | vs. setuid: group vs. user | Shared project dirs |
| Sticky bit | On a directory, only the owner may delete or rename | vs. setgid: deletion vs. inheritance | `/tmp` |
| ACL | Per-file lists of (user/group, permissions) with a mask | vs. mode bits: arbitrary vs. nine | `setfacl` |
| xattr | Arbitrary name/value metadata attached to a file | vs. ACL: general vs. specific | SELinux labels |
| Capability (Linux) | A fine-grained privilege split out of root | vs. setuid: per-privilege vs. all-or-nothing | `CAP_NET_BIND_SERVICE` |
| File locking | `flock` (whole file, inherited) vs. `fcntl` (byte ranges, per-process) | Advisory vs. mandatory | Databases |
| Quota | Per-user or per-group limits on blocks and inodes | vs. cgroup: FS-level vs. system-level | `quota -u` |
| Sparse file | A file with holes that read as zeros but occupy no blocks | vs. dense: `st_size` vs. `st_blocks` | VM images |
| Hole | An unallocated region inside a sparse file | vs. zero-filled block: no storage | `fallocate --punch-hole` |

## 10.4 Durability and consistency

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Crash consistency | After a crash at any instant, the FS satisfies its invariants | vs. durability: consistency vs. no data loss | Journaling, COW |
| Write ordering | Controlling the order writes reach the device | vs. writeback: ordering vs. timing | Data before metadata |
| Torn write | A write only partially applied because of a crash | vs. lost write: partial vs. absent | Handled by checksums or COW |
| Atomic metadata update | An update that fully happens or does not happen | vs. multi-step update: needs journaling or COW | `rename` |
| fsync barrier | `fsync` on the file guarantees data; on the directory guarantees the name | vs. `write`: durability vs. buffering | `fsync(fd); fsync(dirfd)` |
| Unclean shutdown | A shutdown without unmounting | vs. clean: requires journal replay or fsck | Power loss |
| Mount options | `ro`, `noatime`, `sync`, `data=ordered`, `noexec`, `nosuid`, `nodev` | vs. per-file flags: mount-wide | `nosuid` on removable media |
| atime / mtime / ctime / crtime | Last access / data modification / inode change / creation | vs. each other: what changed | `relatime` reduces atime writes |
| stat / statx | Syscalls returning inode metadata | vs. `lstat`: follows symlinks or not | `st_size`, `st_blocks` |
| File handle / generation | A persistent inode identifier plus a reuse detector | vs. path: stable across renames | NFS |
| Orphan list | Inodes open but with no links, freed when the last fd closes | vs. zombie: files vs. processes | Deleted-but-open files |
| Journal replay | Re-executing committed transactions after a crash | vs. fsck: replay vs. full scan | Mount after power loss |
| Discard / TRIM | Telling the device which blocks are free | vs. `fstrim`: online vs. batched | SSD longevity |

---

# Part 11 - Storage systems

## 11.1 Hard disks

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| HDD | Magnetic rotating storage: platters, spindle, heads, tracks, sectors | vs. SSD: mechanical vs. electronic | Bulk storage |
| Platter / spindle / RPM | The disk surface, the motor, its rotation speed | vs. each other: components | 7200 RPM |
| Track / cylinder / sector | A concentric ring; the same track on all platters; the smallest addressable unit | vs. block: sector is physical | 512 B sectors |
| Seek time | Time to move the head to the target track | vs. rotational latency: arm vs. rotation | 3-10 ms |
| Rotational latency | Time for the sector to rotate under the head; average half a revolution | $60/(2 \cdot \text{RPM})$ s | 4.17 ms at 7200 RPM |
| Transfer time | Time to read the data once positioned | vs. access time: excludes seek and rotation | size / rate |
| Access time | Seek + rotational latency + transfer | vs. latency: the full cost | ~10 ms random 4 KiB |
| IOPS | I/O operations per second | vs. throughput: operations vs. bytes | 150 HDD, 500k SSD |
| Queue depth | Outstanding requests a device can handle | vs. concurrency: device vs. software | NVMe 64 K queues |
| NCQ | The drive reorders queued requests to minimise seek and rotation | vs. OS scheduling: device-side | SATA |
| SMR / CMR | Shingled (dense, sequential-write) vs. conventional recording | vs. each other: density vs. random-write performance | Archive drives |
| FCFS (disk) | Serve in arrival order | vs. SSTF: fair, no optimisation | Baseline |
| SSTF | Nearest request first | vs. SCAN: good throughput, starves far requests | Simple optimiser |
| SCAN / elevator | Sweep back and forth serving in order | vs. SSTF: fair and efficient | Classic disk scheduler |
| C-SCAN | Sweep one direction only, return without serving | vs. SCAN: more uniform waits | Fair variant |
| LOOK / C-LOOK | Reverse at the last pending request, not the physical end | vs. SCAN: avoids unnecessary travel | Practical variant |
| Deadline scheduler | Per-request deadlines with a sorted queue | vs. CFQ: latency guarantees | `mq-deadline` |
| CFQ / BFQ | Per-process queues with time slices | vs. deadline: fairness for interactive | Desktop Linux |
| none (blk-mq) | No reordering; rely on the device | vs. deadline: best for NVMe | Modern default for SSD |

## 11.2 Flash / SSD

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Flash / NAND | Non-volatile storage where cells hold charge | vs. HDD: no moving parts | SSD, eMMC, SD |
| Page / erase block | Read/write unit / erase unit | vs. each other: 4-16 KiB vs. 1-8 MiB | Out-of-place updates |
| SLC / MLC / TLC / QLC | 1/2/3/4 bits per cell | vs. each other: density vs. endurance | TLC mainstream |
| P/E cycles | Program/erase cycles a block survives | vs. TBW: per-block vs. per-drive | TLC ~1-3k |
| Out-of-place update | A write goes to a fresh page; the old one is invalidated | vs. in-place: impossible before erase | Every flash write |
| FTL | Controller firmware mapping logical blocks to physical pages | vs. the OS: hides flash behaviour | SSD controller |
| Garbage collection | Copy valid pages out of a victim block, erase it, return it | vs. TRIM: GC is device-side, TRIM is host-side | Background GC |
| Write amplification | Physical bytes written / logical bytes written | vs. over-provisioning: the symptom vs. the mitigation | WA 2.0 |
| Wear levelling | Spreading erases evenly | Dynamic: on demand; static: proactive | Extends drive life |
| Over-provisioning | Spare capacity hidden from the host | vs. capacity: usable vs. reserved | 7-28 % |
| TRIM / discard | The host tells the device which LBAs are free | vs. GC: host hint vs. device action | `fstrim` |
| SLC cache | Part of TLC/QLC used in SLC mode as a write buffer | vs. native TLC: fast until exhausted | Consumer SSDs |
| Endurance (TBW / DWPD) | Terabytes written / drive writes per day | vs. P/E cycles: drive-level vs. block-level | Warranty metric |
| Power-loss protection | Capacitors flushing the controller cache on power loss | vs. no PLP: acknowledged writes may be lost | Enterprise SSDs |
| NVMe | A protocol for SSDs over PCIe with deep parallel queues | vs. AHCI/SATA: designed for flash, not disks | Modern SSDs |

## 11.3 RAID and redundancy

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| RAID | Combining devices for performance, capacity and/or reliability | vs. backup: availability vs. recovery | Any server |
| Striping | Spreading consecutive blocks across devices | vs. mirroring: parallelism vs. redundancy | RAID 0 |
| Mirroring | Writing identical copies to two or more devices | vs. parity: full copy vs. computed redundancy | RAID 1 |
| Parity | XOR of the data blocks in a stripe, allowing one reconstruction | vs. mirroring: cheaper, slower writes | RAID 5 |
| RAID 0 | Striping, no redundancy | Capacity N, survives 0 | Scratch space |
| RAID 1 | Mirroring | Capacity N/2, survives 1 per mirror | Boot volumes |
| RAID 4 | Block striping with a dedicated parity disk | vs. RAID 5: parity disk is a bottleneck | Historical |
| RAID 5 | Block striping with distributed parity | Capacity N-1, survives 1 | General purpose |
| RAID 6 | Two independent parity blocks | Capacity N-2, survives 2 | Large arrays |
| RAID 10 | Mirror then stripe | Capacity N/2, fast rebuild | Databases |
| RAID 50 / 60 | Stripes of RAID 5 / 6 groups | vs. RAID 5/6: better rebuild times | Large arrays |
| Degraded mode | Running with a failed device, reconstructing from parity | vs. normal: reduced performance and redundancy | After a failure |
| Rebuild | Reconstructing a replacement device | vs. scrub: rebuild after failure vs. preventive | Hours to days |
| Write hole | An interrupted partial-stripe update leaves parity inconsistent | vs. torn write: parity vs. data | Fixed by COW or battery cache |
| Scrubbing | Periodically verifying parity and checksums | vs. rebuild: preventive vs. reactive | `zpool scrub` |
| Bit rot | Silent corruption over time | vs. write hole: corruption vs. inconsistency | Detected by checksums |
| Erasure coding | Generalised parity (e.g. 10+4 Reed-Solomon) | vs. mirroring: less overhead, more CPU | Distributed storage |
| Hot spare | An idle device automatically used on failure | vs. cold spare: powered vs. shelf | RAID arrays |
| RAID is not backup | RAID protects against device failure only | vs. backup: not deletion, corruption or site loss | 3-2-1 rule |
| RPO / RTO | How much data you may lose / how fast you must recover | vs. each other: data vs. time | DR planning |
| LVM / device mapper | A block-layer abstraction creating logical volumes with snapshots and thin provisioning | vs. RAID: volume management vs. redundancy | Flexible partitioning |
| Thin provisioning | Presenting more logical than physical capacity | vs. thick: risk of running out | Virtualisation |
| Deduplication | Storing one copy of identical blocks | vs. compression: identical vs. similar | Backup appliances |
| SAN / NAS / DAS | Block over network / file over network / direct attach | vs. each other: access model | iSCSI, NFS, SATA |
| Object storage | Flat namespace of objects with metadata over HTTP | vs. POSIX FS: no random writes | S3 |

---

# Part 12 - Security

## 12.1 Vocabulary

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Security vs. safety vs. reliability | Adversary / accident / random failure | vs. each other: the cause of harm | A reliable but insecure system |
| CIA triad | Confidentiality, integrity, availability | vs. each other: the three goals | The standard model |
| Threat / threat model | A potential cause of harm / the explicit statement of what you defend against | vs. vulnerability: the threat is the actor, the vulnerability the weakness | "Remote unauthenticated attacker" |
| Adversary | The entity the threat model assumes | vs. user: trusted vs. not | A network attacker |
| Attack surface | The interfaces an attacker can reach | vs. TCB: what must be correct | Syscalls, ports, parsers |
| Vulnerability | A weakness that can be exploited | vs. exploit: the weakness vs. the technique | CVE-2021-4034 |
| Exploit | Code or technique turning a vulnerability into an effect | vs. payload: the mechanism vs. what it does | A ROP chain |
| Payload | What the exploit does once in control | vs. exploit: effect vs. mechanism | Reverse shell |
| CVE / CVSS | A public vulnerability identifier / a severity score | vs. each other: identity vs. severity | CVSS 9.8 |
| Zero-day | No patch and no public disclosure | vs. N-day: known and patched | Targeted attack |
| Privilege escalation | Gaining higher privileges than granted | Vertical: user→root; horizontal: user A→B | setuid bug |
| Persistence | Mechanisms surviving reboot | vs. lateral movement: staying vs. spreading | Cron job, systemd unit |
| Lateral movement | Moving from one compromised host to others | vs. escalation: hosts vs. privilege | Pass-the-hash |
| C2 | The channel controlling compromised hosts | vs. payload: control vs. action | Beaconing |
| Virus | Attaches to a host file, needs execution | vs. worm: needs a host vs. self-propagating | Macro virus |
| Worm | Self-propagating over the network | vs. virus: no host file | WannaCry |
| Trojan | Disguised as legitimate software | vs. virus: deception vs. infection | Fake installer |
| Rootkit | Hides its presence, often in the kernel | vs. backdoor: concealment vs. access | Kernel module rootkit |
| Ransomware | Encrypts data and demands payment | vs. wiper: reversible vs. destructive | CryptoLocker |
| Logic bomb | Triggers on a condition | vs. backdoor: timed vs. persistent access | Deleted-employee code |
| DoS / DDoS | Exhausting a resource | vs. intrusion: availability vs. confidentiality | SYN flood |
| Phishing | Attacking the human | vs. technical exploit: social vs. code | Credential theft |
| Supply chain attack | Compromising a dependency or update channel | vs. direct attack: indirect | SolarWinds |

## 12.2 Authentication

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Identification | Claiming an identity | vs. authentication: claim vs. proof | Username |
| Authentication | Proving an identity | vs. authorisation: who vs. what | Password, key |
| Authorisation | Deciding what an identity may do | vs. authentication: after identity | ACL check |
| Accounting | Recording what was done | vs. auditing: logging vs. reviewing | `last`, journal |
| Factor | Something you know / have / are / where you are | vs. mechanism: the category vs. the implementation | Password, token, fingerprint |
| MFA | Two or more *different* factors | vs. 2FA with two passwords: not different factors | Password + TOTP |
| Password hashing | Storing $H(\text{salt} \| \text{password})$ | vs. encryption: one-way vs. reversible | `/etc/shadow` |
| Salt | A unique random per-password value stored with the hash | vs. pepper: public unique vs. secret global | 16 bytes |
| Pepper | A secret key stored outside the database | vs. salt: secret vs. public | HSM-held key |
| KDF | A deliberately slow, memory-hard hash | vs. a fast hash: cost by design | Argon2, bcrypt, scrypt, PBKDF2 |
| Rainbow table | A precomputed hash chain table | vs. brute force: precomputed vs. on-the-fly | Defeated by salting |
| Dictionary / brute force | Guessing from a wordlist / exhaustive search | vs. each other: smart vs. complete | Hashcat |
| Credential stuffing | Replaying leaked username/password pairs | vs. spraying: many users vs. many passwords | Breach lists |
| Online vs. offline attack | Against a live service vs. a stolen database | vs. each other: rate-limited vs. not | Offline is far faster |
| Timing attack | Inferring secrets from response times | vs. side channel: a specific side channel | Constant-time compare |
| TOTP / HOTP | Time-based / counter-based one-time passwords | vs. each other: clock vs. counter | Authenticator apps |
| FIDO2 / WebAuthn | Public-key authentication bound to an origin | vs. TOTP: phishing-resistant | Hardware security keys |
| Session / cookie / token | Server state identified by a client-held value | vs. password: per-session vs. per-user | Session ID |
| PAM | Linux's modular authentication stack | vs. `/etc/passwd`: policy vs. data | `/etc/pam.d/sshd` |
| /etc/passwd, /etc/shadow | The user database / the root-only hash file | vs. each other: public vs. secret | `passwd` |
| UID / GID / EUID / EGID | Real, effective and saved user/group IDs | Effective determines permission checks | `setuid` |
| setuid / setgid | Run with the file owner's / group's effective ID | vs. capabilities: all-or-nothing vs. fine-grained | `passwd` |

## 12.3 Authorisation

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Access control matrix | Subjects × objects × rights | vs. ACL/capability: the concept vs. the implementation | The model |
| ACL | Per-object list of who may do what | vs. capability: object-side vs. subject-side | `setfacl` |
| Capability (security) | An unforgeable token granting rights to an object | vs. ACL: easy delegation, hard enumeration | File descriptors, seL4 |
| DAC | The owner decides access | vs. MAC: owner vs. policy | Unix permissions |
| MAC | A system-wide policy the owner cannot override | vs. DAC: enforced vs. discretionary | SELinux, AppArmor |
| RBAC | Permissions assigned to roles, users to roles | vs. ABAC: roles vs. attributes | `admin`, `auditor` |
| ABAC | Decisions from attributes | vs. RBAC: dynamic vs. static | Department + clearance |
| Bell-LaPadula | No read up, no write down | vs. Biba: confidentiality vs. integrity | MLS systems |
| Biba | No read down, no write up | vs. Bell-LaPadula: the mirror image | Integrity-critical systems |
| Clark-Wilson | Integrity via well-formed transactions and separation of duty | vs. Biba: commercial vs. lattice | Banking |
| MLS | Classification labels and clearances enforced by MAC | vs. DAC: labels vs. ownership | Government systems |
| Least privilege | Only the rights needed, only as long as needed | vs. separation of duties: scope vs. split | Dropping capabilities |
| Separation of duties | No single entity can complete a sensitive operation | vs. least privilege: split vs. minimise | Two-person rule |
| Defence in depth | Multiple independent layers | vs. single control: redundancy | Firewall + SELinux + seccomp |
| Fail-safe defaults | Deny by default | vs. allow by default: secure vs. convenient | Default-deny firewall |
| Complete mediation | Every access checked every time | vs. caching decisions: no stale grants | Reference monitor |
| Open design | Security depends on keys, not on secrecy of design | vs. security by obscurity | Kerckhoffs's principle |
| Economy of mechanism | Keep security code small and simple | vs. feature-rich: fewer bugs | seL4 |
| Least common mechanism | Minimise shared state between users | vs. sharing for efficiency: shared attack surface | Per-user tmp |
| Psychological acceptability | Usable security is used security | vs. unusable: bypassed | Password managers |
| Reference monitor | Mediates every access, tamper-proof, verifiable | vs. security kernel: the concept vs. the implementation | Kernel checks |
| Trusted path | A channel the user can trust is not spoofed | vs. normal path: guaranteed vs. assumed | Secure attention key |
| Covert channel | An unintended communication path | vs. side channel: communication vs. leakage | Timing, disk usage |
| Side channel | Leakage of secrets through observable behaviour | vs. covert channel: leak vs. channel | Cache timing, power |

## 12.4 Software vulnerabilities

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Buffer overflow | Writing past the end of a buffer | vs. stack overflow: past a buffer vs. exhausting the stack | `strcpy` into a small buffer |
| Stack smashing | Overwriting the saved frame pointer and return address | vs. heap overflow: stack vs. heap | Classic exploit |
| gets() | Reads a line with no bound | vs. `fgets`: unfixable vs. safe | Removed in C11 |
| Off-by-one | Writing one element past the end | vs. overflow: a specific off-by-one error | `<=` instead of `<` |
| Integer overflow | Arithmetic wraps, producing a small value that passes a check | vs. truncation: wrap vs. narrowing | Huge `malloc` |
| Format string | Passing user input as the format string | vs. injection: memory read/write vs. command execution | `printf(user)` |
| Use-after-free | Using memory after it is freed | vs. double free: use vs. free twice | Reallocated object |
| Double free | Freeing the same pointer twice | vs. UAF: corrupts the free list | Allocator corruption |
| Uninitialised memory | Reading memory never written | vs. UAF: never valid vs. no longer valid | Kernel info leak |
| NULL dereference | Dereferencing a null pointer | vs. wild pointer: null vs. arbitrary | Usually DoS |
| Path traversal | `../` escaping an intended directory | vs. symlink attack: path vs. link | `../../etc/shadow` |
| Command injection | Passing untrusted data to a shell | vs. path traversal: execution vs. access | `system(user_input)` |
| TOCTOU | State checked, then used later, changed in between | vs. race condition: a specific security race | Symlink swap |
| Symlink attack | A privileged program follows an attacker-planted symlink | vs. path traversal: link vs. path | `/tmp` attacks |
| Confused deputy | A privileged program tricked into using its authority | vs. privilege escalation: indirect vs. direct | setuid program writing a user path |
| Stack canary | A random value checked before returning | vs. NX: detect vs. prevent | `-fstack-protector` |
| NX / DEP / W^X | Pages cannot be writable and executable at once | vs. canary: prevent execution vs. detect overwrite | `-z noexecstack` |
| ASLR / PIE / KASLR | Randomised layout / relocatable binary / kernel ASLR | vs. each other: layout vs. relocatability vs. kernel | `-fPIE -pie` |
| RELRO | Makes the GOT read-only after relocation | vs. canary: GOT vs. stack | `-z relro` |
| CFI | Validates indirect call and jump targets | vs. canary: control flow vs. return address | `-fsanitize=cfi` |
| Shadow stack | A protected second copy of return addresses | vs. canary: full protection vs. detection | Intel CET |
| ROP | Chaining existing code fragments ending in `ret` | vs. shellcode: reuse vs. injection | Defeats NX |
| ret2libc | Returning into an existing library function | vs. ROP: one call vs. a chain | `system("/bin/sh")` |
| NOP sled | A run of no-ops before the payload | vs. precise jump: tolerance for imprecision | Classic exploits |
| Shellcode | Position-independent code performing an action | vs. ROP: injected vs. reused | Spawn a shell |
| Spectre / Meltdown | Microarchitectural side channels via speculative execution | vs. software bugs: hardware vs. software | KPTI, retpoline |
| Rowhammer | Repeated DRAM row access flipping adjacent bits | vs. software bug: hardware fault injection | DDR3 attacks |
| DMA attack | A malicious device DMAs over kernel memory | vs. software exploit: hardware vs. software | Thunderspy |
| Cold boot attack | Reading DRAM after reset because it persists | vs. DMA: memory remanence vs. bus access | Full-disk encryption bypass |

## 12.5 Cryptography

| Term | Definition | Distinction | Example / use case |
|---|---|---|---|
| Symmetric encryption | One shared key for encrypt and decrypt | vs. asymmetric: fast vs. key distribution | AES, ChaCha20 |
| Asymmetric encryption | Public key encrypts, private key decrypts | vs. symmetric: slow, solves distribution | RSA, ECC |
| Block cipher | A fixed-block permutation | vs. stream cipher: blocks vs. keystream | AES-128 |
| Stream cipher | A keystream XORed with the data | vs. block: no padding, stateful | ChaCha20 |
| Mode of operation | How to encrypt more than one block | vs. the cipher: usage vs. primitive | CBC, CTR, GCM |
| ECB | Each block encrypted independently | vs. CBC: insecure, identical blocks match | Never use |
| CBC | Chained with a random IV | vs. CTR: sequential, needs padding | Legacy TLS |
| CTR | Counter mode, parallelisable | vs. CBC: random access, no padding | Disk encryption |
| GCM | CTR plus authentication (AEAD) | vs. CTR: adds integrity | TLS 1.3 |
| IV / nonce | A value that must never repeat for a key | vs. salt: uniqueness vs. randomness | GCM nonce reuse is fatal |
| Hash function | A one-way fixed-size digest | vs. MAC: no key | SHA-256, BLAKE3 |
| MAC / HMAC | A keyed hash proving integrity and authenticity | vs. signature: shared key vs. public key | TLS record MAC |
| Digital signature | A hash signed with a private key | vs. MAC: adds non-repudiation | Code signing |
| AEAD | Authenticated encryption with associated data | vs. encrypt-then-MAC: one primitive | AES-GCM |
| Key exchange (DH/ECDH) | Deriving a shared secret over a public channel | vs. key transport: derived vs. sent | TLS handshake |
| Forward secrecy | Ephemeral keys per session | vs. long-term keys: past sessions stay safe | ECDHE |
| MITM | An attacker between two parties | vs. eavesdropping: active vs. passive | Defeated by authentication |
| PKI / CA / X.509 | A hierarchy of certificates rooted in a trust store | vs. pinning: general vs. specific trust | HTTPS |
| Revocation (CRL/OCSP) | Withdrawing a certificate before expiry | vs. expiry: early vs. scheduled | Compromised key |
| TLS handshake | Negotiate, exchange keys, authenticate, switch to AEAD | vs. the record layer: setup vs. data | HTTPS |
| Encryption at rest | Full-disk or per-file encryption | vs. in transit: stored vs. moving | LUKS, BitLocker |
| Secure Boot / TPM | Firmware verifies boot stages / records hashes and seals secrets | vs. each other: verification vs. measurement | Measured boot |
| Sandboxing | Confining a process | vs. a VM: shared kernel vs. separate | seccomp, namespaces |
| seccomp | A per-process BPF syscall filter | vs. SELinux: syscalls vs. objects | Chrome renderer |
| chroot / jail | Changing the process's root directory | vs. namespace: path vs. view | Not a security boundary alone |
| Container escape | Breaking out of a container to the host | vs. sandbox escape: container vs. sandbox | Kernel exploit |

---

# Part 13 - Confusable pairs (quick reference)

| Pair | The distinction in one line |
|---|---|
| Process vs. thread | Address space + resources vs. execution context inside it |
| Program vs. process | File on disk vs. that program executing with state |
| Kernel vs. OS vs. shell | Privileged core vs. kernel + system software vs. a user program |
| Trap vs. interrupt vs. exception | Deliberate sync vs. async hardware vs. sync fault |
| Fault vs. trap (CPU) | Restarts the instruction vs. reports after it |
| Mode switch vs. context switch | Changes privilege vs. changes thread |
| fork vs. exec vs. clone | Copies vs. replaces vs. parameterises what is shared |
| Zombie vs. orphan | Dead, unreaped vs. alive, parent dead |
| fd vs. OFD vs. inode | Index vs. offset + flags vs. file metadata |
| Pipe vs. FIFO vs. socket | Related, one-way vs. named vs. bidirectional |
| Shared memory vs. message passing | Zero copy, no sync vs. copy, sync built in |
| Mutex vs. binary semaphore | Ownership vs. none |
| Semaphore vs. condition variable | Counts resources vs. waits for a predicate |
| Spinlock vs. blocking lock | Burns CPU, low latency vs. sleeps, no waste |
| Mesa vs. Hoare | Signal is a hint, re-check vs. signalled thread runs now |
| Deadlock vs. starvation vs. livelock | Cycle, no progress vs. no cycle, some progress vs. running, no progress |
| Prevention vs. avoidance vs. detection | Remove a condition vs. refuse unsafe requests vs. find it afterwards |
| Safe vs. unsafe state | Some completion order exists vs. may deadlock |
| Response vs. turnaround | First CPU vs. completion |
| SJF vs. STCF | Non-preemptive shortest total vs. preemptive shortest remaining |
| MLFQ vs. RR | Adapts priority by behaviour vs. fixed-quantum fair |
| Paging vs. segmentation | Fixed pages, internal frag vs. variable segments, external frag |
| Page vs. frame vs. block vs. sector | Virtual unit vs. physical unit vs. FS unit vs. device unit |
| Internal vs. external fragmentation | Waste inside an allocation vs. free space between allocations |
| TLB vs. page cache | Translation cache vs. file-content cache |
| Page cache vs. buffer cache | File pages vs. raw blocks (unified in modern Linux) |
| Demand paging vs. prepaging | Load on fault vs. load ahead |
| Minor vs. major page fault | In memory, unmapped vs. must read from disk |
| COW vs. shadow paging | Share until write vs. keep two full copies |
| Write-through vs. write-back | Write both levels vs. write cache, mark dirty |
| Belady's anomaly vs. stack algorithm | FIFO can worsen with more frames vs. cannot |
| Working set vs. resident set | Pages needed vs. pages present |
| Thrashing vs. swapping | Pathological faulting vs. the mechanism |
| Hard link vs. symlink | Points to an inode vs. points to a path |
| Inode vs. dentry | Metadata record vs. name→inode mapping |
| Journaling vs. COW | Log then apply in place vs. never overwrite, switch the root |
| FAT vs. FFS vs. extents | Chain of clusters vs. block pointers vs. contiguous runs |
| Resident vs. non-resident attribute | Inline in the MFT record vs. runlist pointing elsewhere |
| Seek vs. rotational latency | Move the head vs. wait for the sector |
| RAID 5 vs. RAID 6 | One parity block vs. two |
| RAID vs. backup | Availability vs. recovery |
| Write amplification vs. over-provisioning | Extra physical writes vs. spare capacity reducing them |
| Authentication vs. authorisation | Who you are vs. what you may do |
| DAC vs. MAC | Owner decides vs. policy decides |
| ACL vs. capability | Object lists subjects vs. subject holds tokens |
| Salt vs. pepper | Public unique per-hash vs. secret global |
| Hash vs. MAC vs. signature | Integrity vs. + shared-key authenticity vs. + non-repudiation |
| Symmetric vs. asymmetric | One key, fast vs. key pair, slow, solves distribution |
| Vulnerability vs. exploit vs. payload | Weakness vs. technique vs. effect |
| Buffer overflow vs. stack overflow | Past a buffer vs. exhausting the stack |
| TOCTOU vs. race condition | A specific security-relevant check-then-use race |
| ASLR vs. PIE | Randomising layout vs. making the binary relocatable |
| NX vs. canary vs. CFI | No executable data vs. detect overwrite vs. validate targets |
| Concurrency vs. parallelism | Logically simultaneous vs. physically simultaneous |
| Amdahl vs. Gustafson | Fixed problem size vs. fixed time, growing problem |
| Strong vs. weak scaling | Fixed problem, more CPUs vs. growing problem, more CPUs |
| Latency vs. throughput vs. bandwidth | Time per operation vs. operations per time vs. bytes per time |
| Cache hit vs. TLB hit | Data found vs. translation found |

---

# Part 14 - Formulas

| Quantity | Formula | Note |
|---|---|---|
| Offset bits | $\log_2(\text{page size})$ | 12 for 4 KiB |
| Virtual pages | $2^{\text{VA bits} - \text{offset bits}}$ | $2^{20}$ for 32-bit, 4 KiB |
| Frames | $2^{\text{PA bits} - \text{offset bits}}$ | Physical capacity |
| Single-level PT size | pages × PTE size | 4 MiB for 32-bit, 4 B PTEs |
| Multi-level PT size | $\sum$ allocated tables × entries × PTE size | Only used tables |
| TLB reach | entries × page size | 2048 × 4 KiB = 8 MiB |
| AMAT | $t_{\text{hit}} + \text{miss rate} \times t_{\text{miss}}$ | Average memory access time |
| Cache sets | $\dfrac{\text{size}}{\text{line size} \times \text{assoc}}$ | Index bits = $\log_2$ of this |
| Avg rotational latency | $\dfrac{60}{2 \cdot \text{RPM}}$ s $= \dfrac{30000}{\text{RPM}}$ ms | 4.17 ms at 7200 RPM |
| Access time | seek + rotational + transfer | ~10 ms random 4 KiB |
| Transfer time | bytes / transfer rate | Sequential |
| Turnaround | completion - arrival | Per job |
| Waiting | turnaround - burst | Per job |
| Response | first run - arrival | Per job |
| RR switches | $\lceil \text{burst}/q \rceil$ | Per job |
| Amdahl | $S = \dfrac{1}{(1-p) + p/N}$ | Fixed problem |
| Gustafson | $S = (1-p) + pN$ | Fixed time |
| Efficiency | $E = S/N$ | 0-1 |
| Utilisation | $U = \sum C_i/T_i$ | Real-time |
| RM bound | $U \le n(2^{1/n}-1) \to \ln 2 \approx 0.693$ | Sufficient, not necessary |
| EDF bound | $U \le 1$ | Necessary and sufficient |
| Directory links | $2 + \text{subdirectories}$ | Root is special |
| FAT metadata | clusters × FAT entry size | Grows with file size |
| FFS metadata | blocks × pointer size + indirect blocks | Grows with file size |
| Extent metadata | extents × descriptor size | Grows with fragmentation |
| Internal frag | ~half a block per file | Average |
| RAID 0 capacity | $N$ | Survives 0 |
| RAID 1 capacity | $N/2$ | Survives 1 per mirror |
| RAID 5 capacity | $N-1$ | Survives 1 |
| RAID 6 capacity | $N-2$ | Survives 2 |
| Write amplification | physical bytes / logical bytes | ≥ 1 |

---

# Part 15 - Numbers worth memorising

| Quantity | Typical value |
|---|---|
| Page size | 4 KiB (2 MiB / 1 GiB huge) |
| Cache line | 64 B |
| PTE size | 4 B (32-bit) / 8 B (x86-64) |
| x86-64 paging levels | 4 (48-bit VA) / 5 (57-bit) |
| TLB entries | 32-2048 |
| L1 / L2 / L3 latency | ~4 / ~12 / ~40 cycles |
| DRAM latency | ~200-300 cycles (~80-100 ns) |
| Syscall cost | ~0.5-2 µs |
| Context switch | ~1-5 µs direct, far more with cold caches |
| Pipe buffer | 64 KiB (Linux default) |
| ext4 inode size | 256 B |
| ext4 fast symlink limit | 60 B |
| NTFS MFT record | 1 KiB |
| HDD seek | 3-10 ms |
| 7200 RPM rotational latency | 4.17 ms average |
| HDD random IOPS | ~100-200 |
| SSD random IOPS | 10k-1M |
| Flash page / erase block | 4-16 KiB / 1-8 MiB |
| TLC P/E cycles | ~1000-3000 |
| Salt length | 16 B |
| seL4 kernel size | ~10 kLOC |
| Linux kernel size | ~30 M LOC |
| Timer frequency (HZ) | 100 / 250 / 1000 |
| Default stack limit | 8 MiB (`ulimit -s` 8192 KiB) |
