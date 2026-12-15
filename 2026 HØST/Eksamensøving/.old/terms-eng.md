# IDATT2202 - Complete Term & Concept Reference

**Scope.** Every term that appears in the curriculum (Anderson & Dahlin Ch. 1-11 + Hailperin Ch. 11), in the four obligs, and in the exercise sets. Each entry gives a **definition**, the **distinction** from the term it is most often confused with, and an **example or use case**.

**How to read an entry.**

> **Term.** Definition. - *vs.* the nearest confusable term: the difference. - *E.g.* a concrete example.

**Warning on the word "block".** It means four different things in this course: a **disk sector** (512 B / 4 KiB physical), a **file-system block** (typically 4 KiB allocation unit), a **cache line** (64 B), and a **basic block** of code. Always say which one you mean.

---

# Part 0 - Foundations

## 0.1 Hardware vocabulary

**Computer system.** The combination of processor(s), memory, I/O devices and the buses connecting them, plus the software that runs on it. - *vs.* **CPU**: the CPU is one component; the system is the whole.

**ISA (Instruction Set Architecture).** The contract between hardware and software: the instruction set, registers, addressing modes, privilege levels and memory model that a compiler may rely on. - *vs.* **microarchitecture**: the ISA is *what* the programmer sees (x86-64, ARMv8, RISC-V); the microarchitecture is *how* it is implemented (pipeline depth, cache sizes, out-of-order width). Two CPUs with the same ISA can have completely different microarchitectures. - *E.g.* x86-64 is an ISA; Zen 4 and Golden Cove are microarchitectures implementing it.

**CPU / processor.** The unit that fetches, decodes and executes instructions. - *vs.* **core**: a modern CPU package contains several cores, each an independent execution engine with its own registers and L1 cache.

**Core.** One independent instruction-execution pipeline with its own architectural register file. - *vs.* **hardware thread (SMT)**: one core can present two or more logical CPUs to the OS by interleaving two register sets on one pipeline (Intel Hyper-Threading, AMD SMT). Two SMT threads share the L1/L2 cache and execution units, so they give maybe 20-30 % extra throughput, not 100 %.

**Socket.** The physical CPU package and its connector on the motherboard. - *vs.* **core**: one socket holds many cores. - *E.g.* a 2-socket server with 32 cores per socket has 64 physical cores, or 128 logical CPUs with SMT.

**NUMA (Non-Uniform Memory Access).** A multiprocessor where each socket has local DRAM and can access remote DRAM over an interconnect at higher latency and lower bandwidth. - *vs.* **UMA**: uniform access, all memory equidistant (typical single-socket). - *E.g.* a thread that migrates to another socket loses locality; the scheduler and allocator must be NUMA-aware.

**SMP (Symmetric Multiprocessing).** All CPUs are identical and share one physical address space and one OS image. - *vs.* **AMP** (asymmetric: one master CPU runs the OS, others run bare-metal tasks) and **BMP** (bound: each CPU pinned to a task).

**Cache hierarchy.** The levels L1 (per core, ~32 KiB, 4 cycles), L2 (per core, ~256 KiB-2 MiB, ~12 cycles), L3 (shared per socket, tens of MiB, ~40 cycles), then DRAM (~200-300 cycles). - *vs.* **TLB**: the TLB caches *address translations*, not data.

**RAM / DRAM.** Volatile main memory holding code and data of running processes. - *vs.* **storage**: RAM is byte-addressable and volatile; storage is block-addressable and persistent.

**Volatile / non-volatile.** Volatile loses contents without power (DRAM, SRAM); non-volatile retains them (flash, HDD, NVRAM, battery-backed DRAM).

**Peripheral / I/O device.** Anything outside CPU and RAM: disk, NIC, GPU, keyboard, timer. - *vs.* **controller**: the device's own embedded processor that speaks the bus protocol (e.g. an NVMe controller, an xHCI USB controller).

**Bus.** The shared interconnect carrying addresses, data and control (PCIe, memory bus, DMI). - *vs.* **interconnect/fabric**: a switched network of links (PCIe is point-to-point switched, not a shared bus, despite the name).

**DMA (Direct Memory Access).** A device controller transfers data directly to/from RAM without CPU involvement, then raises an interrupt. - *vs.* **PIO (Programmed I/O)**: the CPU copies each word itself, which is far slower. - *E.g.* a NIC receiving a packet DMAs it into a ring buffer and interrupts the CPU once per batch.

**MMIO (Memory-Mapped I/O).** Device registers appear at physical addresses; the CPU reads/writes them with ordinary load/store instructions. - *vs.* **port I/O** (x86 `in`/`out` instructions, a separate 64 KiB address space).

**Interrupt controller.** Hardware that collects device interrupt lines and delivers them to a CPU (8259 PIC historically, now APIC / GIC). - *vs.* **interrupt vector**: the number identifying which handler to run.

**Timer / programmable interval timer.** Hardware that raises a periodic interrupt, giving the kernel its preemption tick. - *vs.* **TSC (Time Stamp Counter)**: a free-running cycle counter read with `rdtsc`, used for fine timing.

**MMU (Memory Management Unit).** Hardware that translates every virtual address to a physical address using page tables, and enforces protection. - *vs.* **TLB**: the MMU's translation cache.

**IOMMU.** An MMU for *devices*: it translates the addresses a device DMAs to, so a device can be confined to its own address space. - *E.g.* Intel VT-d, AMD-Vi; the basis of safe device passthrough to VMs.

**Sector.** The smallest unit a disk can physically read or write (512 B or 4 KiB "4Kn"). - *vs.* **block**: the file system's allocation unit, a multiple of the sector.

**Page / frame.** A page is a fixed-size virtual unit (typically 4 KiB); a frame is a physical unit of the same size. - *vs.* **segment**: variable-size.

## 0.2 Software vocabulary

**Program.** A passive file on disk containing instructions and initial data. - *vs.* **process**: a program *in execution*, with an address space, registers and kernel state. One program can back many processes (`/bin/bash` run five times).

**Process.** See Part 3.

**Kernel.** The privileged core of the OS that runs in kernel mode and owns the hardware.

**Operating system.** The kernel plus the system libraries, daemons and utilities that together provide the platform. - *vs.* **kernel**: strictly the privileged part. - *vs.* **shell**: a user-space program (`bash`, `zsh`) that reads commands and starts processes; the shell is *not* part of the OS in the strict sense.

**Firmware.** Software stored in non-volatile memory on the motherboard or device that runs before/independently of the OS (BIOS, UEFI, SSD controller firmware, NIC firmware).

**Bootloader.** The program that loads the kernel into memory and jumps to it (GRUB, systemd-boot, U-Boot, Windows Boot Manager).

**Hypervisor / VMM.** Software that creates and runs virtual machines.

**Userland / user space.** Everything running outside kernel mode: init, daemons, shells, applications, libraries.

**System program / utility.** A user-space program that administers the system (`ls`, `ps`, `mount`, `systemctl`).

**Library.** Reusable code linked into programs. - *vs.* **system call**: a library call may or may not enter the kernel (`strlen` does not; `fopen` eventually calls `open`).

**libc.** The C standard library implementation (glibc, musl, bionic). It is the layer that turns `printf` into `write` and `malloc` into `brk`/`mmap`.

**API (Application Programming Interface).** The source-level contract: function names, types, semantics. - *vs.* **ABI (Application Binary Interface)**: the binary-level contract - calling convention, register usage, struct layout, syscall numbers. Two systems can share an API but not an ABI (same source, different binary).

**POSIX.** The IEEE 1003 family of standards defining the Unix API/ABI surface (`fork`, `open`, `pthread_*`, `signal`). - *E.g.* Linux is "mostly POSIX-compliant"; macOS is certified.

**Syscall interface.** The kernel's ABI: a table of numbered entry points invoked by a specific instruction (`syscall` on x86-64, `svc` on ARM64).

**Policy vs. mechanism.** *Mechanism* is the primitive capability ("switch to this thread", "map this page"); *policy* is the decision of when and for whom ("run the highest-priority ready thread", "give this process 4 frames"). - *Why it matters:* separating them lets one kernel serve many policies (a server, a phone, a real-time box) without rewriting the mechanism. - *E.g.* the scheduler mechanism is a run queue and a context switch; the policy is CFS vs. EDF.

**Orthogonality.** A design property where features do not interfere: changing one does not force changes in another. - *E.g.* `fork` and `exec` are orthogonal: `fork` alone duplicates, `exec` alone replaces, together they spawn.

**TCB (Trusted Computing Base).** The complete set of hardware and software that must be correct for the security policy to hold. - *vs.* **TCB (Thread Control Block)**: same acronym, unrelated meaning. In security contexts it is always Trusted Computing Base. - *E.g.* in a microkernel the TCB is the kernel plus the MMU; in Linux it is the whole kernel including every driver.

**Reference monitor.** The abstract component that mediates every access to every object, is tamper-proof, and is small enough to be verified. - *E.g.* the kernel's permission checks on `open`; seL4's capability system.

---

# Part 1 - OS structure

**Monolithic kernel.** All OS services - scheduler, VM, file systems, network stack, drivers - compiled into one binary running in one kernel address space. - *Pro:* fastest possible (direct function calls, shared data structures). - *Con:* huge TCB, no fault isolation (a driver bug panics the machine), hard to maintain. - *E.g.* Linux, the BSDs, MS-DOS.

**Microkernel.** Only the minimum stays in kernel mode: address-space management, thread/IPC primitives, and scheduling. Everything else - drivers, file systems, network stacks - runs as user-space servers communicating by IPC. - *Pro:* tiny TCB (seL4 ≈ 10 kLOC), fault isolation, restartable drivers, formally verifiable. - *Con:* IPC overhead on every operation; historically slow (Mach, L4). - *E.g.* seL4, QNX, MINIX 3, L4/Fiasco.

**Hybrid kernel.** A monolithic kernel with some subsystems structured as separate servers or with message-passing internal interfaces. - *E.g.* Windows NT (kernel + executive + user-mode subsystems), macOS XNU (Mach + BSD), DragonFly BSD.

**Layered OS.** Strict hierarchy where layer *n* may call only layer *n−1* (THE system, Dijkstra). - *Pro:* clean reasoning, easy to debug. - *Con:* every operation pays the cost of crossing every layer; hard to fit real dependencies.

**Modular kernel / LKM (Loadable Kernel Module).** A monolithic kernel whose components can be loaded and unloaded at runtime, still running in kernel mode. - *Pro:* extensibility without recompiling; *Con:* a module bug is still a kernel bug. - *E.g.* Linux `.ko` files, `insmod`/`modprobe`.

**Exokernel.** The kernel only multiplexes raw hardware securely; libraries in user space implement all abstractions. - *Pro:* applications can pick the abstraction that fits. - *Con:* enormous complexity pushed to applications. - *E.g.* MIT Exokernel, Nemesis.

**Unikernel.** A single-address-space image containing the application plus only the OS code it needs, running directly on a hypervisor. - *Pro:* tiny attack surface, fast boot. - *Con:* no isolation inside, no general-purpose tooling. - *E.g.* MirageOS, IncludeOS.

**Virtual machine.** A complete emulated computer (CPU, memory, devices) on which an unmodified OS runs. - *vs.* **container**: containers share the host kernel and isolate only namespaces/cgroups, so they are not VMs and give weaker isolation but far lower overhead.

**Type-1 hypervisor (bare-metal).** Runs directly on hardware; the guest OS runs in a less-privileged CPU mode. - *E.g.* Xen, VMware ESXi, Microsoft Hyper-V, KVM (as a Linux kernel module acting as type-1).

**Type-2 hypervisor (hosted).** Runs as an application on a host OS. - *E.g.* VirtualBox, VMware Workstation, QEMU without KVM.

**Trap-and-emulate.** The classic virtualisation technique: run guest privileged instructions unprivileged so they trap, then emulate the intended effect in the hypervisor. - *Requires* that all **sensitive instructions** be privileged. - *vs.* **binary translation**: rewrite guest code on the fly to replace sensitive instructions (VMware's early approach for x86, where `popf` was sensitive but not privileged).

**Paravirtualisation.** The guest OS is modified to make hypercalls instead of executing sensitive instructions. - *Pro:* much faster I/O and no trap overhead. - *Con:* needs a modified guest. - *E.g.* Xen PV guests, virtio drivers.

**Hardware-assisted virtualisation.** CPU support for running guests natively: Intel VT-x / AMD-V add a "guest mode" and a VMCS; **EPT/NPT** add a second level of page tables so the hypervisor need not shadow guest page tables. - *E.g.* `VMXON`, `VMLAUNCH`, VM exits on privileged operations.

**Shadow page table.** A hypervisor-maintained copy of the guest's page table that maps guest-virtual directly to machine-physical, kept in sync by write-protecting guest tables. - *Superseded by* EPT/NPT.

**VM exit / VM entry.** The transition from guest to hypervisor and back. - *Cost:* ~1-2 µs; the reason I/O-heavy guests use paravirtual drivers.

**Container.** An isolated group of processes sharing the host kernel, confined by **namespaces** (what they can see: PID, mount, network, UTS, IPC, user, cgroup) and **cgroups** (what they can use: CPU, memory, I/O, pids). - *vs.* VM: no hypervisor, no separate kernel, so a kernel exploit escapes the container.

**Namespace.** A kernel object that gives a process its own view of a global resource. - *E.g.* `CLONE_NEWPID` makes the process PID 1 in its own PID namespace.

**Cgroup (control group).** A kernel mechanism that accounts for and limits resource usage of a group of processes. - *E.g.* `memory.max`, `cpu.weight`; the basis of Docker/Kubernetes limits.

---

# Part 2 - The kernel abstraction

## 2.1 Modes and transitions

**Mode / privilege level.** The CPU's current authority level. x86-64 has four rings; practically ring 0 (kernel) and ring 3 (user). ARM has EL0-EL3. - *vs.* **mode bit**: the single bit some architectures expose to indicate the current mode.

**Kernel mode / supervisor mode.** All instructions permitted, including privileged ones; full access to physical memory and devices.

**User mode.** Privileged instructions fault; memory access is filtered by the MMU; the only way out is a trap.

**Privileged instruction.** An instruction that faults in user mode: `hlt`, `cli`/`sti`, `lgdt`/`lidt`, `mov cr3`, `in`/`out`, `wrmsr`, `iret` to a higher privilege. - *Why:* these are exactly the operations that would let a program seize the machine.

**Sensitive instruction.** An instruction whose behaviour depends on the privilege level or on the configuration registers - the set that must be trapped for virtualisation. - *Note:* sensitive ⊃ privileged, but not all sensitive instructions are privileged on every ISA (the historical x86 problem).

**Trap.** A synchronous transfer to the kernel caused by the executing instruction, deliberately (system call) or as a fault. - *vs.* **interrupt**: asynchronous, caused by a device, unrelated to the current instruction. - *vs.* **exception**: the umbrella term for synchronous CPU-detected conditions.

**Interrupt.** An asynchronous signal from hardware (timer, disk completion, NIC, IPI from another CPU) that causes the CPU to save state and jump to a handler. - *E.g.* the 100-1000 Hz timer interrupt that drives preemption.

**Exception.** A synchronous condition detected while executing an instruction. Sub-classified as:
- **Fault** - the instruction can be restarted after the handler fixes the cause (page fault, alignment fault). The saved PC points at the *faulting* instruction.
- **Trap** - reported after the instruction completes (breakpoint, `int3`, system call). The saved PC points at the *next* instruction.
- **Abort** - unrecoverable (machine check, double fault); the process or system dies.

**Signal.** A software-level asynchronous notification delivered to a process (SIGSEGV, SIGINT, SIGTERM, SIGCHLD, SIGALRM). - *vs.* **interrupt**: a signal is a user-visible abstraction built *on top of* kernel events; it is delivered when the process next returns to user mode, not immediately.

**Upcall.** A call from the kernel into user code. - *E.g.* invoking a signal handler; scheduler activations notifying a user-level thread library that a virtual processor became available.

**System call.** A controlled entry into the kernel to request a service. - *vs.* **function call**: a function call stays in the same privilege level and address space; a system call changes mode, switches stack, validates arguments and costs 100× more.

**Trap table / IDT (Interrupt Descriptor Table).** The kernel-configured array mapping each vector number to a handler address and stack/privilege rules. - *Why it is safe:* the user cannot modify it (it lives in kernel memory and is loaded with a privileged instruction), so the user cannot redirect a trap to arbitrary code.

**Interrupt vector.** The index into the trap table identifying the cause (0 = divide error, 14 = page fault, 128 = `int 0x80` legacy syscall, 0x80 on ARM64 = `svc`).

**ISR (Interrupt Service Routine) / handler.** The kernel function that runs on a trap. - *Constraint:* it runs with interrupts possibly disabled and must not sleep; long work is deferred to a **bottom half** (softirq, tasklet, workqueue in Linux).

**Kernel stack.** A per-thread stack in kernel memory used while executing in kernel mode. - *Why separate:* the user stack is untrusted (the user could point SP anywhere), and the kernel must not be starved of stack by user recursion.

**copy_from_user / copy_to_user.** Kernel helpers that copy data across the user/kernel boundary while validating the user pointer and handling page faults gracefully. - *Why:* the kernel must never dereference a raw user pointer; a malicious pointer could target kernel memory.

**Argument validation.** Every syscall argument is checked: pointer ranges, lengths, flags, file-descriptor validity, permission. - *E.g.* `read(fd, buf, count)` checks that `fd` is open for reading, that `[buf, buf+count)` lies in the user's address space, and that `count` is not absurd.

**Return-value convention.** Linux syscalls return the result in `rax`; negative values in `[-4095, -1]` encode `-errno`. libc translates this into `return -1; errno = E...`.

**errno.** A thread-local integer set by libc on failure. - *E.g.* `EINTR` (interrupted by signal), `EAGAIN` (would block), `ENOENT` (no such file), `EFAULT` (bad user pointer), `ENOMEM`.

**Mode switch.** The CPU changing privilege level (user ↔ kernel). - *vs.* **context switch**: saving one thread's registers and restoring another's. A mode switch does *not* necessarily switch threads (a fast syscall returns to the same thread); a context switch always involves saving/restoring state but may happen entirely in kernel mode.

**Context switch.** Saving the current thread's architectural state (GPRs, PC, SP, flags, FPU/SIMD state, sometimes debug registers) into its TCB and restoring another's. - *Cost:* direct ~hundreds of cycles; indirect = cold caches and TLB. - *vs.* **process switch**: additionally switches the address space (CR3), which invalidates the TLB unless PCID is used.

**Preemption.** Forcibly taking the CPU away from a running thread. - *vs.* **cooperative yield**: the thread gives it up voluntarily.

**Timer tick / jiffy / HZ.** The periodic timer interrupt; `HZ` is its frequency (100, 250 or 1000 on Linux); a *jiffy* is one tick period. - *Modern alternative:* **tickless** (`NO_HZ_IDLE`/`NO_HZ_FULL`), where the timer is programmed only when needed, saving power.

## 2.2 Process abstraction

**Process.** An instance of a program in execution, comprising (1) an address space, (2) one or more threads, (3) kernel state (credentials, file descriptors, signal dispositions, resource limits). It is simultaneously the **unit of protection** (its address space is isolated) and the **unit of resource ownership**. - *vs.* **thread**: the unit of scheduling; threads share the process's address space.

**Address space.** The set of addresses a process may legally reference, plus the mapping to physical memory and the permissions on each region. - *Layout (Linux x86-64, low $\rightarrow$ high):* unmapped page at 0, `.text` (r-x), `.rodata`, `.data`, `.bss`, heap (grows up), mmap region (libraries, shared memory, grows down), stack (grows down), then the kernel's half at the top.

**Text segment.** Executable machine code; read-only and shareable between processes running the same binary. - *Why read-only:* prevents self-modifying code attacks and allows page sharing.

**Data segment.** Initialised global and static variables with non-zero values; sized and filled at load time.

**BSS (Block Started by Symbol).** Zero-initialised or uninitialised globals and statics. - *Why it exists:* it occupies no space in the executable; the kernel just maps zero pages, so `int big[1000000];` costs nothing on disk.

**Heap.** Dynamically allocated memory (`malloc`, `new`), growing upward, managed by the allocator in user space (glibc's `ptmalloc`, jemalloc, tcmalloc) which itself obtains memory from the kernel via `brk`/`sbrk` or `mmap`.

**Stack.** Per-thread LIFO region holding call frames: parameters, return addresses, saved registers, locals. Grows downward on x86. - *vs.* **heap**: stack allocation is automatic and freed on return; heap allocation is manual (or GC'd) and outlives the call.

**Guard page.** An unmapped page placed immediately below the stack so that overflow faults instead of silently corrupting other memory.

**Null page / address 0.** Deliberately left unmapped so that a NULL dereference faults immediately. - *Why:* turns a silent corruption bug into a deterministic crash, and makes 0 usable as the "no object" sentinel.

**PCB (Process Control Block).** The kernel's per-process record. In Linux this is `task_struct`, which contains PID/TGID, state, `mm_struct *mm` (address space), `files_struct *files` (fd table), `fs_struct *fs` (cwd, root), credentials, signal handlers and masks, scheduling entity, timers, and the list of threads.

**TCB (Thread Control Block).** The per-thread record: saved register context, kernel stack pointer, state, priority, CPU affinity, TLS base. In Linux a thread is just a `task_struct` that shares `mm` with its siblings.

**Process states.** The canonical five:
- **New** - being created.
- **Ready** - runnable, waiting for a CPU.
- **Running** - executing on a CPU.
- **Blocked / waiting** - cannot run until an event occurs (I/O, lock, signal, child exit).
- **Terminated / zombie** - finished, awaiting reaping.

Transitions: ready→running (dispatch), running→ready (preemption), running→blocked (the process itself blocks in a syscall), blocked→ready (event), running→terminated (`exit`).

**Zombie.** A terminated process whose exit status has not yet been collected by its parent. It holds a PID and a `task_struct` but no memory. - *Why it exists:* so the parent can retrieve the exit status. - *Problem:* a parent that never calls `wait` leaks PIDs.

**Orphan.** A process whose parent died. It is re-parented to `init`/`systemd` (PID 1) or to the nearest **subreaper**, which reaps it.

**Daemon.** A long-lived background process detached from any terminal (double-fork + `setsid`, or `systemd` service). - *E.g.* `sshd`, `cron`, `systemd-journald`.

**PID / TGID / PPID.** Process ID; thread-group ID (the PID of the thread group leader, i.e. what users call "the process"); parent PID. - *In Linux* every thread has its own PID (TID) but shares the TGID.

**Process group / session.** A process group is a set of processes that receive a signal together (job control); a session is a set of process groups tied to one controlling terminal.

**fork().** Creates a child that is a copy of the parent: same address space (COW), same open file descriptions (shared offsets), same signal dispositions, same credentials. Returns 0 in the child, the child's PID in the parent, −1 on failure. - *Cost:* copies the page tables (not the pages) and duplicates the fd table.

**vfork().** Creates a child that *shares* the parent's address space and suspends the parent until the child calls `exec` or `exit`. - *Why:* avoids copying page tables when the child will immediately `exec`. - *Danger:* the child must not modify memory or return from the function.

**clone().** The Linux primitive underlying both `fork` and `pthread_create`: it takes a set of `CLONE_*` flags saying which resources to share (`CLONE_VM`, `CLONE_FILES`, `CLONE_THREAD`, `CLONE_SIGHAND`, `CLONE_NEWPID`, …). - *Insight:* threads, processes and containers are all the same mechanism with different flags.

**exec family.** `execve(path, argv, envp)` replaces the calling process's program image. Variants: `execl`, `execv`, `execvp` (searches `PATH`), `execle`, `execvpe`. - *Preserved:* PID, PPID, process group, session, credentials, open fds without `FD_CLOEXEC`, `nice`, resource limits, cwd. - *Destroyed:* address space, heap, stack, signal handlers (reset to default), memory mappings, threads other than the caller.

**exit() / _exit().** Terminate the process, flush stdio (`exit`) or not (`_exit`), close fds, release memory, and leave a zombie with the status. - *Note:* `exit` runs `atexit` handlers and is not async-signal-safe; `_exit` is.

**wait() / waitpid().** Block until a child terminates (or changes state), reap it, and return its status. `waitpid(pid, &status, options)` allows waiting for a specific child and non-blocking (`WNOHANG`) or job-control (`WUNTRACED`, `WCONTINUED`) modes. - *Macros:* `WIFEXITED`, `WEXITSTATUS`, `WIFSIGNALED`, `WTERMSIG`.

**Spawn.** The fork+exec idiom. - *Why two calls:* it lets the child modify itself between them (redirect fds, change uid, set rlimits, `chdir`) before the new program starts.

**Process creation cost.** Copying page tables, allocating a `task_struct` and kernel stack, duplicating the fd table, and (with COW) marking all writable pages read-only in both processes.

## 2.3 Boot and virtualisation

**Boot sequence.** Power-on $\rightarrow$ firmware (UEFI/BIOS) POST and hardware init $\rightarrow$ bootloader $\rightarrow$ kernel decompression and entry $\rightarrow$ early arch setup (page tables, GDT/IDT, per-CPU areas) $\rightarrow$ `start_kernel()` $\rightarrow$ subsystem init (scheduler, MM, VFS, drivers) $\rightarrow$ mount root $\rightarrow$ `init` (PID 1) $\rightarrow$ services and login.

**BIOS vs. UEFI.** BIOS is 16-bit real mode with MBR partitioning and 512-byte boot sectors; UEFI is 32/64-bit, uses GPT, loads PE/COFF `.efi` executables from an EFI System Partition, and provides runtime services (variables, Secure Boot).

**initramfs.** A small in-memory root file system loaded with the kernel, containing the drivers needed to mount the real root (e.g. LVM, LUKS, RAID, network boot). It `switch_root`s to the real root.

**Device tree / ACPI.** Two ways to describe hardware to the kernel: device tree (`.dtb`, mostly ARM/embedded) and ACPI tables (x86 servers, with AML bytecode for configuration).

**Kernel module.** Loadable kernel code (driver, file system, network filter). - *vs.* **user-space driver** (microkernel style): a module bug is fatal; a user driver bug is not.

---

# Part 3 - The programming interface

## 3.1 File descriptors and I/O

**File descriptor (fd).** A small non-negative integer indexing the process's fd table. - *Standard fds:* 0 stdin, 1 stdout, 2 stderr.

**fd table.** Per-process array of pointers to open file descriptions. - *Shared* across threads of a process and inherited across `fork`.

**Open file description (OFD).** The kernel object created by `open`: it holds the **file offset**, the **status flags** (`O_APPEND`, `O_NONBLOCK`), the access mode, and a pointer to the inode. - *Key distinction:* `fork` and `dup` share the OFD (so they share the offset); two independent `open` calls create two OFDs with independent offsets.

**Inode.** The on-disk (and in-memory) metadata record for a file: type, permissions, owner, size, timestamps, link count, and block pointers/extents. - *The name is not in the inode*; it lives in the directory entry.

**File offset.** The position of the next read/write within the OFD. Advanced by `read`/`write`, set by `lseek`, and shared by all fds referring to the same OFD.

**dup() / dup2() / dup3().** Create a new fd referring to the same OFD. `dup2(old, new)` atomically closes `new` first - the primitive behind shell redirection.

**fcntl().** Multiplexed fd operation: duplicate, get/set status flags, get/set `FD_CLOEXEC`, advisory record locks, async notification.

**O_CLOEXEC / FD_CLOEXEC.** Close the fd automatically on `exec`. - *Why it matters:* prevents leaking privileged fds into unrelated programs (a classic security bug).

**open() flags.** `O_RDONLY`/`O_WRONLY`/`O_RDWR`, `O_CREAT`, `O_EXCL` (fail if exists - the atomic way to create a lock file), `O_TRUNC`, `O_APPEND` (atomic seek-to-end on every write), `O_NONBLOCK`, `O_SYNC`/`O_DSYNC`, `O_DIRECT`, `O_NOFOLLOW`, `O_TMPFILE`, `O_CLOEXEC`.

**Buffered vs. unbuffered I/O.** Buffered: libc or the page cache absorbs the operation (fast, but data may not be on disk). Unbuffered: `O_DIRECT` or `fsync` forces the device. - *Distinction:* `write()` returning does **not** mean the data is durable; only `fsync`/`fdatasync` gives that guarantee.

**Blocking vs. non-blocking vs. asynchronous I/O.** Blocking: the call sleeps until it can complete. Non-blocking (`O_NONBLOCK`): returns `EAGAIN` immediately if it cannot. Asynchronous (POSIX AIO, `io_uring`, Linux AIO): the call returns immediately and completion is signalled later (signal, callback, completion queue).

**Level-triggered vs. edge-triggered readiness.** Level-triggered (`epoll` default, `select`, `poll`): you are told whenever the fd *is* ready. Edge-triggered (`EPOLLET`): you are told only when it *becomes* ready, so you must drain it fully. - *Bug source:* using edge-triggered with a partial read hangs forever.

**select / poll / epoll.** Readiness notification for many fds. `select` is O(n) with an fd-set limit; `poll` is O(n) without the limit; `epoll` is O(1) per event with a kernel-side interest list.

**ioctl().** A catch-all syscall for device-specific operations that do not fit read/write (set terminal size, get NIC flags, issue NVMe passthrough). - *Security note:* each ioctl is an attack surface that must validate its argument.

**mmap().** Map a file or anonymous memory into the address space. Flags: `MAP_SHARED` (writes visible to others and to the file), `MAP_PRIVATE` (COW), `MAP_ANONYMOUS` (no file), `MAP_FIXED`, `MAP_POPULATE`. - *vs.* `read`: `mmap` avoids the copy and lets the page cache be shared directly.

**brk / sbrk.** Grow/shrink the heap by moving the program break. - *Modern practice:* glibc uses `mmap` for large allocations and `brk` for small ones.

**malloc / free.** User-space heap allocator. - *Failure modes:* memory leak (never freed), double free, use-after-free, heap overflow, fragmentation. - *Note:* `free` does not return memory to the OS unless the top of the heap is freed or the block was `mmap`ed.

**Memory leak.** Allocated memory that becomes unreachable without being freed. - *Detection:* Valgrind, ASan/LeakSanitizer, heaptrack.

**Stack overflow.** Exhausting the stack via unbounded recursion or a huge local array. - *Symptom:* SIGSEGV on the guard page. - *vs.* **buffer overflow**: writing past a buffer's end, which may or may not be on the stack.

## 3.2 IPC

**IPC (Inter-Process Communication).** Any mechanism by which isolated processes exchange data or synchronise. All of them are mediated by the kernel, because only the kernel can see both address spaces.

**Pipe.** A unidirectional byte stream with a kernel buffer (64 KiB default on Linux), created by `pipe()` which returns `[read_fd, write_fd]`. - *Semantics:* a read on an empty pipe blocks; a write to a full pipe blocks; `read` returns 0 (EOF) when all write ends are closed; `SIGPIPE` is raised if you write with no readers. - *Limitation:* only between related processes (inherited fds), one direction, no message boundaries.

**FIFO / named pipe.** A pipe with a name in the file system (`mkfifo`), so unrelated processes can open it. - *Still* one-directional and byte-stream.

**Socket.** A bidirectional endpoint. Families: `AF_UNIX` (local, filesystem or abstract namespace), `AF_INET`/`AF_INET6` (network). Types: `SOCK_STREAM` (TCP, reliable ordered bytes), `SOCK_DGRAM` (UDP, unreliable datagrams), `SOCK_SEQPACKET` (reliable, message boundaries preserved).

**UNIX domain socket.** A socket addressed by a filesystem path or an abstract name; supports credential passing (`SCM_CREDENTIALS`) and fd passing (`SCM_RIGHTS`). - *Faster* than TCP loopback because it skips the network stack.

**Message queue.** A kernel-maintained queue of discrete messages (POSIX `mq_open`, SysV `msgget`). - *Advantage over a pipe:* preserves message boundaries and allows priorities.

**Shared memory.** The same physical pages mapped into two or more address spaces (`shm_open`+`mmap`, SysV `shmget`/`shmat`, or `MAP_SHARED`). - *Fastest* IPC (zero copy) but provides **no** synchronisation: the processes must add semaphores or mutexes in the shared region. - *Danger:* a bug in one process corrupts the other's data; the kernel cannot check accesses after the mapping exists.

**Semaphore (IPC).** A kernel-persistent counting semaphore usable across processes (POSIX `sem_open`, SysV `semget`). - *vs.* a pthread mutex: a mutex lives in memory and is process-private unless placed in shared memory with `PTHREAD_PROCESS_SHARED`.

**Signal.** See Part 2. - *IPC use:* `SIGUSR1`/`SIGUSR2` as a notification; `SIGCHLD` for child exit.

**Signal handler.** A function installed with `signal()` or `sigaction()` that runs on delivery. - *Constraints:* it may interrupt any instruction, so it must be **async-signal-safe** (only call reentrant functions; `printf` and `malloc` are not safe). - *Technique:* the handler sets a `volatile sig_atomic_t` flag and returns; the main loop acts on it.

**Signal mask / blocked signals.** Per-thread set of signals whose delivery is deferred. - *Why:* to protect critical sections from reentrancy.

**SIGKILL / SIGSTOP.** Cannot be caught, blocked or ignored. - *Why:* guarantees an administrator can always terminate or stop a process.

**EINTR.** A syscall returned early because a signal was delivered. - *Handling:* retry the call, or install the handler with `SA_RESTART` so the kernel restarts restartable syscalls automatically.

**SIGPIPE.** Raised when writing to a pipe/socket with no reader. - *Why `head` works:* `head` exits, the writer gets SIGPIPE and dies instead of writing forever.

**IPC cost.** Every operation is at least one syscall (mode switch + validation + copy) and often two context switches (block + wake). - *Order of magnitude:* a function call ~1 ns, a syscall ~0.5-2 µs, a round-trip IPC ~5-20 µs. - *Consequence:* threads are preferred when data is shared heavily; processes when isolation matters more.

**Framing.** The problem that a byte-stream channel has no message boundaries: one `read` may return half a message or two messages. - *Solutions:* length prefixes, delimiters, fixed-size records, or `SOCK_SEQPACKET`.

## 3.3 The shell

**Shell.** A user-space command interpreter. - *Not* part of the kernel.

**Builtin.** A command implemented inside the shell process (`cd`, `export`, `exit`) because it must change the shell's own state. - *vs.* external command: a separate program started with fork+exec.

**Pipeline.** `a | b | c`: the shell creates *n−1* pipes, forks *n* children, `dup2`s each child's stdin/stdout onto the right pipe ends, closes the unused ends, and `exec`s. The parent closes all pipe fds and waits.

**Redirection.** `>`, `>>`, `<`, `2>`, `&>` implemented with `open` + `dup2` in the child before `exec`.

**Job control.** Foreground/background jobs (`&`, `Ctrl-Z`, `fg`, `bg`, `jobs`) implemented with process groups, `SIGTSTP`/`SIGCONT`, and terminal foreground-process-group ownership.

**Exit status.** An 8-bit value returned by `exit`/`return`; 0 conventionally means success. Retrieved with `waitpid` and `$?`.

**Environment.** The `envp` array of `KEY=VALUE` strings inherited across `exec`. - *vs.* shell variables: not exported, so not inherited.

**PATH.** The colon-separated list of directories searched by `execvp` for a bare command name. - *Security note:* a `PATH` containing `.` allows a local attacker to plant a malicious `ls`.

---

# Part 4 - Threads and concurrency

**Thread.** The unit of execution and scheduling inside a process. It owns: a stack, a register context (PC, SP, GPRs), a TLS block, a signal mask, scheduling attributes (priority, affinity), and a TCB. It shares: the address space, heap, globals, open fds, cwd, signal handlers, credentials.

**Concurrency vs. parallelism.** *Concurrency* is dealing with several tasks that are logically in progress at once - possible on one core by interleaving. *Parallelism* is executing several tasks literally at the same instant - requires multiple cores. - *Consequence:* a concurrent program must be correct under any interleaving; a parallel program additionally must be correct under simultaneous execution.

**Task / job.** Loose synonyms for a unit of work. In scheduling theory a *job* is a schedulable unit with an arrival time and a burst time; in Linux `task` = `task_struct` = thread.

**Kernel-level thread.** A thread the kernel knows about and schedules individually. - *Pro:* true parallelism, independent blocking. - *Con:* each switch is a syscall.

**User-level thread / green thread.** Threads managed entirely by a library in user space, multiplexed onto kernel threads. - *Pro:* extremely cheap creation and switching (no syscall). - *Con:* a blocking syscall blocks the whole kernel thread underneath, and there is no parallelism without multiple kernel threads.

**M:N threading / scheduler activations.** *M* user threads multiplexed onto *N* kernel threads, with the kernel **upcalling** the library when a kernel thread blocks or a new CPU becomes available so the library can schedule another user thread. - *E.g.* Go's goroutines (M:N with work stealing), Erlang processes, Java virtual threads.

**pthreads (POSIX threads).** The standard thread API: `pthread_create`, `pthread_join`, `pthread_detach`, `pthread_exit`, `pthread_self`, `pthread_mutex_*`, `pthread_cond_*`, `pthread_rwlock_*`, `pthread_barrier_*`, `pthread_key_*`.

**pthread_create.** `pthread_create(&tid, attr, start_routine, arg)` - makes a new thread ready to begin at `start_routine(arg)`. Returns 0 or an error code (it does *not* set `errno`).

**pthread_join.** Blocks until the target thread terminates, retrieves its return value, and releases its resources. - *vs.* **pthread_detach**: marks the thread so its resources are released automatically on exit; a detached thread cannot be joined.

**Joinable vs. detached.** Joinable threads must be joined or they leak (zombie threads). Detached threads clean up after themselves.

**pthread_exit.** Terminates the calling thread only, delivering the value to a joiner. - *vs.* `return` from the start routine: equivalent. - *vs.* `exit()`: terminates the *whole process*, all threads.

**Thread-local storage (TLS).** Per-thread variables (`__thread`, `_Thread_local`, `pthread_key_create`). - *E.g.* `errno` is TLS so that two threads failing simultaneously do not clobber each other's error code.

**Reentrant function.** A function safe to call again before a previous call has returned (no static/global mutable state, no shared buffers). - *vs.* **thread-safe**: safe to call concurrently from multiple threads (may use locks). A reentrant function is thread-safe; a thread-safe function need not be reentrant.

**Thread safety.** A property of code that behaves correctly under concurrent calls. - *Achieved by:* no shared mutable state, immutability, locks, atomics, thread-local storage.

**Thread pool.** A fixed set of worker threads consuming tasks from a queue. - *Why:* amortises thread creation cost and bounds concurrency. - *E.g.* a web server with 200 workers.

**Fork-join.** A parallel pattern: split work into subtasks, run them in parallel, join and combine. - *E.g.* `std::async`, OpenMP `parallel for`, Java `ForkJoinPool`.

**Data parallelism.** The same operation applied to different elements of a large data set (SIMD, GPU, `#pragma omp parallel for`). - *vs.* **task parallelism**: different operations running concurrently on different data.

**Pipeline parallelism.** Stages of a computation run concurrently on different items (a CPU pipeline, a streaming media pipeline, a shell pipeline).

**Embarrassingly parallel.** A workload with no dependencies between units, so speedup is nearly linear. - *E.g.* rendering independent frames, brute-forcing independent keys.

**Amdahl's law.** Speedup with $N$ processors when a fraction $p$ is parallelisable:
$$S(N) = \frac{1}{(1-p) + \frac{p}{N}}, \qquad \lim_{N\to\infty} S = \frac{1}{1-p}.$$
- *Interpretation:* the serial fraction sets a hard ceiling. 5 % serial code caps speedup at 20×.

**Gustafson's law.** Scaled speedup: if the problem size grows with the machine, $S = (1-p) + pN$. - *vs.* Amdahl: Amdahl fixes the problem size, Gustafson fixes the execution time.

**Strong vs. weak scaling.** Strong scaling: fixed problem, more processors, measure time. Weak scaling: problem grows proportionally with processors, measure whether time stays constant.

**Speedup / efficiency.** $S = T_1/T_N$; $E = S/N$. - *Efficiency < 1* because of serial sections, communication, contention and load imbalance.

**Granularity.** The amount of work between synchronisation points. - *Fine-grained:* much parallelism, high overhead. *Coarse-grained:* little overhead, less parallelism.

**Cache affinity.** The benefit of running a thread on the core whose cache holds its working set. - *Consequence:* the scheduler should avoid migrating threads unnecessarily.

**Thread migration.** Moving a thread to another core. - *Cost:* cold L1/L2, TLB entries lost, NUMA distance.

**Work stealing.** See Part 7.

**Gang scheduling / co-scheduling.** Scheduling a set of related threads (e.g. an MPI rank group) simultaneously on different cores so they can communicate without spinning. - *Why:* prevents the classic "one thread waits for a partner that is not scheduled" stall.

**BSP (Bulk Synchronous Parallel).** A model with alternating compute and barrier phases. - *E.g.* MapReduce, most GPU kernels.

---

# Part 5 - Synchronisation

## 5.1 The problem

**Race condition.** A situation where the correctness of a program depends on the relative timing of concurrent accesses to shared state, with at least one access being a write. - *E.g.* two threads doing `counter++` (load, add, store) can both read 5 and both write 6, losing one increment.

**Data race.** The precise, formal subset: two threads access the same memory location concurrently, at least one is a write, and there is no synchronisation ordering them. - *Note:* a data race is undefined behaviour in C/C++/Java; a race condition is a broader logical bug that can exist even with atomics (e.g. check-then-act).

**Atomicity.** The property that an operation appears to happen instantaneously - no intermediate state is observable. - *E.g.* `x++` is not atomic; `atomic_fetch_add` is.

**Critical section.** A region of code that accesses a shared resource and must therefore be executed by at most one thread at a time. - *Structure:* entry section (acquire), critical section, exit section (release), remainder section.

**Mutual exclusion.** At most one thread inside the critical section at any time.

**Progress.** If no thread is in the critical section and some wish to enter, one must be admitted, and the decision cannot be postponed indefinitely by threads in their remainder section. - *Rules out:* a solution where a thread outside the section blocks others.

**Bounded waiting.** There is a bound on how many times other threads may enter before a waiting thread gets in. - *Rules out:* starvation.

**Starvation.** A thread is runnable and could proceed, but the policy never selects it. - *vs.* **deadlock**: in starvation the system makes progress; in deadlock it does not. - *E.g.* a low-priority thread under a strict priority scheduler with a steady stream of high-priority work.

**Livelock.** Threads keep executing and changing state but make no real progress (they keep retrying and colliding). - *E.g.* two people stepping aside for each other in a corridor; two threads with exponential backoff that keep colliding.

**Deadlock.** A set of threads each waiting for a resource held by another in a cycle, so none can ever proceed. - See Part 6.

## 5.2 Hardware primitives

**Atomic instruction.** A single instruction that performs a read-modify-write indivisibly with respect to all other cores.

**Test-and-set (TAS).** Atomically writes 1 and returns the old value. - *Use:* `while (test_and_set(&lock));` is the simplest spinlock.

**Test-and-test-and-set (TATAS).** Spin on a plain read until it looks free, then attempt TAS. - *Why better:* plain reads can hit in the local cache, so you avoid hammering the bus with atomic operations.

**Compare-and-swap (CAS).** Atomically: if `*p == expected`, set `*p = new` and return true; else return false (and usually the current value). - *The* universal primitive: it can implement any lock or lock-free structure.

**Fetch-and-add (FAA).** Atomically adds and returns the previous value. - *Use:* ticket locks, counters.

**LL/SC (Load-Linked / Store-Conditional).** ARM, POWER, RISC-V: `ll` loads and marks the line; `sc` stores only if no other write intervened. - *Advantage over CAS:* immune to the ABA problem.

**Ticket lock.** `ticket = FAA(&next); while (now_serving != ticket);` - FIFO fairness with two counters, but every waiter spins on the same `now_serving` word (cache-line contention).

**MCS lock.** Each waiter enqueues its own node and spins on a flag *inside its own node*, so spinning generates no coherence traffic; the releaser writes only to its successor's flag. - *Properties:* FIFO, O(1) remote references per acquisition, scales to many cores. - *Cost:* one node per thread that must outlive the wait.

**CLH lock.** Similar queue-based design, spinning on the *predecessor's* node; better for NUMA because each thread spins on a remote node it already has.

**Backoff / exponential backoff.** After a failed attempt, wait a random increasing delay before retrying. - *Why:* decorrelates contenders and reduces collision storms.

**Cache coherence.** The hardware protocol (MESI/MOESI) that keeps per-core caches consistent: a write must invalidate or update every other copy of the line. - *Consequence:* a contended lock word "ping-pongs" between cores, and each transfer costs tens to hundreds of cycles.

**False sharing.** Two independent variables on the same cache line cause invalidation traffic although no data is logically shared. - *Fix:* pad/align each to its own 64-byte line (`alignas(64)`).

**True sharing.** Genuine sharing of the same variable - unavoidable traffic, minimised by reducing the frequency of access (batching, per-thread counters summed at the end).

**Memory ordering / memory model.** The rules for how loads and stores from one core may be observed out of program order by another. - *x86:* TSO (total store order) - stores are not reordered with stores, but loads may pass stores. - *ARM/POWER:* weakly ordered - almost anything may reorder. - *Consequence:* a lock that works on x86 can be broken on ARM.

**Fence / barrier instruction.** `mfence`, `dmb ish`, `sfence` - forces ordering of memory operations. - *vs.* **compiler barrier** (`asm volatile("" ::: "memory")`): only stops the compiler from reordering, not the CPU.

**Acquire / release semantics.** An *acquire* load prevents later operations from moving before it; a *release* store prevents earlier operations from moving after it. - *Use:* lock acquisition is an acquire, release is a release; together they make the critical section properly ordered.

**Sequential consistency.** The strongest model: all operations appear in one global total order consistent with program order. - *Cost:* expensive; `std::memory_order_seq_cst` is the default in C++.

**volatile.** In C/C++, tells the compiler the value may change outside the program (MMIO, signal handlers) and forbids caching it in a register. - *It is NOT* a synchronisation primitive: it provides no atomicity and no ordering with respect to other threads. Java's `volatile` *does* provide acquire/release.

**ABA problem.** A CAS succeeds because the value changed A→B→A, hiding the intermediate change. - *Fix:* tagged pointers (version counter), hazard pointers, or LL/SC.

## 5.3 Software constructs

**Lock.** An object with `acquire` (block until free, then take) and `release` (free and wake a waiter).

**Spinlock.** A lock whose waiters busy-wait. - *When correct:* the critical section is shorter than two context switches, and preemption is disabled or another core is available. - *When wrong:* long waits (wastes CPU), single core without preemption (deadlocks: the holder can never run).

**Blocking lock / sleeping lock.** A lock whose waiters are put to sleep and woken on release. - *Cost:* two context switches per contended acquisition.

**Adaptive mutex.** Spins briefly, then blocks. - *E.g.* Linux futex-based mutexes, Java's adaptive spinning.

**Futex (fast userspace mutex).** A Linux primitive: the uncontended case is a pure user-space atomic operation; only contention enters the kernel (`FUTEX_WAIT`/`FUTEX_WAKE`). - *Why it matters:* makes uncontended locks as cheap as a CAS.

**Mutex.** A mutual-exclusion lock with **ownership**: only the thread that locked it may unlock it. - *vs.* **binary semaphore**: no ownership, so any thread may post it. - *Consequence:* a mutex can detect misuse (unlock by non-owner) and supports priority inheritance; a semaphore cannot.

**Semaphore.** A counter with two atomic operations:
- **P / wait / down / `sem_wait`** - decrement; if the result would be negative, block.
- **V / signal / up / `sem_post`** - increment; if waiters exist, wake one.

- *Binary semaphore:* initial value 1, behaves like a mutex without ownership. - *Counting semaphore:* initial value *N*, models *N* identical resources. - *Danger:* no ownership, so a missing `V` deadlocks and a stray `V` corrupts the invariant.

**Condition variable (CV).** A wait queue associated with a predicate over shared state. Operations:
- `wait(cv, mutex)` - atomically release the mutex and block; on wake, reacquire the mutex.
- `signal(cv)` - wake one waiter (no effect if none).
- `broadcast(cv)` - wake all waiters.

- *Why it must be paired with a mutex:* the predicate is shared state; without the mutex, a signal between the predicate check and the wait would be lost (**lost wakeup**), and the predicate could change while being tested.

**Predicate.** The condition a thread waits for (`!queue_empty`, `space_available`). - *Rule:* always re-test it in a `while` loop, never `if`.

**Mesa semantics.** `signal` only makes a waiter runnable; it must reacquire the mutex and re-check the predicate. - *Consequence:* `while (!pred) wait();` is mandatory. - *Used by:* POSIX, Java, Windows.

**Hoare semantics.** `signal` transfers control immediately to the waiter, which runs to completion (or until it waits again) before the signaller resumes. - *Pro:* easier to reason about. - *Con:* requires extra context switches; rarely implemented.

**Lost wakeup.** A signal sent after the waiter checked the predicate but before it called `wait`, so the waiter sleeps forever. - *Prevented by:* holding the mutex across check-and-wait.

**Spurious wakeup.** `wait` returns without any signal. - *Allowed by POSIX* (to simplify implementation); handled by the `while` loop.

**Barging.** A newly arriving thread acquires the lock ahead of a thread that was just woken. - *Consequence:* the woken thread may find the predicate false again; also a fairness problem.

**Monitor.** A language-level construct bundling a mutex, the shared state, and one or more CVs, with the guarantee that only one thread is active inside. - *E.g.* Java `synchronized` + `wait`/`notify`/`notifyAll`; C# `lock` + `Monitor.Wait`/`Pulse`.

**Readers-writers lock (rwlock).** Allows concurrent readers or one exclusive writer. - *Variants:*
- **Reader preference** - new readers may enter while a writer waits $\rightarrow$ writers starve.
- **Writer preference** - once a writer waits, new readers block $\rightarrow$ readers starve.
- **Fair / FIFO** - arrival order, no starvation, lower concurrency.

**Barrier.** A synchronisation point where *N* threads must all arrive before any may proceed. - *E.g.* `pthread_barrier_wait`, BSP phases, GPU `__syncthreads()`.

**Seqlock.** A lock optimised for read-mostly data: readers read a sequence counter before and after, retrying if it changed or is odd; writers increment it (odd while writing). - *Pro:* readers never block or write. - *Con:* readers may retry; only safe for data that can be re-read.

**RCU (Read-Copy-Update).** Readers take no lock and execute no atomic instruction; writers copy the structure, modify the copy, and publish it with a single atomic pointer store; the old version is freed after a **grace period** once every reader has passed a **quiescent state**. - *Pro:* scales perfectly for read-mostly data. - *Con:* readers must not sleep; writers pay copying and deferred-free cost. - *E.g.* Linux routing tables, dentry cache, `/proc` iteration.

**Grace period.** The interval after a writer publishes a new version during which it waits until all pre-existing readers have finished.

**Quiescent state.** A point where a thread provably holds no RCU references (a context switch, a return to user mode, an idle loop).

**Lock-free.** At least one thread always makes progress in a finite number of steps (the system as a whole is not blocked). - *vs.* **wait-free**: *every* thread makes progress in a bounded number of steps. - *vs.* **obstruction-free**: progress if run in isolation. - *Trade-off:* lock-free avoids deadlock and priority inversion but is far harder to write and reason about.

**Optimistic vs. pessimistic concurrency.** Pessimistic: acquire a lock before touching shared state. Optimistic: read without a lock, then validate (CAS, version counter, transaction) and retry on conflict. - *Optimistic wins* when conflicts are rare.

**Transactional memory (TM).** Hardware or software support for atomic, isolated, rollback-capable regions. - *HTM:* Intel TSX (`xbegin`/`xend`), which aborts on conflict. - *Pro:* composable. - *Con:* aborts under contention, limited capacity.

**Lock elision.** Using HTM to skip taking a lock when no conflict occurs. - *E.g.* `-fgnu-tm`, IBM z-series.

**Priority inversion.** A high-priority thread is blocked by a low-priority thread holding a needed lock, while a medium-priority thread preempts the low one and prolongs the block. - *Famous case:* Mars Pathfinder (1997), fixed by enabling priority inheritance remotely.

**Priority inheritance.** While holding a lock, the low-priority thread temporarily inherits the priority of the highest waiter. - *vs.* **priority ceiling**: the lock is assigned the priority of the highest thread that can ever take it, and any holder is boosted to that level.

**Lock ordering / lock hierarchy.** A global rule that locks must be acquired in a fixed order (e.g. by address or by level), which makes circular wait impossible. - *The* practical deadlock-prevention technique.

**try_lock / timeout.** Attempt to acquire without blocking, or with a deadline; on failure, release everything held and retry. - *Why:* breaks hold-and-wait and gives liveness under contention.

**Lock convoy.** Many threads repeatedly contending for the same lock, so throughput collapses as the lock bounces between cores. - *Fix:* finer-grained locks, per-CPU data, RCU, batching.

**Lock granularity.** Coarse-grained: one lock for a large structure (simple, low concurrency). Fine-grained: many locks (high concurrency, high deadlock risk, more overhead).

---

# Part 6 - Deadlock

**Deadlock.** A permanent standstill in which a set of threads each hold a resource and wait for a resource held by another in a cycle. - *Formal:* a state from which no thread can ever proceed without external intervention.

**Coffman's four necessary conditions.** All four must hold simultaneously:
1. **Mutual exclusion** - the resource is non-shareable and held exclusively. *(Largely inherent: a printer, a lock word.)*
2. **Hold-and-wait** - a thread holds one resource while requesting another. *(Policy: removable by all-at-once allocation.)*
3. **No preemption** - a resource is released only voluntarily. *(Largely inherent: you cannot snatch a lock mid-critical-section.)*
4. **Circular wait** - a cycle of holders and requesters exists. *(Policy: removable by global lock ordering.)*

**Resource allocation graph.** Bipartite graph of processes and resource types, with request edges (P→R) and assignment edges (R→P). - *With single instances*, a cycle ⇔ deadlock. - *With multiple instances*, a cycle is necessary but not sufficient.

**Wait-for graph.** The collapsed form: nodes are processes, edge $P_i \to P_j$ means $P_i$ waits for something $P_j$ holds. - *Detection:* a cycle means deadlock (single-instance case).

**Reduction algorithm.** For multiple instances: repeatedly find a process whose remaining requests can all be satisfied by currently available instances, mark it as finishable, and add its held instances to the pool. If some processes remain unmarked at the end, they are deadlocked. - *Complexity:* $O(V^2 E)$ or better.

**Deadlock prevention.** Structurally eliminate one of the four conditions:
- Against hold-and-wait: request all resources at once, or release everything before requesting more.
- Against no preemption: allow preemption with rollback (rarely practical).
- Against circular wait: impose a total order on resources and acquire in increasing order.
- Against mutual exclusion: make the resource shareable (spooling a printer, read-only data).

**Deadlock avoidance.** Use advance knowledge of maximum claims to refuse requests that would lead to an unsafe state. - *Requires:* each process declares its maximum need up front.

**Safe state.** A state in which there exists at least one ordering of the processes such that each can obtain its remaining maximum need from the currently available resources plus what earlier processes release. - *Unsafe ≠ deadlocked*: an unsafe state merely *may* deadlock.

**Banker's algorithm.** The classic avoidance algorithm: on each request, pretend to grant it, then run the safety check; grant only if the result is safe. - *Complexity:* $O(n^2 m)$. - *Why unused in practice:* maximum claims are unknown, processes are dynamic, and it is over-conservative.

**Deadlock detection and recovery.** Let deadlock happen, detect it periodically or on blocking, then recover by (a) killing a victim, (b) rolling back a checkpoint, or (c) preempting a resource. - *Victim selection:* minimise lost work, avoid starvation (include a rollback count).

**Deadlock ignorance / the Ostrich algorithm.** Ignore the problem because it is rare and detection is expensive. - *What Linux and Windows actually do* for most resources; they rely on lock ordering discipline and `lockdep` to catch violations in testing.

**lockdep.** A Linux runtime lock validator that records the lock-acquisition graph and reports cycles and inconsistent ordering before they deadlock.

**Resource.** Anything a thread can hold and wait for: a lock, a file, a semaphore, a buffer slot, a device, memory.

**Preemptable vs. non-preemptable resource.** Preemptable can be taken away without harm (memory pages, CPU); non-preemptable cannot (a printer mid-job, a lock inside a critical section).

---

# Part 7 - Scheduling

## 7.1 Metrics

**Arrival time.** When a job becomes ready.

**Burst time / service time.** How long the job needs the CPU.

**Completion time.** When it finishes.

**Response time.** From arrival to the *first* time it gets the CPU. - *What interactive users feel.*

**Turnaround time.** From arrival to completion. - *What batch users care about.

**Waiting time.** Total time spent in the ready queue (turnaround − burst).

**Throughput.** Jobs completed per unit time.

**CPU utilisation.** Fraction of time the CPU does useful work.

**Fairness.** Whether comparable jobs get comparable service. - *vs.* **predictability**: whether a job's timing is repeatable (matters for real-time).

**Overhead.** Time spent scheduling rather than running (context switches, queue operations).

**Trade-off.** Response vs. throughput: Round Robin gives excellent response but poor turnaround; FIFO gives good turnaround for long jobs but terrible response for short ones. You cannot optimise both.

## 7.2 Algorithms

**FIFO / FCFS.** Run in arrival order, non-preemptive. - *Optimal for average response* only when all jobs arrive together with equal length. - *Pathology:* **convoy effect** - one long job at the head delays every short job behind it, and I/O devices idle while everyone waits.

**LIFO.** Last in, first out. - *Pathology:* starvation of early arrivals. Used only in specific caches/stacks.

**SJF (Shortest Job First).** Non-preemptive; pick the shortest total burst. - *Optimal for average response time* when all jobs are available at once. - *Problem:* requires knowing the burst time; estimate with exponential averaging: $\tau_{n+1} = \alpha t_n + (1-\alpha)\tau_n$.

**SRTF / STCF (Shortest Remaining Time First).** Preemptive SJF: always run the job with the least remaining work. - *Optimal for average turnaround time.* - *Problem:* still needs future knowledge; long jobs starve.

**Round Robin (RR).** Each job gets a quantum $q$; on expiry it goes to the back of the queue. - *Properties:* good response, fair, no starvation. - *Quantum trade-off:* small $q$ $\rightarrow$ good response but high switch overhead; large $q$ $\rightarrow$ degenerates to FIFO. Rule of thumb: $q$ should be slightly larger than the typical burst so most jobs finish in one quantum, and much larger than the context-switch cost (e.g. 10 ms vs. 10 µs).

**Priority scheduling.** Always run the highest-priority ready job. - *Static priority:* fixed at creation. - *Dynamic priority:* adjusted by behaviour or age. - *Pathology:* starvation of low priorities. - *Fix:* **aging** - gradually raise the priority of waiting jobs.

**MLFQ / MFQ (Multi-Level Feedback Queue).** Several queues at different priorities:
- New jobs enter the top queue, served **round robin** with a small quantum.
- A job that exhausts its quantum is **demoted** one level (larger quantum).
- The bottom queue is served **FIFO**.
- **Aging** periodically promotes long-waiting jobs.

- *Why it works:* it approximates SJF without knowing burst times (short jobs finish before being demoted), gives RR responsiveness at the top and FIFO efficiency at the bottom. - *Weaknesses:* many tunable parameters, gameable (yield just before the quantum expires), misclassifies mixed I/O-CPU jobs, and aging can undo the priority ordering.

**Lottery scheduling.** Each job holds tickets; on each quantum a ticket is drawn at random. - *Pro:* probabilistic fairness, easy to implement proportional shares, composable (transfer tickets). - *Con:* variance; not deterministic.

**Stride scheduling.** Each job has a stride inversely proportional to its weight; always run the job with the smallest pass value, then add its stride. - *Pro:* deterministic proportional share. - *Con:* needs global state.

**WFQ (Weighted Fair Queueing).** Generalisation of fair queueing to arbitrary weights, used in network packet scheduling and in hypervisor CPU allocation.

**CFS (Completely Fair Scheduler).** Linux's default since 2.6.23: maintains a red-black tree of runnable tasks keyed by **vruntime** (virtual runtime, accumulated runtime divided by weight); always runs the smallest vruntime; new tasks start at the current minimum vruntime. - *Effect:* proportional fairness with $O(\log n)$ pick. - *Replaced in 6.6 by* **EEVDF** (Earliest Eligible Virtual Deadline First).

**nice value.** Linux user-space priority knob, −20 (highest) to +19 (lowest), mapping to a weight. - *Note:* `nice` is a *weight*, not a strict priority.

**Real-time scheduling classes.** `SCHED_FIFO` (run until it blocks or a higher-priority RT task arrives), `SCHED_RR` (RT with round robin), `SCHED_DEADLINE` (EDF with CBS bandwidth enforcement), `SCHED_OTHER` (CFS/EEVDF). - *Danger:* an RT task that spins starves everything else; the **RT throttling** mechanism reserves 5 % for non-RT.

**Rate Monotonic (RM).** Static-priority real-time scheduling: shorter period ⇒ higher priority. - *Guarantee:* schedulable if $\sum C_i/T_i \le n(2^{1/n}-1)$, which tends to $\ln 2 \approx 0.693$ as $n \to \infty$. - *Pro:* simple, predictable. - *Con:* leaves up to 31 % of the CPU unused.

**EDF (Earliest Deadline First).** Dynamic priority: always run the job with the nearest deadline. - *Guarantee:* optimal on one processor - schedulable iff $\sum C_i/T_i \le 1$. - *Con:* no guarantee under overload (domino effect), harder to implement, needs deadline tracking.

**LLF (Least Laxity First).** Run the job with the least slack (deadline − remaining work − now). - *Optimal* but causes many preemptions.

**Hard / firm / soft real-time.** Hard: missing a deadline is a system failure (flight control). Firm: the result is worthless after the deadline but the system survives (video frame). Soft: quality degrades (audio glitch).

**WCET (Worst-Case Execution Time).** The upper bound on a task's runtime, needed for any real-time guarantee.

**Utilisation bound.** The maximum total utilisation for which a scheduling algorithm guarantees all deadlines.

**Priority inversion.** See Part 5.

## 7.3 Multiprocessor scheduling

**Global run queue.** One queue shared by all cores, protected by one lock. - *Pro:* perfect load balance. - *Con:* the lock serialises all scheduling decisions; cache affinity is lost.

**Per-core run queue.** Each core has its own queue. - *Pro:* no global lock, good affinity. - *Con:* needs explicit load balancing.

**Load balancing.** Periodically moving tasks from loaded to idle cores. - *Push migration:* a periodic balancer moves tasks. - *Pull migration:* an idle core steals work.

**Work stealing.** Each core has a deque; it takes from its own **head** (LIFO, cache-warm, most recently created) and, when empty, steals from another core's **tail** (FIFO, oldest, least likely to be needed soon). - *Why the tail:* minimises contention with the owner and steals coarse-grained work. - *Cost:* stolen work is cold in the thief's cache; the deque needs its own synchronisation.

**Processor affinity.** Pinning a thread to a set of CPUs (`sched_setaffinity`). - *Hard affinity:* the thread may run only there. *Soft affinity:* a hint the scheduler may override.

**NUMA-aware scheduling.** Preferring cores on the same node as the thread's memory, and migrating pages toward the node where the thread runs.

**Gang scheduling.** See Part 4.

**Scheduling anomaly (Graham).** In a multiprocessor with dependencies, adding a processor or reducing a task's runtime can *increase* the makespan. - *Why:* it changes the priority order and thus the critical path.

**Energy-aware scheduling.** DVFS (dynamic voltage and frequency scaling), big.LITTLE / ARM DynamIQ (migrating light tasks to efficiency cores), and race-to-idle (finish fast, then sleep).

---

# Part 8 - Address translation

**Virtual address.** The address a program uses; interpreted by the MMU, not sent directly to memory.

**Physical address.** The address on the memory bus.

**Address space.** The range of virtual addresses a process may use, together with the mapping and permissions.

**MMU.** The hardware that, on every memory access, splits the virtual address into a virtual page number and an offset, looks up the page table, checks permissions, and forms the physical address.

**Translation.** The mapping VPN $\rightarrow$ PFN plus permission checks.

**Base-and-bound (base + limit).** Each process has a base register (physical start) and a bound register (length). The MMU checks `offset < bound` and adds base. - *Pro:* trivial, fast, relocatable. - *Con:* requires contiguous physical allocation, causes external fragmentation, prevents sharing and growth, and the whole process must be resident.

**Static vs. dynamic relocation.** Static: the loader patches addresses at load time (no protection, no swapping). Dynamic: the MMU translates at runtime (base-and-bound, paging).

**Segmentation.** The address space is divided into variable-size logical segments (code, data, stack, heap), each with a (base, limit) entry in a segment table. A virtual address is (segment number, offset). - *Pro:* matches program structure, per-segment protection and sharing. - *Con:* external fragmentation, expensive allocation, variable-size swapping.

**Paging.** The address space is divided into fixed-size **pages**; physical memory into equal **frames**. A page table maps VPN $\rightarrow$ PFN; the offset is copied unchanged. - *Pro:* no external fragmentation, trivial allocation, easy sharing and demand loading. - *Con:* internal fragmentation (average half a page per object), and the page table itself can be huge.

**Page.** The virtual unit (typically 4 KiB; also 2 MiB and 1 GiB huge pages).

**Frame / page frame.** The physical unit. Identified by its **PFN (page frame number)**.

**Page offset.** The low bits of the address, identical in virtual and physical form. With 4 KiB pages it is 12 bits.

**PTE (Page Table Entry).** One entry per virtual page containing the PFN plus flags: **present/valid**, **read/write**, **user/supervisor**, **accessed/reference**, **dirty**, **NX**, **global**, **cache-disable**, **COW**. - *Size:* typically 4 or 8 bytes.

**Page table.** The array (or tree) of PTEs. - *Per process*, pointed to by a register (x86 `CR3`, ARM `TTBR0`).

**Single-level page table.** One flat array covering the whole address space. - *Problem:* with a 32-bit address space and 4 KiB pages there are $2^{20}$ entries; at 4 B each that is 4 MiB per process, mostly empty.

**Multi-level page table.** The VPN is split into several indices; each level's table is allocated only if used. - *x86-64:* 4 levels (PML4 $\rightarrow$ PDPT $\rightarrow$ PD $\rightarrow$ PT), 9 bits each, covering 48-bit addresses; 5-level paging extends to 57 bits. - *Pro:* memory proportional to what is mapped. - *Con:* up to 4 memory accesses per translation (mitigated by the TLB and page-walk caches).

**Inverted page table.** One entry per *physical frame*, containing which (process, virtual page) currently occupies it, searched by hashing. - *Pro:* size proportional to physical memory, not to the address space. - *Con:* lookups require a hash and handle collisions; sharing is awkward. - *E.g.* PowerPC, IA-64, some ARM.

**Hashed page table.** A hash table keyed by VPN, used for sparse 64-bit address spaces.

**TLB (Translation Lookaside Buffer).** A small, fast, usually fully or set-associative cache of recent translations inside the MMU. - *Hit:* ~1 cycle. - *Miss:* a page-table walk (4 accesses on x86-64) or a trap to a software handler. - *Typical size:* 32-2048 entries.

**TLB reach.** Entries × page size - the amount of memory a TLB can cover without a miss. - *Why huge pages exist:* 2048 entries × 4 KiB = 8 MiB reach; with 2 MiB pages it becomes 4 GiB.

**ASID / PCID.** Tags that let the TLB hold entries for several address spaces simultaneously, avoiding a full flush on every context switch.

**TLB flush / shootdown.** Invalidating TLB entries. - *Local:* on the current core. - *Shootdown:* an IPI to every core that may have the entry cached, which is expensive and a scalability bottleneck for `munmap`-heavy workloads.

**Page fault.** A trap raised when a translation cannot be completed: the PTE is not present, or the access violates protection. - *Minor fault:* the page is in memory but not mapped (COW, first touch of an anonymous page) - cheap. - *Major fault:* the page must be read from disk/swap - expensive (milliseconds).

**Page fault handler.** Kernel routine that: validates the address against the process's VMAs (else SIGSEGV), finds or evicts a frame, reads the page, installs the PTE, flushes the TLB entry, and returns to retry the instruction.

**Demand paging.** Pages are loaded only on first access. - *Pro:* fast start, low memory use. - *Con:* unpredictable latency (major faults).

**Prepaging.** Loading several pages at once to avoid a burst of faults. - *E.g.* readahead on sequential access.

**Swap.** Backing store on disk for pages evicted from memory. - *Swap file* vs. *swap partition*: a file is flexible, a partition is faster and avoids file-system recursion.

**Page replacement policy.** Which page to evict when a frame is needed. - See Part 9.

**Dirty bit.** Set by hardware when a page is written; a dirty page must be written back before eviction, a clean one can simply be dropped.

**Reference / accessed bit.** Set by hardware on any access; used by clock and working-set algorithms.

**Protection bits.** Read/write/execute/user permissions in the PTE. - *W^X:* a page should never be both writable and executable.

**NX bit / DEP.** Marks a page non-executable, defeating classic stack-shellcode attacks.

**Copy-on-write (COW).** After `fork`, parent and child share all pages read-only. On a write, the fault handler copies the page, gives the writer a private writable copy, and leaves the other process with the original. - *Benefit:* `fork` becomes O(page tables) instead of O(memory), and `fork`+`exec` never copies data at all.

**Shadow page table.** See Part 1.

**EPT / NPT (nested paging).** A second level of page tables translating guest-physical to host-physical, so the hypervisor need not maintain shadow tables. - *Cost:* a TLB miss may require up to 24 memory accesses (4 levels × 2).

**Huge pages / THP.** 2 MiB or 1 GiB pages that reduce TLB pressure and page-table depth. - *THP (Transparent Huge Pages):* the kernel promotes contiguous 4 KiB pages automatically. - *Cost:* internal fragmentation and higher fault/compaction latency.

**VMA (Virtual Memory Area).** Linux's descriptor for one contiguous mapped region (code, heap, stack, each `mmap`). Stored in a red-black tree and a linked list; a fault is validated by searching it.

**Overcommit.** Allowing `malloc`/`mmap` to succeed for more virtual memory than physical+swap. - *Linux modes:* heuristic (default), always, never. - *Consequence:* the **OOM killer** may kill a process later.

**OOM killer.** Linux's last resort when memory cannot be reclaimed: choose a victim by `oom_score` (roughly memory usage, adjusted by `oom_score_adj`) and SIGKILL it.

**ASLR (Address Space Layout Randomization).** Randomising the base addresses of the stack, heap, mmap region and (with PIE) the executable on every run. - *Defeats:* hard-coded return addresses and ROP gadgets. - *Weakness:* 32-bit ASLR has few bits of entropy; information leaks defeat it.

**PIE (Position-Independent Executable).** An executable compiled to run at any base address, so ASLR can randomise the main binary too. - *vs.* non-PIE: fixed load address, so its gadgets are at known addresses.

**KASLR.** ASLR for the kernel image.

**Guard page.** See Part 2.

**Canonical address.** On x86-64, a 48-bit virtual address must have bits 63:48 all equal to bit 47; otherwise the access faults.

**Page-table walk.** The hardware (or software) traversal of the page-table levels to find a PTE. - *Cached by:* the TLB and the **page-walk cache** (a cache of intermediate-level entries).

**Hardware vs. software TLB miss handling.** x86 walks the page table in hardware; MIPS/SPARC raise a TLB-miss exception and the kernel walks it in software. - *Trade-off:* hardware is faster but inflexible; software allows arbitrary table structures.

---

# Part 9 - Caching and virtual memory

## 9.1 Cache fundamentals

**Cache.** A small, fast store holding a subset of a larger, slower store, exploiting locality.

**Locality.** **Temporal**: recently used items are used again soon. **Spatial**: items near a used item are used soon. **Sequential**: a special case of spatial - access with a constant stride of 1.

**Cache line / block.** The unit of transfer and tag comparison (typically 64 B). - *Why not bytes:* the tag overhead would dominate, and spatial locality means neighbours are likely needed.

**Hit / miss.** The requested line is / is not present.

**Hit rate / miss rate.** Fraction of accesses that hit / miss. $\text{AMAT} = t_{\text{hit}} + \text{miss rate} \times t_{\text{miss}}$.

**Tag / index / offset.** The address is split: offset selects the byte in the line, index selects the set, tag identifies which line occupies it.

**Direct-mapped.** Each index has exactly one slot. - *Pro:* one comparator, fast, cheap. - *Con:* **conflict misses** when two hot lines share an index.

**Set-associative.** Each index has *N* ways; the tag is compared against all *N* in parallel. - *Typical:* 4-16 ways. - *Trade-off:* more ways = fewer conflict misses but slower and more expensive.

**Fully associative.** Any line can go anywhere; all tags compared in parallel. - *Used for:* TLBs, small victim caches.

**Way / set.** A set is a group of ways sharing an index; a way is one slot in a set.

**Compulsory (cold) miss.** The first access to a line - unavoidable.

**Capacity miss.** The working set exceeds the cache size - unavoidable without a bigger cache.

**Conflict miss.** The line was evicted because another line mapped to the same set - avoidable with higher associativity.

**Coherence miss.** Another core invalidated the line - inherent to sharing.

**Replacement policy.** Which line to evict:
- **OPT / MIN / Belady** - evict the one used furthest in the future. Optimal, but requires the future; used only as a reference.
- **LRU** - evict the least recently used. Near-optimal, but exact LRU is expensive; approximated by **clock / second chance** (a reference bit and a circular hand).
- **NRU** - not recently used, a coarse clock variant.
- **FIFO** - evict the oldest. Simple, but can suffer Belady's anomaly.
- **Random** - simple and surprisingly competitive.
- **LFU** - least frequently used; suffers from stale popularity.

**Belady's anomaly.** With FIFO, increasing the number of frames can *increase* the number of page faults. - *Why:* FIFO is not a stack algorithm.

**Stack algorithm.** A policy where the set of pages resident with *N* frames is always a subset of the set with *N+1* frames. - *Consequence:* the fault rate is monotone in the frame count, so no anomaly. - *Examples:* LRU, OPT. - *Non-examples:* FIFO, random.

**Write-through.** Every write goes to the cache and to the next level. - *Pro:* simple, always consistent. - *Con:* high write traffic.

**Write-back.** Writes go only to the cache; the line is marked **dirty** and written back on eviction. - *Pro:* far fewer writes. - *Con:* coherence and crash-consistency complexity.

**Write-allocate vs. no-write-allocate.** On a write miss, either fetch the line into the cache (write-allocate, usual with write-back) or write straight through (no-write-allocate, usual with write-through).

**Write-around.** Bypass the cache on writes to avoid polluting it with data that will not be re-read.

**Prefetching.** Fetching lines before they are requested. - *Hardware:* stride detectors. - *Software:* explicit prefetch instructions, `readahead()`.

**Cache pollution.** Useful lines evicted by streaming data that will never be reused. - *Fix:* non-temporal (streaming) stores, `madvise(MADV_DONTNEED)`, cache-bypassing loads.

**Inclusive vs. exclusive caches.** Inclusive: L2 contains everything in L1 (easy invalidation, wastes capacity). Exclusive: L2 holds only what L1 does not (better capacity, harder coherence).

## 9.2 Virtual memory

**Virtual memory.** The abstraction that gives each process a large, private, contiguous address space backed by a combination of RAM and disk. - *Benefits:* isolation, over-subscription, sharing, demand loading, simple linking.

**Working set.** The set of pages a process referenced in the last $\Delta$ time units. - *Interpretation:* the memory it needs to run without excessive faulting. - *vs.* **resident set**: the pages actually in RAM right now. - *vs.* **RSS**: the resident set size reported by `ps`/`top`.

**Thrashing.** The sum of all working sets exceeds physical memory, so every process faults constantly, evicting pages others need. - *Symptom:* CPU utilisation collapses while disk I/O saturates. - *Fix:* reduce the degree of multiprogramming (swap out or kill a process), or add memory.

**Working set model.** The OS tracks each process's working set and admits a new process only if enough frames remain for everyone. - *Implementation:* a reference-bit history and a timer.

**WSClock.** A practical working-set approximation: a circular list of pages with reference bits and last-use times; the hand evicts pages not referenced within $\Delta$.

**PFF (Page Fault Frequency).** A feedback scheme: if a process's fault rate is too high, give it more frames; if too low, take frames away.

**Page cache.** The kernel's cache of file contents in RAM, indexed by (inode, offset). - *Shared* by `read`/`write` and `mmap`. - *Why it dominates performance:* it turns repeated file access into memory access.

**Buffer cache.** Historically a separate cache of raw disk blocks; in modern Linux it is unified with the page cache.

**Dentry cache (dcache).** A cache of path-component $\rightarrow$ inode mappings, making path resolution fast. - *Also caches* **negative dentries** (proven-nonexistent names).

**Inode cache (icache).** A cache of in-memory inodes.

**Slab allocator.** A kernel allocator that keeps caches of pre-initialised objects of common sizes (inodes, `task_struct`, dentries) to avoid repeated construction. - *Successor:* SLUB.

**Buddy allocator.** The kernel's physical page allocator: free blocks are kept in power-of-two orders; allocation splits a larger block, freeing merges **buddies**. - *Consequence:* internal fragmentation and the need for **compaction** for huge pages.

**Memory reclaim.** Freeing pages under pressure: drop clean page-cache pages, write back dirty ones, swap out anonymous pages, shrink slab caches. - *Daemon:* `kswapd`.

**LRU lists (active / inactive).** Linux keeps two lists per memory cgroup; pages are promoted to active on a second reference and demoted on reclaim, approximating LRU without exact timestamps.

**Page aging.** Periodically clearing reference bits so that "recently used" decays over time.

**Anonymous page.** A page with no file backing (heap, stack, `MAP_ANONYMOUS`). - *vs.* **file-backed page**: backed by a file or block device, so it can be dropped and re-read.

**Swap-out / swap-in.** Writing an anonymous page to swap / reading it back.

**Zero page.** A shared read-only page of zeros used for untouched anonymous pages and BSS, so they cost no physical memory until written.

**Memory-mapped file.** See Part 3.

**Zero-copy.** Avoiding copies between kernel and user buffers. - *Techniques:* `sendfile`, `splice`, `vmsplice`, `mmap`, `MSG_ZEROCOPY`, `io_uring` registered buffers.

**DMA and the page cache.** A device can DMA directly into page-cache pages, so a disk read fills the cache without a CPU copy.

**fsync / fdatasync / sync.** `fsync(fd)` flushes the file's data *and* metadata to stable storage; `fdatasync` flushes data and only the metadata needed to retrieve it (skips `mtime`); `sync()` flushes everything system-wide. - *Why it matters:* `write()` returning only means the data is in the page cache.

**Writeback.** The kernel's asynchronous flushing of dirty pages. - *Tunables:* `dirty_ratio`, `dirty_background_ratio`, `dirty_expire_centisecs`.

**O_DIRECT.** Bypass the page cache for this file. - *Use:* databases that implement their own cache. - *Cost:* alignment requirements, no readahead, usually slower unless you know what you are doing.

**Memory pressure and the OOM killer.** See Part 8.

---

# Part 10 - File systems

## 10.1 Core objects

**File.** A named, persistent sequence of bytes with metadata. - *Unix philosophy:* "everything is a file" - devices, pipes, sockets and `/proc` entries are all reachable through the file API.

**Directory.** A file whose contents map names to inode numbers. - *Not* a container in the Unix model; it is a table.

**Path.** A sequence of names resolved component by component from the root (`/`) or the cwd. - *Absolute* vs. *relative*.

**Root / mount point.** The root is `/`; a mount point is a directory where another file system is grafted into the namespace.

**VFS (Virtual File System).** The kernel's abstraction layer providing one API over all file systems. Its four object types:
- **superblock** - one per mounted file system (block size, operations, flags).
- **inode** - one per file (metadata, operations).
- **dentry** - one per path component (name $\rightarrow$ inode, cached).
- **file** - one per open file description (offset, flags, operations).

**Inode.** The metadata record: type, mode/permissions, UID/GID, size, timestamps (`atime`, `mtime`, `ctime`, `crtime`), link count, block count, generation number, and the block map (direct/indirect pointers or extents). - *The name is not here.*

**Dentry.** A directory entry: name + inode number. In memory it also caches the resolved inode and parent/child links.

**Metadata.** Everything about a file except its data. - *Metadata-heavy workload:* creating many small files, `ls -l` on a huge directory, `find`.

**Data block.** The unit in which file contents are allocated (typically 4 KiB).

**Extent.** A descriptor for a contiguous run of blocks: (logical start, length, physical start). - *Advantage over block pointers:* one descriptor describes gigabytes, so metadata scales with *fragmentation*, not file size. - *E.g.* ext4, XFS, NTFS, btrfs, APFS.

**Indirect block.** A block full of pointers to data blocks. **Double indirect** points to blocks of pointers; **triple indirect** one level deeper. - *Used by:* ext2/ext3, FFS. - *Cost:* a large file needs several dependent reads to locate data.

**FAT (File Allocation Table).** A table with one entry per cluster forming a linked list of clusters per file; the directory entry stores the first cluster. - *Pro:* extremely simple, universally supported. - *Con:* no permissions, no atomic metadata, poor random access (follow the chain), 4 GiB file limit on FAT32, and the FAT itself is a single point of failure.

**NTFS.** A B+ tree file system built on the **MFT (Master File Table)**: every file is a record of **attributes**, each either **resident** (stored inside the record, for small values) or **non-resident** (a **runlist** of (VCN, LCN, length) triples pointing elsewhere). - *Features:* journaling (`$LogFile`), compression, encryption (EFS), **alternate data streams**, sparse files, quotas, ACLs, USN journal.

**MFT record.** A 1 KiB structure holding a file's attributes. - *Resident attribute:* value stored inline (fits in the remaining few hundred bytes). - *Non-resident:* only the runlist is inline.

**Runlist.** The list of extents for a non-resident attribute, mapping **VCN** (virtual cluster number, the file-relative offset) to **LCN** (logical cluster number, the volume-relative offset).

**ext2 / ext3 / ext4.** The Linux extended file systems. ext2: FFS-like with block groups, no journal. ext3: adds journaling. ext4: adds **extents**, **delayed allocation**, **mballoc** (multi-block allocator), **htree** directory indexing, 64-bit block numbers, nanosecond timestamps, `fallocate`, and online defragmentation.

**FFS (Fast File System).** The BSD file system that introduced **cylinder groups** (block groups): the disk is partitioned into groups, each with its own superblock copy, inode bitmap, block bitmap and inode-table slice. - *Goal:* **spatial locality** - keep a file's inode and data blocks in the same group, and keep a directory's files' inodes in the directory's group, so `ls` and sequential reads need few seeks. - *Also:* reserves a fraction of each group for future allocation, and spreads a very large file across groups once it exceeds a threshold.

**Block group / cylinder group.** The locality unit of FFS/ext.

**Bitmap.** A bit per block or per inode recording free/used. - *Why:* O(1)-ish allocation and free-space accounting.

**Orlov allocator.** ext's directory placement heuristic: new directories go to groups with few directories but many free blocks/inodes, spreading directories while keeping files near their parent.

**Delayed allocation (delalloc).** ext4 postpones block allocation until writeback, so the allocator sees the whole write and can place it as one contiguous extent. - *Risk:* a crash can lose more data than with immediate allocation (mitigated by `data=ordered`).

**mballoc.** ext4's multi-block allocator, which reserves contiguous runs.

**htree.** A B-tree-indexed directory format (ext3/4 `dir_index`) that makes lookup O(log n) instead of a linear scan.

**Journaling.** A **write-ahead log**: metadata (and optionally data) changes are written to a journal and committed with a checksum before being applied in place. After a crash the journal is replayed (redo) or discarded (undo), restoring consistency without a full scan. - *Modes (ext4):*
- `data=journal` - data and metadata both journaled. Safest, slowest (data written twice).
- `data=ordered` - only metadata journaled, but data blocks are written *before* the metadata that references them is committed. Default; prevents garbage in newly allocated files.
- `data=writeback` - only metadata journaled, no ordering. Fastest; a crash can expose stale data from a previously deleted file.

**Redo vs. undo logging.** Redo: replay committed operations forward. Undo: roll back uncommitted ones. Most file systems use redo.

**Checkpoint.** The point at which journaled changes have been applied in place and the journal space can be reused.

**fsck.** The consistency checker: verifies superblock, bitmaps, inode link counts, directory structure and block ownership; repairs what it can. - *Why journaling reduces it:* a journaled file system only needs a journal replay, not a full scan.

**Copy-on-write file system.** Never overwrites live data: a modification writes new blocks and updates the parent pointers, recursively to the root; the commit is a single atomic write of the root pointer. - *Properties:* crash consistency without a journal, cheap snapshots (a saved root pointer), checksums in parent nodes (a Merkle tree) making corruption detectable and repairable, no RAID write hole. - *Costs:* fragmentation, extra writes, deferred free. - *E.g.* ZFS, btrfs, WAFL (NetApp), APFS, ReFS.

**Snapshot.** A read-only point-in-time view, implemented as a saved root pointer (COW) or as a copy of the metadata (LVM). - *Use:* backup, rollback after a bad upgrade, ransomware recovery.

**Clone / reflink.** A writable snapshot of a single file (btrfs, XFS, APFS, ZFS).

**Checksum / Merkle tree.** Each block's checksum is stored in its parent, up to the root, so any corruption is detected on read and can be repaired from a replica. - *vs.* a per-block checksum stored separately: the tree also validates the metadata.

**Scrub.** A background pass that reads every block, verifies checksums, and repairs from redundancy.

**Log-structured file system (LFS).** All writes - data and metadata - are appended to a sequential log; the head is the only write point. - *Pro:* excellent write throughput, crash consistency by construction. - *Con:* garbage collection and cleaning are required. - *E.g.* LFS, NILFS2, F2FS (flash-oriented), and conceptually the journal itself.

**F2FS.** A flash-friendly file system designed around erase blocks and out-of-place updates.

## 10.2 Links and names

**Hard link.** A directory entry pointing to an existing inode. - *Properties:* shares data and metadata; increments `st_nlink`; all links are equal (no "original"); data is freed when the count reaches 0; cannot cross file systems; cannot be created for directories (would create cycles). - *Created by:* `link()` or `ln`.

**Symbolic link (symlink / soft link).** A separate file whose *content* is a path string. - *Properties:* own inode; can cross file systems; can point to directories; can dangle; resolved on every access; `lstat` shows the link, `stat` follows it. - *Size:* the length of the target path (e.g. `/tmp/myfolder` = 13 bytes). - *Fast symlink:* a target ≤ 60 bytes in ext4 is stored inline in the inode's `i_block` area, so no data block is allocated.

**Dangling / broken link.** A symlink whose target no longer exists.

**Link count (`st_nlink`).** The number of directory entries referring to an inode. - *Directory rule:* a live directory has at least **2** (`.` and its entry in the parent); with *n* subdirectories it has **2 + n** (each child's `..` adds one). The root is special: no parent entry, and `..` points to itself.

**`.` and `..`.** Self and parent entries. - *Why `..` is a hard link:* it is a real directory entry, which is why it affects the parent's link count.

**rename().** Atomically replaces the destination name. - *Why it matters:* the standard way to publish a file atomically (write to `tmp`, `fsync`, `rename`).

**Path resolution.** Component-by-component lookup starting at the root or cwd, following symlinks (with a limit, `ELOOP`), checking execute permission on each directory.

**Negative dentry.** A cached record that a name does *not* exist, avoiding repeated failed lookups.

## 10.3 Permissions and attributes

**Permission bits (mode).** Nine bits: read/write/execute for owner, group, other. - *Directories:* read = list names, write = create/delete entries, execute = traverse.

**umask.** A bit mask subtracted from the default creation mode (e.g. `022` turns `666` into `644`).

**setuid bit (SUID).** On an executable, run it with the **effective UID** of the file's owner. - *E.g.* `/usr/bin/passwd` is `-rwsr-xr-x root root`, so an ordinary user can write `/etc/shadow`. - *Risk:* the whole program runs as root, so any bug is a root compromise.

**setgid bit (SGID).** On an executable, run with the file's group; on a directory, new files inherit the directory's group (and subdirectories inherit SGID).

**sticky bit.** On a directory, only the file's owner (or root) may delete or rename it. - *E.g.* `/tmp` is `drwxrwxrwt`.

**ACL (Access Control List).** Per-file lists of (user/group, permissions) beyond the nine bits, with a mask. - *E.g.* POSIX ACLs via `setfacl`/`getfacl`.

**xattr (extended attribute).** Arbitrary name/value metadata attached to a file (`user.*`, `security.*`, `trusted.*`, `system.*`). - *Used by:* SELinux labels, capabilities, ACLs, btrfs subvolume info.

**Capability (Linux).** A fine-grained privilege split out of root (`CAP_NET_BIND_SERVICE`, `CAP_SYS_ADMIN`, `CAP_DAC_OVERRIDE`). - *Why:* lets a daemon bind port 80 without full root. - *Sets:* permitted, effective, inheritable, bounding, ambient.

**File locking.** `flock` (whole-file, advisory, inherited across fork) vs. `fcntl`/POSIX record locks (byte ranges, per-process, released on any close of the file). - *Advisory*: only works if everyone cooperates. *Mandatory*: enforced by the kernel (rare, requires mount options).

**Quota.** Per-user or per-group limits on blocks and inodes.

**Sparse file.** A file with holes: regions that read as zeros but occupy no blocks. - *Created by:* seeking past the end and writing, or `fallocate --punch-hole`. - *Reported by:* `st_size` (logical) vs. `st_blocks` (allocated).

**Hole.** An unallocated region inside a sparse file.

## 10.4 Durability and consistency

**Crash consistency.** The property that after a crash at any instant, the file system is in a state that satisfies its invariants (no dangling pointers, no double-allocated blocks, no lost committed data).

**Write ordering.** The file system must control the order in which writes reach the device (data before metadata, journal before home location). - *Enforced by:* barriers/flushes (`REQ_PREFLUSH`, `REQ_FUA`), `fsync`, and the journal's commit record.

**Torn write.** A write that is only partially applied because of a crash. - *Handled by:* checksums, journaling, or COW (where the torn block is not yet referenced).

**Atomic metadata update.** An update that either fully happens or does not happen. - *Techniques:* journaling, COW, a single-sector commit record, `rename`.

**fsync barrier.** `fsync` on a file guarantees its data is durable; `fsync` on the *directory* is additionally required to guarantee that a newly created name is durable.

**Unclean shutdown.** A shutdown without unmounting; the next mount must replay the journal or run fsck.

**Mount options.** `ro`, `rw`, `noatime`/`relatime`, `nodiratime`, `sync`, `dirsync`, `data=ordered`, `errors=remount-ro`, `noexec`, `nosuid`, `nodev`, `discard`. - *Security note:* `nosuid`/`noexec`/`nodev` on user-mountable media prevent privilege escalation.

**atime / mtime / ctime / crtime.** Last access, last data modification, last inode (metadata) change, creation (not universally available). - *`relatime`:* update `atime` only if it is older than `mtime` or more than a day old, to avoid a write on every read.

**stat / statx.** Syscalls returning the inode metadata: `st_ino`, `st_mode`, `st_nlink`, `st_uid`, `st_gid`, `st_size`, `st_blocks`, `st_atim`, `st_mtim`, `st_ctim`.

**File handle / generation number.** A persistent identifier for an inode used by NFS; the generation number detects inode reuse.

**Orphan list.** A list of inodes that were open when their last link was removed, so the space is freed when the last fd closes.

**Journal replay / recovery.** Re-executing committed journal transactions after a crash.

**Discard / TRIM.** Telling the storage device that blocks are free, so flash can garbage-collect them. - *`fstrim`* runs it in batch; the `discard` mount option does it online (often slower).

---

# Part 11 - Storage systems

## 11.1 Hard disks

**HDD (Hard Disk Drive).** Magnetic rotating storage: platters, a spindle, read/write heads on an actuator arm, tracks, sectors, cylinders.

**Platter / spindle / RPM.** The disk surface, the motor, and its rotation speed (5400, 7200, 10000, 15000 RPM).

**Track / cylinder / sector.** A concentric ring on a platter; the set of tracks at the same radius on all platters; the smallest addressable unit on a track.

**Seek time.** Time to move the head to the target track. - *Typical:* 3-10 ms. - *Dominates* random access.

**Rotational latency.** Time for the target sector to rotate under the head. - *Average:* half a revolution:
$$t_{\text{rot}} = \frac{60}{2 \cdot \text{RPM}}\ \text{seconds} = \frac{30000}{\text{RPM}}\ \text{ms}.$$
- *E.g.* 7200 RPM $\rightarrow$ 4.17 ms average.

**Transfer time.** Time to read the data once positioned: $\text{size} / \text{transfer rate}$.

**Access time.** Seek + rotational latency + transfer. - *Order of magnitude:* ~10 ms for a random 4 KiB read, versus ~100 ns for a DRAM access - a factor of $10^5$.

**IOPS.** I/O operations per second. - *HDD:* ~100-200 random IOPS. - *SSD:* tens of thousands to millions.

**Queue depth.** The number of outstanding requests a device can handle. - *HDD:* 16-32 (NCQ). - *NVMe:* up to 64 K queues × 64 K entries.

**NCQ (Native Command Queuing).** The drive reorders queued requests to minimise seek and rotation.

**SMR / CMR.** Shingled magnetic recording overlaps tracks for density but requires sequential writes and background reclamation; conventional recording does not.

**Disk scheduling algorithms.**
- **FCFS** - arrival order. Fair, but ignores seek optimisation.
- **SSTF (Shortest Seek Time First)** - nearest request first. Good throughput, but starves far-away requests.
- **SCAN (elevator)** - sweep back and forth across the disk serving requests in order. Fair, good throughput.
- **C-SCAN** - sweep in one direction only, returning to the start without serving. More uniform wait times.
- **LOOK / C-LOOK** - like SCAN/C-SCAN but reverse at the last pending request rather than at the physical end.
- **Deadline** - per-request deadlines with a sorted queue; prevents starvation.
- **CFQ / BFQ** - per-process queues with time slices (fairness for interactive workloads).
- **mq-deadline / kyber / none** - modern blk-mq schedulers; `none` is preferred for NVMe where the device's own parallelism dominates.

**Elevator algorithm.** The generic name for SCAN-style scheduling.

**Starvation in disk scheduling.** A request far from the current head position may never be served under SSTF. - *Fix:* aging or deadline scheduling.

## 11.2 Flash / SSD

**Flash / NAND.** Non-volatile storage where cells hold charge. - *Reads and writes* happen in **pages** (4-16 KiB); *erases* happen in **erase blocks** (hundreds of pages, 1-8 MiB).

**SLC / MLC / TLC / QLC.** 1/2/3/4 bits per cell. - *Trade-off:* more bits = cheaper and denser but slower and less enduring.

**P/E cycles.** Program/erase cycles a block survives (SLC ~100k, TLC ~1-3k, QLC ~300-1000).

**Out-of-place update.** A page cannot be overwritten until its whole block is erased, so a write goes to a fresh page and the old one is invalidated.

**FTL (Flash Translation Layer).** The controller firmware that maps logical block addresses to physical pages, maintains the mapping table, performs garbage collection and wear levelling, and hides all of this behind a normal block interface.

**Garbage collection (GC).** When free blocks run low, the FTL copies the still-valid pages out of a victim block, erases it, and returns it to the free pool. - *Cost:* extra writes and latency spikes.

**Write amplification (WA).** $\text{WA} = \dfrac{\text{bytes physically written}}{\text{bytes logically written}}$. - *Causes:* GC copying, metadata, alignment, small random writes. - *Consequence:* lower endurance and lower throughput. - *Mitigation:* over-provisioning, TRIM, larger I/O sizes, write ordering.

**Wear levelling.** Spreading erases evenly across blocks. - *Dynamic:* only moves cold data when needed. *Static:* also relocates cold data proactively.

**Over-provisioning (OP).** Spare capacity hidden from the host (typically 7-28 %) used for GC and wear levelling. - *Why:* more OP means lower WA and longer life.

**TRIM / discard.** The host tells the device which LBAs are free, so GC need not preserve them. - *Without TRIM:* the device thinks deleted data is live and copies it forever.

**SLC cache.** A portion of TLC/QLC flash used in SLC mode as a fast write buffer. - *Consequence:* sustained write performance collapses once the cache is exhausted.

**Endurance (TBW / DWPD).** Terabytes written over the warranty, or drive writes per day.

**Power-loss protection (PLP).** Capacitors that flush the controller's DRAM cache on power loss, so acknowledged writes are not lost.

**NVMe.** A protocol for SSDs over PCIe with deep parallel queues and low latency. - *vs.* **AHCI/SATA**: one queue of 32 commands, designed for rotating media.

## 11.3 RAID and redundancy

**RAID (Redundant Array of Independent Disks).** Combining multiple devices for performance, capacity and/or reliability.

**Striping.** Spreading consecutive blocks across devices so a large request is served in parallel. - *Benefit:* throughput scales with device count. - *Risk:* any device failure loses data (RAID 0).

**Mirroring.** Writing identical copies to two or more devices. - *Benefit:* survives failures, doubles read throughput. - *Cost:* halves usable capacity.

**Parity.** An XOR of the data blocks in a stripe, allowing reconstruction of one lost block. - *Cost:* every small write requires a read-modify-write of data and parity.

**RAID levels.**
- **RAID 0** - striping, no redundancy. Capacity $N$, performance $N\times$, zero fault tolerance.
- **RAID 1** - mirroring. Capacity $N/2$, survives 1 failure per mirror.
- **RAID 4** - block striping with a dedicated parity disk. The parity disk is a bottleneck.
- **RAID 5** - block striping with **distributed** parity. Capacity $N-1$, survives 1 failure.
- **RAID 6** - two independent parity blocks. Capacity $N-2$, survives 2 failures.
- **RAID 10** - mirror then stripe. Capacity $N/2$, excellent performance and rebuild speed.
- **RAID 50/60** - stripes of RAID 5/6 groups.

**Degraded mode.** Running with a failed device, reconstructing reads from parity. - *Danger:* a second failure during rebuild loses data, and rebuilds are slow and I/O-heavy.

**Rebuild.** Reconstructing a replacement device from parity/mirror. - *Risk window:* hours to days of reduced redundancy.

**Write hole.** An interrupted partial-stripe update leaves parity inconsistent with data; a later device failure then produces silent corruption. - *Fixes:* battery/flash-backed write cache, journaling the stripe, or COW file systems (which never overwrite a stripe in place).

**Scrubbing.** Periodically reading all blocks and verifying/repairing parity or checksums, to catch latent corruption before a rebuild needs it.

**Bit rot.** Silent corruption of stored data over time. - *Detected by:* checksums (ZFS, btrfs), not by RAID parity alone.

**Erasure coding.** Generalisation of RAID parity (Reed-Solomon, e.g. 10+4) used in distributed storage; tolerates more failures with less overhead than mirroring.

**Hot spare.** An idle device automatically used to replace a failed one.

**RAID is not backup.** RAID protects against device failure, not against deletion, corruption, ransomware or site loss. - *Backup rule:* 3 copies, 2 media, 1 off-site.

**RPO / RTO.** Recovery point objective (how much data you may lose) and recovery time objective (how fast you must be back).

**LVM / device mapper.** A block-layer abstraction that creates logical volumes on top of physical volumes, supporting snapshots, thin provisioning, striping and mirroring.

**Thin provisioning.** Presenting more logical capacity than physical, allocating on write. - *Risk:* running out of physical space.

**Deduplication.** Storing one copy of identical blocks. - *Cost:* hashing CPU and RAM for the index.

**Compression.** Reducing stored size (inline in ZFS/btrfs, or at the block layer).

**Tiering / HSM.** Moving hot data to fast media and cold data to slow media.

**SAN / NAS / DAS.** Block storage over a network (iSCSI, Fibre Channel), file storage over a network (NFS, SMB), and directly attached storage.

**Object storage.** Flat namespace of objects with metadata, accessed over HTTP (S3); no random writes, no POSIX semantics.

---

# Part 12 - Security

## 12.1 Vocabulary

**Security vs. safety vs. reliability.** Security defends against an *adversary*; safety against *accidents*; reliability against *random failure*. A system can be reliable and insecure.

**CIA triad.** **Confidentiality** (only authorised parties read), **Integrity** (only authorised parties modify), **Availability** (authorised parties can access when needed).

**Threat / threat model.** A threat is a potential cause of harm; a threat model is the explicit statement of what you defend against (who the attacker is, what capabilities they have, what is out of scope). - *Why it matters:* without one, "secure" is meaningless.

**Adversary / attacker.** The entity the threat model assumes.

**Attack surface.** The set of interfaces through which an attacker can interact with the system: syscalls, network ports, file parsers, ioctls, environment variables, IPC endpoints.

**Vulnerability.** A weakness that can be exploited.

**Exploit.** Code or a technique that turns a vulnerability into an effect.

**Payload.** What the exploit does once it has control (shellcode, a ROP chain, a data exfiltration routine).

**CVE / CVSS.** A public identifier for a vulnerability / a severity score (0-10).

**Zero-day.** A vulnerability with no available patch and no public disclosure.

**Privilege escalation.** Gaining higher privileges than granted (vertical: user $\rightarrow$ root; horizontal: user A $\rightarrow$ user B).

**Persistence.** Mechanisms that survive reboot (cron job, systemd unit, kernel module, `.bashrc`).

**Lateral movement.** Moving from one compromised host to others.

**C2 (command and control).** The channel an attacker uses to control compromised hosts.

**Malware types.** **Virus** (attaches to a host file, needs execution), **worm** (self-propagating over the network), **trojan** (disguised as legitimate), **rootkit** (hides its presence, often in the kernel), **backdoor**, **ransomware** (encrypts and demands payment), **spyware**, **adware**, **logic bomb** (triggers on a condition), **botnet** agent, **keylogger**.

**DoS / DDoS.** Denial of service by exhausting a resource (bandwidth, connections, CPU, memory, file descriptors). - *E.g.* SYN flood (half-open connections fill the backlog), amplification (small request, huge response), fork bomb (`:(){ :|:& };:`).

**Phishing / social engineering.** Attacking the human rather than the machine.

**Supply chain attack.** Compromising a dependency, build system or update channel.

## 12.2 Authentication

**Identification vs. authentication vs. authorisation vs. accounting (AAA).** Who you claim to be; proving it; what you may do; recording what you did.

**Factor.** Something you know (password), have (token, key), are (biometrics), or where you are (location). - **MFA** requires two or more *different* factors.

**Password hashing.** Store $H(\text{salt} \| \text{password})$, never the password. - *Why a slow KDF:* to make offline brute force expensive.

**Salt.** A unique random value per password (typically 16 bytes), stored alongside the hash. - *Defeats:* rainbow tables (precomputed hash→password) and equality detection (two users with the same password get different hashes). - *Does not defeat:* targeted brute force of one account.

**Pepper.** A secret key stored outside the database, mixed into the hash. - *Defeats:* offline attack with only the stolen database.

**KDF (Key Derivation Function).** A deliberately slow, memory-hard hash: **PBKDF2** (iterated HMAC), **bcrypt** (Blowfish-based, cost factor), **scrypt** (memory-hard), **Argon2** (memory-hard, side-channel resistant, the current recommendation).

**Rainbow table.** A precomputed table of hash chains. - *Defeated by* salting.

**Dictionary attack / brute force / credential stuffing / password spraying.** Guessing from a wordlist; exhaustive search; replaying leaked username/password pairs; trying one common password against many accounts.

**Online vs. offline attack.** Online: against a live service, rate-limited and detectable. Offline: against a stolen hash database, limited only by hardware.

**Timing attack.** Inferring secrets from response-time differences. - *Defence:* constant-time comparison.

**TOTP / HOTP.** Time-based / counter-based one-time passwords (RFC 6238/4226), the basis of authenticator apps.

**FIDO2 / WebAuthn.** Public-key authentication with a hardware authenticator; phishing-resistant because the key is bound to the origin.

**Session / cookie / token.** Server-side state identified by a client-held value. - *Attacks:* session fixation, session hijacking, CSRF, XSS stealing cookies.

**PAM (Pluggable Authentication Modules).** Linux's modular authentication stack (`/etc/pam.d/*`). - *Security note:* a misconfigured PAM stack is a root hole.

**/etc/passwd, /etc/shadow, /etc/group.** The user database (world-readable, no hashes), the shadow password file (root-only, contains hashes and ageing), and the group database.

**UID / GID / EUID / EGID / SUID / SGID.** Real, effective and saved user/group IDs. - *Effective* determines permission checks; *saved* allows dropping and regaining privileges.

**setuid / setgid.** See Part 10. - *The classic privilege mechanism and the classic vulnerability source.*

## 12.3 Authorisation

**Access control matrix.** A conceptual matrix of subjects × objects × rights. - *Sparse in practice*, so implemented as either rows (capabilities) or columns (ACLs).

**ACL (Access Control List).** Per-object list of who may do what. - *Pro:* easy to answer "who can access this file?" - *Con:* hard to answer "what can this user access?" and hard to revoke globally.

**Capability (security).** An unforgeable token granting specific rights to a specific object. - *Pro:* easy to delegate and revoke per token; natural for least privilege. - *Con:* hard to enumerate all holders. - *E.g.* file descriptors are capabilities; seL4 capabilities; Linux `CAP_*` are a different (coarse) notion.

**DAC (Discretionary Access Control).** The object's owner decides who gets access (Unix permissions, ACLs). - *Weakness:* a trojan running as the owner inherits the owner's authority.

**MAC (Mandatory Access Control).** A system-wide policy the owner cannot override (SELinux, AppArmor, Smack, TOMOYO). - *E.g.* SELinux labels every process and file with a type and enforces a policy matrix.

**RBAC (Role-Based Access Control).** Permissions are assigned to roles, and users to roles. - *E.g.* `admin`, `developer`, `auditor`.

**ABAC (Attribute-Based Access Control).** Decisions from attributes (department, clearance, time, location).

**Bell-LaPadula.** Confidentiality model: **no read up** (a low-clearance subject cannot read high-classification data) and **no write down** (cannot leak high data to a low object).

**Biba.** Integrity model, the mirror image: **no read down** and **no write up**.

**Clark-Wilson.** Integrity via well-formed transactions and separation of duty (commercial model).

**Multi-level security (MLS).** Classification labels on objects, clearances on subjects, enforced by MAC.

**Least privilege.** Every component gets only the rights it needs, for only as long as it needs them.

**Separation of duties.** No single entity can complete a sensitive operation alone.

**Defence in depth.** Multiple independent layers, so one failure is not fatal.

**Fail-safe defaults.** Deny by default; grant explicitly.

**Complete mediation.** Every access is checked, every time - no caching of decisions that could become stale.

**Open design.** Security must not depend on the secrecy of the design, only on the secrecy of keys.

**Economy of mechanism.** Keep the security-critical code small and simple.

**Least common mechanism.** Minimise shared state between users, since shared mechanisms are shared attack surface.

**Psychological acceptability.** Security that is usable will actually be used.

**Reference monitor / security kernel.** The component that enforces complete mediation, is tamper-proof, and is small enough to verify.

**Trusted path.** A channel the user can trust is not being spoofed (e.g. Ctrl-Alt-Del on Windows, the secure attention key).

**Covert channel.** A communication path not intended for communication (timing, cache state, disk usage). - *vs.* **side channel**: leakage of secrets through observable behaviour (timing, power, cache, electromagnetic).

## 12.4 Software vulnerabilities

**Buffer overflow.** Writing past the end of a buffer. - *Stack overflow variant:* overwrites the saved frame pointer and **return address**, letting the attacker redirect execution to shellcode or a ROP chain. - *Heap variant:* corrupts allocator metadata or adjacent objects.

**gets().** Reads a line into a buffer with no bound. - *Why it is unfixable:* it has no length parameter, so it cannot be made safe. Removed in C11. - *Safe alternative:* `fgets(buf, sizeof buf, stdin)` (keeps the newline, truncates safely) or `getline` (allocates).

**Off-by-one.** A loop or index that writes one element past the end (`<=` instead of `<`).

**Integer overflow / underflow.** Arithmetic wraps, producing a small value that passes a size check and then drives a huge allocation or copy.

**Format string vulnerability.** Passing user input as the format string to `printf`, letting `%n` write to memory and `%s` read it. - *Fix:* always `printf("%s", user_input)`.

**Use-after-free (UAF).** Using memory after it has been freed; the attacker reallocates it with controlled contents.

**Double free.** Freeing the same pointer twice, corrupting the allocator's free list.

**Uninitialised memory.** Reading memory that was never written, leaking stale data (kernel info-leak) or producing undefined behaviour.

**NULL pointer dereference.** Usually a crash (DoS); in kernel context it can be exploitable if the null page is mappable.

**Path traversal.** `../../etc/shadow` escaping an intended directory. - *Fix:* canonicalise and validate, or use `openat` with a directory fd.

**Command injection.** Passing untrusted data to a shell. - *Fix:* never build shell strings; use `execve` with an argv array.

**TOCTOU (Time-of-check to time-of-use).** The state is checked, then used later, and the attacker changes it in between (e.g. replacing a file with a symlink). - *Fix:* make check and use atomic - open once and operate on the fd (`openat` + `O_NOFOLLOW` + `fstat`), or use `O_EXCL` for creation.

**Symlink attack.** A privileged program follows an attacker-planted symlink and writes to a sensitive file.

**Confused deputy.** A privileged program is tricked into using its authority on the attacker's behalf (e.g. a setuid program that writes to a user-specified path).

**Race condition (security).** Any check-then-act window in privileged code.

**Stack canary.** A random value placed between the locals and the saved return address; checked before returning. - *Defeats:* naive stack smashing. - *Bypassed by:* leaking the canary, or overwriting something other than the return address.

**NX / DEP / W^X.** Pages cannot be simultaneously writable and executable, so injected shellcode cannot run.

**ASLR / PIE / KASLR.** Randomised layout, so addresses are unpredictable.

**RELRO.** Makes the GOT read-only after relocation, defeating GOT overwrite.

**CFI (Control-Flow Integrity).** Validates indirect call/jump targets against a computed set.

**Shadow stack (CET).** A second, protected copy of return addresses, so overwriting the real stack does not help.

**ROP (Return-Oriented Programming).** Chaining existing code fragments ending in `ret` to build arbitrary computation without injecting code. - *Defeats:* NX. - *Defeated by:* ASLR, CFI, shadow stacks.

**ret2libc.** Returning into an existing library function (e.g. `system`) instead of injected code.

**NOP sled.** A long run of no-ops before the payload, so an imprecise jump still lands in the payload.

**Shellcode.** Position-independent machine code that spawns a shell or performs another action.

**Spectre / Meltdown.** Microarchitectural side-channel attacks that leak memory through speculative execution. - *Mitigations:* KPTI, retpoline, microcode, `IBRS`/`IBPB`, disabling SMT.

**Rowhammer.** Repeatedly accessing DRAM rows to flip bits in adjacent rows.

**DMA attack.** A malicious device DMAs over kernel memory. - *Defence:* IOMMU.

**Cold boot attack.** Reading DRAM contents after a reset because they persist for seconds.

## 12.5 Cryptography (as used by an OS)

**Symmetric encryption.** One shared key for encrypt and decrypt (AES, ChaCha20). - *Pro:* fast. - *Con:* key distribution.

**Asymmetric encryption.** A public key encrypts, a private key decrypts (RSA, ECC). - *Pro:* solves key distribution. - *Con:* slow; used mainly for key exchange and signatures.

**Block cipher / stream cipher.** Fixed-block permutation (AES, 128-bit blocks) vs. a keystream XORed with the data (ChaCha20).

**Mode of operation.** How to encrypt more than one block: **ECB** (insecure - identical blocks encrypt identically), **CBC** (chained, needs a random IV), **CTR** (counter, parallelisable), **GCM** (CTR + authentication, an **AEAD**).

**IV / nonce.** A value that must never repeat for a given key. - *Reuse in CTR/GCM is catastrophic:* it leaks the XOR of plaintexts and breaks authentication.

**Hash function.** A one-way fixed-size digest (SHA-256, SHA-3, BLAKE2/3). - *Properties:* preimage resistance, second-preimage resistance, collision resistance.

**MAC / HMAC.** A keyed hash proving integrity and authenticity between parties sharing a key.

**Digital signature.** A hash encrypted with a private key, verifiable with the public key; provides integrity, authenticity and **non-repudiation**.

**AEAD.** Authenticated encryption with associated data (AES-GCM, ChaCha20-Poly1305): confidentiality plus integrity in one primitive.

**Key exchange (DH / ECDH).** Two parties derive a shared secret over a public channel. - **Forward secrecy**: ephemeral keys per session, so compromising the long-term key does not decrypt past sessions.

**MITM (man in the middle).** An attacker positioned between two parties. - *Defeated by:* authenticating the key exchange (certificates, pinning).

**PKI / CA / X.509 / chain of trust.** A hierarchy of certificates signed by certificate authorities, rooted in a trust store.

**Revocation (CRL / OCSP).** Withdrawing a certificate before expiry.

**TLS handshake.** Negotiate version and ciphers, exchange ephemeral keys, authenticate the server (and optionally the client) with a certificate, then switch to symmetric AEAD.

**Encryption at rest.** Full-disk or per-file encryption (LUKS, BitLocker, FileVault, ZFS native). - *Protects against:* stolen media. - *Does not protect against:* a compromised running system.

**Secure Boot / measured boot / TPM.** Firmware verifies signatures of each boot stage / records hashes into a TPM PCR / provides sealed storage and remote attestation.

**Sandboxing.** Confining a process: `seccomp-bpf` (syscall filtering), namespaces, cgroups, `chroot`/`pivot_root`, SELinux/AppArmor profiles, `pledge`/`unveil` on OpenBSD.

**seccomp.** A per-process BPF filter that kills or traps forbidden syscalls. - *E.g.* Chrome's renderer can call only a few dozen syscalls.

**chroot / jail.** Changing the process's root directory. - *Not a security boundary on its own:* a root process can escape it; needs namespaces + capabilities dropped.

**Container escape.** Breaking out of a container to the host, usually via a kernel vulnerability, a privileged container, or a mounted host path.

---

# Part 13 - Master table of confusable pairs

| Pair | The distinction in one line |
|---|---|
| Process vs. thread | Process = address space + resources; thread = execution context inside it |
| Program vs. process | Program = file on disk; process = that program executing with state |
| Kernel vs. OS vs. shell | Kernel = privileged core; OS = kernel + system software; shell = a user program |
| Trap vs. interrupt vs. exception | Trap = deliberate sync; interrupt = async hardware; exception = sync fault |
| Fault vs. trap (CPU sense) | Fault restarts the instruction; trap reports after it |
| Mode switch vs. context switch | Mode switch changes privilege; context switch changes thread |
| fork vs. exec vs. clone | fork copies; exec replaces; clone parameterises what is shared |
| Zombie vs. orphan | Zombie = dead, unreaped; orphan = alive, parent dead |
| fd vs. OFD vs. inode | fd = index; OFD = offset + flags; inode = file metadata |
| Pipe vs. FIFO vs. socket | Pipe = related processes, one-way; FIFO = named pipe; socket = bidirectional, possibly networked |
| Shared memory vs. message passing | Shared memory = zero copy, no sync; message passing = copy, sync built in |
| Mutex vs. binary semaphore | Mutex has ownership; semaphore does not |
| Semaphore vs. condition variable | Semaphore counts resources; CV waits for a predicate |
| Spinlock vs. blocking lock | Spin = burn CPU, low latency; block = sleep, no waste |
| Mesa vs. Hoare | Mesa: signal is a hint, re-check; Hoare: signalled thread runs now |
| Deadlock vs. starvation vs. livelock | Cycle and no progress / no cycle, some progress / running but no progress |
| Prevention vs. avoidance vs. detection | Remove a condition / refuse unsafe requests / find it afterwards |
| Safe vs. unsafe state | Safe = some completion order exists; unsafe = may deadlock |
| Response vs. turnaround time | First CPU / completion |
| SJF vs. STCF | Non-preemptive shortest total / preemptive shortest remaining |
| MLFQ vs. RR | MLFQ adapts priority by behaviour; RR is fixed-quantum fair |
| Paging vs. segmentation | Fixed pages, internal frag / variable segments, external frag |
| Page vs. frame vs. block vs. sector | Virtual unit / physical unit / FS allocation unit / device unit |
| Internal vs. external fragmentation | Waste inside an allocation / free space between allocations |
| TLB vs. page cache | Translation cache / file-content cache |
| Page cache vs. buffer cache | File pages / raw blocks (unified in modern Linux) |
| Demand paging vs. prepaging | Load on fault / load ahead of time |
| Minor vs. major page fault | In memory, unmapped / must read from disk |
| COW vs. shadow paging | Share until write / keep two full copies |
| Write-through vs. write-back | Write both levels / write cache, mark dirty |
| Belady's anomaly vs. stack algorithm | FIFO can get worse with more frames; stack algorithms cannot |
| Working set vs. resident set | Pages needed / pages present |
| Thrashing vs. swapping | Pathological faulting / the mechanism of moving pages out |
| Hard link vs. symlink | Points to an inode / points to a path |
| Inode vs. dentry | Metadata record / name→inode mapping |
| Journaling vs. COW | Log then apply in place / never overwrite, switch the root |
| FAT vs. FFS vs. extents | Chain of clusters / block pointers / contiguous runs |
| Resident vs. non-resident attribute | Value inline in the MFT record / runlist pointing elsewhere |
| Seek vs. rotational latency | Move the head / wait for the sector |
| RAID 5 vs. RAID 6 | One parity block / two |
| RAID vs. backup | Availability against device failure / recovery against any loss |
| Write amplification vs. over-provisioning | Extra physical writes / spare capacity that reduces them |
| Authentication vs. authorisation | Who you are / what you may do |
| DAC vs. MAC | Owner decides / policy decides |
| ACL vs. capability | Object lists subjects / subject holds tokens |
| Salt vs. pepper | Public unique per-hash value / secret global key |
| Hash vs. MAC vs. signature | Integrity only / integrity + shared-key authenticity / + non-repudiation |
| Symmetric vs. asymmetric | One key, fast / key pair, slow, solves distribution |
| Vulnerability vs. exploit vs. payload | Weakness / technique / what it does |
| Buffer overflow vs. stack overflow | Write past a buffer / exhaust the stack |
| TOCTOU vs. race condition | A specific security-relevant race between check and use |
| ASLR vs. PIE | Randomising layout / making the binary relocatable so it can be randomised |
| NX vs. canary vs. CFI | No executable data / detect return-address overwrite / validate indirect targets |
| Concurrency vs. parallelism | Logically simultaneous / physically simultaneous |
| Amdahl vs. Gustafson | Fixed problem size / fixed time, growing problem |
| Strong vs. weak scaling | Fixed problem, more CPUs / growing problem, more CPUs |
| Latency vs. throughput vs. bandwidth | Time per operation / operations per time / bytes per time |
| Cache hit vs. TLB hit | Data found / translation found |

---

# Part 14 - Formulas and calculations

**Address translation.**
- Offset bits $= \log_2(\text{page size})$.
- Number of virtual pages $= 2^{\text{VA bits} - \text{offset bits}}$.
- Number of frames $= 2^{\text{PA bits} - \text{offset bits}}$.
- Single-level page table size $= (\text{number of virtual pages}) \times (\text{PTE size})$.
- Multi-level: each level's table has $2^{\text{index bits}}$ entries; only used tables are allocated.
- TLB reach $= \text{entries} \times \text{page size}$.

**Caching.**
- $\text{AMAT} = t_{\text{hit}} + \text{miss rate} \times t_{\text{miss penalty}}$.
- Address split: $\text{offset} = \log_2(\text{line size})$, $\text{index} = \log_2(\text{number of sets})$, tag = the rest.
- Number of sets $= \dfrac{\text{cache size}}{\text{line size} \times \text{associativity}}$.

**Disk.**
- Average rotational latency $= \dfrac{60}{2 \cdot \text{RPM}}$ s $= \dfrac{30000}{\text{RPM}}$ ms.
- Access time $=$ seek $+$ rotational latency $+$ transfer.
- Transfer time $= \dfrac{\text{bytes}}{\text{transfer rate}}$.

**Scheduling.**
- Turnaround $=$ completion $-$ arrival.
- Waiting $=$ turnaround $-$ burst.
- Response $=$ first run $-$ arrival.
- RR: number of context switches $\approx \lceil \text{burst}/q \rceil$ per job.

**Parallelism.**
- Amdahl: $S(N) = \dfrac{1}{(1-p) + p/N}$.
- Gustafson: $S(N) = (1-p) + pN$.
- Efficiency: $E = S/N$.

**Real-time.**
- Utilisation $U = \sum_i C_i / T_i$.
- RM bound: $U \le n(2^{1/n} - 1) \to \ln 2 \approx 0.693$.
- EDF bound: $U \le 1$.

**File systems.**
- Directory link count $= 2 + (\text{number of subdirectories})$.
- FAT metadata for a file $= (\text{number of clusters}) \times (\text{FAT entry size})$.
- FFS metadata $= (\text{number of blocks}) \times (\text{pointer size})$, plus indirect blocks.
- Extent metadata $= (\text{number of extents}) \times (\text{descriptor size})$.
- Internal fragmentation $\approx$ half a block per file on average.

**RAID.**
- RAID 0: capacity $N$, survives 0.
- RAID 1: capacity $N/2$, survives 1 per mirror.
- RAID 5: capacity $N-1$, survives 1.
- RAID 6: capacity $N-2$, survives 2.

**Storage.**
- Write amplification $= \dfrac{\text{physical bytes written}}{\text{logical bytes written}}$.

---

# Part 15 - Numbers worth memorising

| Quantity | Typical value |
|---|---|
| Page size | 4 KiB (2 MiB / 1 GiB huge pages) |
| Cache line | 64 B |
| PTE size | 4 B (32-bit) / 8 B (x86-64) |
| x86-64 paging levels | 4 (48-bit VA), 5 (57-bit) |
| TLB entries | 32-2048 |
| L1 / L2 / L3 latency | ~4 / ~12 / ~40 cycles |
| DRAM latency | ~200-300 cycles (~80-100 ns) |
| Syscall cost | ~0.5-2 µs |
| Context switch | ~1-5 µs (direct), much more with cold caches |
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

---

# Part 16 - One-page mental model

1. **The kernel is a resource multiplexer and an isolation enforcer.** Everything else follows.
2. **Isolation requires hardware:** privilege levels, an MMU, and a trap mechanism. Without them there is no OS, only a library.
3. **Every abstraction has a cost:** a syscall is a mode switch, a thread is a stack, a page table is memory, a lock is a cache line.
4. **Concurrency is about interleavings.** If two threads can touch the same byte and one writes, you need a protocol.
5. **Every synchronisation primitive is a trade:** spin vs. block, coarse vs. fine, optimistic vs. pessimistic, lock vs. lock-free.
6. **Deadlock is a cycle.** Break a Coffman condition, or order your locks.
7. **Scheduling is a policy choice under conflicting metrics.** There is no optimal scheduler, only one tuned for a workload.
8. **Virtual memory is indirection.** Indirection gives isolation, sharing, laziness and over-subscription - and costs a TLB.
9. **Caches work because of locality.** Every cache question reduces to: what is the working set, and what is the replacement policy?
10. **File systems trade performance against crash consistency.** Journaling and COW are the two answers; both cost writes.
11. **Storage is hierarchical and failure-prone.** Seek dominates HDD, erase blocks dominate flash, parity dominates RAID.
12. **Security is about the TCB and the attack surface.** Shrink the first, validate at the second, and never trust input.

---

I can't write files in this mode. Switch to Agent mode and say "save this as `terms.md`" and I'll create it in `Eksamen øving`.