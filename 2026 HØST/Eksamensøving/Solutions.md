# IDATT2202 - Solutions

**How to use this key.** Each part has two things: **Answer** (the factually correct response) and **Marking criteria** (what actually earns marks on the exam). The latter is often more important than the former, because the exam rewards *justification* and *precision*, not just the conclusion.

**On marking.** Multiple-choice questions are worth 2 marks and there is no penalty for a wrong answer. Short-answer questions earn marks for correct reasoning even if the last detail differs. Arithmetic questions earn marks for the setup and intermediate working, not just the final number. Code questions earn marks for correct system calls and correct structure; pseudocode is accepted.

**Three things that always earn marks on IDATT2202:**
1. Naming the concept with the correct English term, and then explaining it.
2. Distinguishing the things that get confused (interrupt vs trap, mutex vs semaphore, page vs frame).
3. Saying *why*, not just *what*.

---

## PART 1 - Foundations

### 1.1 What an operating system is (`g1`)

**Answer**
1. **Abstraction:** the OS provides simpler models of the hardware - a file instead of disk sectors, a process instead of a CPU. **Multiplexing:** one physical resource is shared between many users, in time (CPU) or space (RAM). **Isolation:** a fault or malice in one program must not be able to affect others.
2. Multiplexing. The printer is a shared resource that must be serialised.
3. They pull in opposite directions because abstraction hides information that multiplexing needs. Example: the file abstraction hides block placement, but the disk scheduler needs exactly that block placement to reorder requests efficiently. Another example: a process sees a large contiguous address space (abstraction), but the kernel must multiplex it over physical frames (multiplexing), and that is precisely why we need page faults and a TLB.

**Marking criteria:** All three tasks must be named. Marks for using the word "illusion" about abstraction. Full marks require a concrete example, not just a restatement of the definition.

### 1.2 Abstraction (`g2`)

**Answer**
1. An abstraction is a simplified model that shows only what is relevant to the user. It always hides something, because that is exactly what makes it simple.
2. File (hides sectors, blocks and allocation), process (hides CPU registers and context switches), virtual memory (hides physical frames and page tables).
3. The advantage is that the application becomes portable and simple. What it loses is control over performance and placement - which is why `O_DIRECT`, `mmap` and `posix_fadvise` exist as escape hatches in the abstraction.

**Marking criteria:** Marks for saying abstraction = simplification + hiding. Full marks require mentioning that hiding has a cost.

### 1.3 Multiplexing (`g3`)

**Answer**
1. **In time:** the same resource is used by several, but only one at a time (CPU). **In space:** the resource is divided into physical pieces (RAM).
2. (a) time, (b) space, (c) space (the queue is shared, but each packet has its own slot).
3. Because multiplexing in time requires that whoever holds the resource can be *forced* to give it up. Without preemption one process could hold the CPU forever. Multiplexing in space requires no interruption, only an allocation.

**Marking criteria:** The point is the link between time and preemption. Just saying "time = CPU, space = memory" earns half marks.

### 1.4 Isolation (`g4`)

**Answer**
1. That one process cannot read or write another process's memory, and cannot use privileged instructions.
2. Isolated: the process gets a segmentation fault or page fault, and only it dies. Not isolated: it corrupts its neighbour's data or crashes the whole system.
3. Two costs: (a) every system call must cross the protection boundary, which costs two mode transfers; (b) IPC must copy data between address spaces instead of sharing a pointer. We pay them because the alternative - one buggy program taking down the whole machine - is unacceptable.

**Marking criteria:** Marks for "a fault must not spread". Full marks require naming a concrete cost.

### 1.5 Virtualisation (`g5`)

**Answer**
1. Virtualisation gives the illusion of a resource that does not exist physically, or that exists in smaller numbers. Multiplexing is the *mechanism* that shares the resource; virtualisation is the *illusion* the user sees.
2. Memory is virtualised: the process sees 4 GB contiguous, but the physical frames are scattered and shared.
3. Because the process does not merely get a share of the machine - it gets a *machine of its own*, with its own address space, its own registers and its own CPU time, without knowing it is shared.

**Marking criteria:** The distinction between multiplexing (mechanism) and virtualisation (illusion) is what earns full marks.

### 1.6 Policy and mechanism (`g6`)

**Answer**
1. **Policy:** which thread should be chosen (for example "shortest job first"). **Mechanism:** how the switch is actually performed (save registers, switch stack, jump to the new PC).
2. The mechanism is the context switch and the queue of ready threads. The policy is the comparison function that picks the next thread.
3. Because you can change the policy without rewriting the mechanism. If they are fused, you must modify the kernel to change scheduling - which is exactly what `sched_setscheduler` and pluggable scheduler modules in Linux avoid.

**Marking criteria:** Marks for the definitions. Full marks require an example of what goes wrong when they are mixed.

### 1.7 Reliability and availability (`g7`)

**Answer**
1. MTTF = mean time between failures. MTTR = mean time from failure to repair. Availability $A = \dfrac{\text{MTTF}}{\text{MTTF} + \text{MTTR}}$.
2. $A = \dfrac{1000}{1010} = 0.9901$, that is **99.01 %**.
3. **Reducing MTTR by 10 % gives the better effect.** Working:
   - Increase MTTF 10 %: $A = \frac{1100}{1110} = 0.99099$, unavailability $0.00901$.
   - Reduce MTTR 10 %: $A = \frac{1000}{1009} = 0.99108$, unavailability $0.00892$.
   
   The reason is that unavailability is $\frac{\text{MTTR}}{\text{MTTF}+\text{MTTR}} \approx \frac{\text{MTTR}}{\text{MTTF}}$ when MTTR is small. A relative change in MTTR therefore acts more strongly than the same relative change in MTTF, because MTTF sits in the denominator together with MTTR.

**Marking criteria:** The formula must be correct. Marks for computing both cases. Full marks require justifying with the unavailability fraction, not just comparing the numbers.

### 1.8 OS structures (`g8`)

**Answer**
1. **Monolithic:** all kernel functionality in one address in kernel mode. **Microkernel:** a minimal kernel (IPC, scheduling, memory) and the rest as user processes. **Hybrid:** microkernel structure with performance-critical parts moved back into the kernel (Windows NT, macOS).
2. The microkernel.
3. Because every service moved out must be called via IPC instead of a function call. IPC costs two mode transfers and a copy, while a function call costs a jump. Many such calls give large overhead.

**Marking criteria:** Marks for the three definitions. Full marks require explaining *why* the microkernel is slower with reference to IPC cost.

### 1.9 The kernel (`g9`)

**Answer**
1. The kernel is the part that runs in privileged mode with full hardware access. The code can execute privileged instructions and reach all physical addresses.
2. In the kernel: scheduling, memory management, interrupt handling. Outside: file system services, network protocols, the window system.
3. Because all code in the kernel is part of the TCB. A bug there is a bug in the whole system, and a vulnerability there gives full control of the machine.

**Marking criteria:** Marks for "privileged mode". Full marks require the link to the TCB.

### 1.10 Hardware concepts (`g10`)

**Answer**
1. Register (bytes, under 1 ns), L1 (32-64 KB, about 1 ns), L2 (256 KB-1 MB, about 4 ns), L3 (8-32 MB, about 15 ns), RAM (GB, about 100 ns), SSD (TB, about 100 µs), disk (TB, about 10 ms). Size and latency increase going down, cost per byte falls.
2. Because "the cache" is a hierarchy with three levels that have wildly different latency. L1 and L3 differ by a factor of 15.
3. Because it is physically impossible to build large memory that is as fast as registers - it would require every cell to have its own logic and its own wire. The hierarchy is a compromise that exploits locality.

**Marking criteria:** Marks for the right order of magnitude. Full marks require mentioning locality as the reason the hierarchy works.

### 1.11 ISA and privileged instructions (`g11`)

**Answer**
1. The ISA is the contract between hardware and software: instruction set, registers, addressing modes, privilege levels and memory model. The microarchitecture is *how* the ISA is implemented (pipeline depth, cache size, out-of-order).
2. Four examples: (a) I/O instructions (`in`/`out`) - otherwise a program could read others' data from disk; (b) `hlt` - otherwise a program could stop the CPU; (c) changing `CR3` - otherwise a program could switch address space; (d) `iret` - otherwise a program could put itself back into kernel mode.
3. Because enforcement must happen on every instruction, and only the hardware sees every instruction. An OS call would itself run in kernel mode and could not protect against itself.

**Marking criteria:** Marks for the ISA/microarchitecture distinction. Full marks require a justification per privileged instruction.

### 1.12 Trusted Computing Base (`g12`)

**Answer**
1. The TCB is the set of all code and hardware that must be correct for the security guarantees to hold. It is a *set*, not a place, because it includes the kernel, firmware, hypervisor and any setuid programs.
2. No. The browser is not part of the operating system's TCB, but it is part of the *user's* TCB when the user does an online banking transaction.
3. A small TCB is easier to verify because there are fewer lines of code to reason about. It is still not enough, because the TCB must be *correct*, not merely small - a small TCB with one serious bug is worse than a large one without.

**Marking criteria:** Marks for "a set, not a place". Full marks require saying that correctness and size are two separate properties.

---

## PART 2 - The kernel abstraction

### 2.1 The process concept (`k1`)

**Answer**
1. A process is a program in execution with its own address space, its own registers, its own stack and its own resources (files, signals). A program is a passive file on disk.
2. Two processes. They share the program code (the text segment) if the OS uses sharing, but have their own address space, own stack, own heap and own file descriptors.
3. It lacks *state* and *isolation*. A process is not just code running - it has a PCB with state, an address space and a place in the scheduling.

**Marking criteria:** Marks for "program in execution". Full marks require mentioning the address space and the PCB.

### 2.2 Process control block (`k2`)

**Answer**
1. Six fields: **PID** (identity), **state** (running/ready/blocked), **saved registers** (PC, SP, general registers), **address space** (pointer to the page table), **open files** (file descriptor table), **scheduling info** (priority, CPU time used).
2. On a timer interrupt the general registers, PC and SP must be saved in the PCB. The state and the address space are already stored there.
3. Because the PCB contains information the user must not be able to change - especially the address space and the state. If it lived in user space, a process could write itself to running or point its address space at another process's memory.

**Marking criteria:** Marks for at least four fields. Full marks require the justification for the placement in kernel space.

### 2.3 Process states (`k3`)

**Answer**
1. Transitions: ready → running (the scheduler picks it), running → ready (preemption or yield), running → blocked (waiting for I/O or a lock), blocked → ready (the event occurred).
2. The process is running, calls `read()`, goes to blocked. The disk fetches the data and sends an interrupt. The handler wakes the process, which goes to ready. The scheduler picks it, and it goes to running and continues after `read()`.
3. Because a blocked process is waiting for an *event*, not for the CPU. When the event occurs, the CPU may not be free, so it must pass through ready first.

**Marking criteria:** Marks for all four transitions. Full marks require explaining why blocked → running does not exist.

### 2.4 The address space (`k4`)

**Answer**
1. **Text** (machine code, read-only, shareable), **data** (initialised globals and statics), **BSS** (uninitialised globals and statics, zeroed), **heap** (dynamic allocation, grows up), **stack** (local variables, return addresses, grows down).
2. A local `int x = 5;` → stack. `malloc(256)` → heap. `static int y;` → BSS. The machine code → text. The return address → stack.
3. Because they then grow towards each other and can use the whole free region between them. If both grew the same way, they would collide as soon as their sum exceeded the free space, even if there were free space on the other side.

**Marking criteria:** Marks for correct placement of all five. Full marks require the justification for the growth directions.

### 2.5 Dual-mode operation (`k5`)

**Answer**
1. The CPU has at least two privilege levels: kernel mode (ring 0) with full access, and user mode (ring 3) with limited access.
2. Only `printf("hi\n");` - it ends up in `write()`, which is a system call. The other three are pure user operations.
3. Because an uncontrolled transfer would let a program jump into kernel mode itself. The transfer must go through a trap table that only the kernel can change, so the user can only ask for *specific* services.

**Marking criteria:** Marks for `printf`. Full marks require saying that the transfer must be controlled by the hardware.

### 2.6 Privileged instructions (`k6`)

**Answer**
1. An instruction is privileged if it can only be executed when the CPU is in kernel mode. The hardware checks this and raises an exception if it is executed in user mode.
2. The CPU raises an exception (general protection fault), the kernel catches it and sends `SIGSEGV` to the process, which dies.
3. Because `iret` restores the entire processor state, including the privilege level. If a user program could execute `iret`, it could set itself to ring 0. `ret` only changes the PC and does not affect the privilege level.

**Marking criteria:** Marks for "only in kernel mode". Full marks require the `iret` justification.

### 2.7 Mode transfer (`k7`)

**Answer**
1. A transfer between user mode and kernel mode, triggered by an interrupt, trap or exception.
2. (a) interrupt, (b) trap, (c) exception, (d) interrupt.
3. Because a half-finished transfer would leave the CPU in an undefined state - for example with the kernel stack pointer set but the return address not yet saved. An interrupt in the middle of the transfer could then corrupt the state.

**Marking criteria:** Marks for correct classification of all four. Full marks require the atomicity justification.

### 2.8 Interrupt (`k8`)

**Answer**
1. An asynchronous hardware event from outside that makes the CPU abandon what it is doing and jump to a handler. Asynchronous because it can occur at any time, regardless of which instruction is executing.
2. Because the disk finishes at an unknown time. With polling the process must spin and burn CPU for the whole wait; with an interrupt it sleeps and is woken precisely.
3. When the event happens very often, each interrupt costs a state save, a jump through the trap table and a restore. At high frequency this overhead can exceed the work. Then polling or interrupt coalescing is better.

**Marking criteria:** Marks for "asynchronous". Full marks require the cost consideration.

### 2.9 Trap (`k9`)

**Answer**
1. A trap is a synchronous transfer to the kernel initiated by the program itself. Synchronous because it happens at a specific point in the program flow, as a consequence of a specific instruction.
2. A system call is a trap. It is the program deliberately asking for a service, and it happens at a known point.
3. Because the kernel must know whether to *perform a service* (trap) or *handle a fault* (exception). A page fault may just need to be fetched and the instruction retried, while a divide-by-zero must give the process a signal.

**Marking criteria:** Marks for "synchronous, initiated by the program". Full marks require the distinction from exception.

### 2.10 Exception (`k10`)

**Answer**
1. A synchronous fault in an instruction. Four examples: divide-by-zero, illegal memory reference, attempt to execute a privileged instruction in user mode, page fault.
2. A page fault is an **exception**, not an interrupt and not a trap. It is synchronous (happens on a specific instruction), but it is not initiated by the program on purpose, and it is not asynchronous.
3. Because it is *expected* and *repairable*. The kernel fetches the page, updates the PTE and re-executes the instruction. An exception is only a fault if it cannot be repaired.

**Marking criteria:** This is one of the most common exam traps. Marks for "exception". Full marks require saying that it is synchronous *and* repairable.

### 2.11 Upcall (`k11`)

**Answer**
1. An upcall is a call from the kernel into user code. A system call goes the other way: from user to kernel.
2. The terminal sends `SIGWINCH` to the process group. The kernel delivers the signal, which interrupts the program and jumps to the handler. The handler reads the new size with `ioctl(TIOCGWINSZ)` and redraws.
3. Because the kernel must interrupt user code at an arbitrary point and jump into it. That requires the kernel to set up a stack and a return address in user space, and to handle that the user can do almost anything in the handler - including making new system calls.

**Marking criteria:** Marks for the direction kernel → user. Full marks require mentioning that it is hard because the kernel must "trust" the user code it jumps into.

### 2.12 Safe mode transfer (`k12`)

**Answer**
1. Four requirements: (a) a separate kernel stack, (b) a trap table that only the kernel can change, (c) validation of all arguments from the user, (d) copy-in and copy-out instead of direct pointer use.
2. Because the user can lie. A pointer can point into kernel memory, or be changed between validation and use (TOCTOU). The kernel must therefore validate and copy in one operation.
3. The kernel would use a stack it does not control. A malicious process could place the stack pointer so that the kernel's saves overwrite kernel data, or so that the kernel reads secrets from another process.

**Marking criteria:** Marks for at least three of the four requirements. Full marks require explaining *why* each requirement is needed.

### 2.13 Interrupt stack (`k13`)

**Answer**
1. Because the user's stack cannot be trusted, and because the handler may need more space than is left on the user's stack.
2. The kernel would write to an arbitrary address - potentially into another process or into the kernel itself.
3. Because it gives an attacker control over where the kernel writes. It is not just a crash, it is an arbitrary write in kernel mode.

**Marking criteria:** Marks for "the stack cannot be trusted". Full marks require the security angle.

### 2.14 The trap table (`k14`)

**Answer**
1. A table of handlers, one per interrupt or exception number. Only the kernel can change it, because the address lives in a privileged register.
2. The CPU uses the number as an index into the table and jumps to the address stored there.
3. Because a user program could otherwise point the table at its own code and thereby get to run in kernel mode.

**Marking criteria:** Marks for the indexing. Full marks require saying that the register is privileged.

### 2.15 System call (`k15`)

**Answer**
1. Steps: (a) arguments are placed in registers, (b) the system call number is placed in a register, (c) a trap instruction is executed, (d) the CPU switches to kernel mode and jumps via the trap table, (e) the kernel validates and performs, (f) the return value is placed in a register, (g) `iret` returns to user mode.
2. Two mode transfers: user → kernel and kernel → user.
3. Because it costs two mode transfers, a save and restore of the processor state, and a TLB effect. A function call costs only a jump and a stack frame.

**Marking criteria:** Marks for "two mode transfers". Full marks require mentioning validation and the return value.

### 2.16 Top and bottom half (`k16`)

**Answer**
1. The top half runs with interrupts disabled, does the most critical work and must be very short. The bottom half runs later with interrupts enabled, does heavier work and must be non-blocking.
2. Top half: copy the packet into a queue and acknowledge the interrupt. Bottom half: parse the packet, check the checksum, deliver it to the right socket.
3. Because the top half blocks *all* interrupts while it runs - if it is long, the system misses other events. The bottom half cannot block because it runs in a context where blocking would stop progress for the whole interrupt handling.

**Marking criteria:** Marks for the distinction. Full marks require the justification for both requirements.

### 2.17 Starting a new process (`k17`)

**Answer**
1. Linux: `fork()` copies the parent (with copy-on-write), then `execve()` replaces the program. Windows: `CreateProcess()` creates the process and reads the new program from disk in one operation.
2. Because Linux separates *creation* from *program loading*. That gives great flexibility - you can change file descriptors, environment and signals between `fork()` and `execve()`. Windows merges them to avoid the extra copy.
3. The advantage is that the shell can set up redirection and pipes between `fork()` and `execve()`. The disadvantage is that `fork()` copies a whole address space that `execve()` immediately throws away - which is why `posix_spawn()` and `vfork()` exist.

**Marking criteria:** Marks for `fork` copying and `CreateProcess` reading from disk. Full marks require mentioning the flexibility between `fork` and `execve`.

### 2.18 Booting the kernel (`k18`)

**Answer**
1. Firmware (BIOS/UEFI) → bootloader (GRUB) → the kernel is loaded and initialised → the kernel starts `init` (or `systemd`) as PID 1.
2. The bootloader. It runs before the kernel and before any protection is established, so a compromised bootloader can modify the kernel without anything detecting it.
3. Because an attacker with physical access can replace the bootloader or boot from their own medium. Secure Boot helps, but requires the keys to be protected - and they are on the same machine.

**Marking criteria:** Marks for the correct order. Full marks require pointing to the bootloader as the weak point.

### 2.19 Virtual machines (`k19`)

**Answer**
1. Trap-and-emulate means the hypervisor lets the guest execute ordinary instructions directly, but catches sensitive instructions and emulates them. The problem is instructions that *read* privileged state without faulting, for example `popf` on x86 - the guest can then see that it is not privileged.
2. VT-x introduces a separate "root mode" for the hypervisor and a VMCS structure, so the guest can execute privileged instructions without the hypervisor having to emulate them. EPT gives the guest its own second-level address translation.
3. Because both are an event going from a lower level to a higher one: the hardware notifies the CPU, and the hypervisor notifies the VM player. Both are asynchronous and require the receiver to have a handler ready.

**Marking criteria:** Marks for trap-and-emulate. Full marks require mentioning the problem with non-trapping sensitive instructions.

---

## PART 3 - The programming interface

### 3.1 System call API (`p1`)

**Answer**
1. A system call is a trap into the kernel. A library function is ordinary user code that *may* call system calls, but need not.
2. No. `printf()` is a library function that buffers and eventually calls `write()`.
3. Because it hides how many mode transfers actually happen. `printf` in a loop can give thousands of `write` calls if you do not buffer, or one if you do - and that is not visible in the source.

**Marking criteria:** Marks for the distinction. Full marks require naming `write` as the underlying call.

### 3.2 Process management (`p2`)

**Answer**
1. `fork` creates a copy of the process. `execve` replaces the program. `wait` waits for a child. `exit` terminates the process. `getpid` returns the process's PID.
2. ```c
   #include <stdio.h>
   #include <unistd.h>
   #include <sys/wait.h>

   int main(void) {
       pid_t pid = fork();
       if (pid == 0) {
           printf("child\n");
       } else {
           wait(NULL);
           printf("parent\n");
       }
       return 0;
   }
   ```
3. Because the scheduler decides the order. Without `wait()` the parent could print before the child. With `wait()` the order is guaranteed because the parent blocks until the child is done.

**Marking criteria:** Marks for correct use of `fork`, `wait` and `pid == 0`. Full marks require explaining why `wait` gives determinism.

### 3.3 fork in detail (`p3`)

**Answer**
1. `fork()` returns 0 in the child and the child's PID in the parent. That is how each process can decide who it is, without needing a separate "who am I" function.
2. $2^3 = 8$ processes.
3. **With `if (f > 0)` (as the code stands in the exam):** Every process that gets `f > 0` is a parent, prints and calls `exit(i)`. Only the child continues the loop. The result is five lines, one per process:
   ```
   Process 0 checking in
   Process 1 checking in
   Process 2 checking in
   Process 3 checking in
   Process 4 checking in
   ```
   The order is **not** guaranteed, because the lines come from five different processes that the scheduler may run in any order. The last process (the child of the fourth) is orphaned and adopted by `init`. `wait(NULL)` therefore returns `-1` with `ECHILD` immediately, and the program exits.
   
   **With `if (f == 0)` (the correction):** Only the children print, and the parent continues the loop. Also five lines here, but now it is the parent that calls `wait(NULL)` and reaps one of the children. The other four become zombies until `init` takes them.

**Marking criteria:** Marks for 8 processes. Full marks require saying that the order is not guaranteed, and explaining why the program terminates.

### 3.4 execve in detail (`p4`)

**Answer**
1. `execve()` replaces text, data, heap and stack with the new program. What is preserved is the PID, open file descriptors (unless marked close-on-exec), environment variables and signal settings.
2. Because the process's address space has been replaced - there is no code left to return to. On failure it returns `-1`, and then it is important to call `exit()` in the child.
3. They are preserved, which is useful because the shell can set up redirection before `execve()` and let the program inherit it.

**Marking criteria:** Marks for "replaces the address space". Full marks require mentioning that file descriptors are preserved.

### 3.5 wait and exit (`p5`)

**Answer**
1. `wait()` blocks until an arbitrary child has exited and collects the status. `waitpid()` lets you choose which child and whether to block.
2. With `wait(&status)` and then `WIFEXITED(status)` and `WEXITSTATUS(status)`.
3. Because the parent has nothing to do until the child is done. Returning immediately would require the parent to poll, which burns CPU.

**Marking criteria:** Marks for `WEXITSTATUS`. Full marks require mentioning the `waitpid` difference.

### 3.6 Zombie and orphan (`p6`)

**Answer**
1. Zombie: a process that has exited but is not reaped by its parent. Orphan: a process whose parent has died, adopted by `init`.
2. A zombie arises when the child calls `exit()` but the parent never calls `wait()`. It goes away when the parent reaps it, or when the parent itself dies and `init` takes over.
3. Because the PCB and the exit status are still allocated. The process is dead, but the kernel holds resources so the parent can collect the status.

**Marking criteria:** Marks for both definitions. Full marks require saying that the PCB is held.

### 3.7 File descriptor (`p7`)

**Answer**
1. An integer that is an index into the process's file descriptor table, which points to an open file description.
2. `open()` returns `-1` on error and sets `errno`. Without a check, a subsequent `read()` on `-1` fails in a way that is hard to trace.
3. Because each process must have its own overview of which files it has open, and because the file descriptor table is part of the process state that must be switched on a context switch.

**Marking criteria:** Marks for "index into the table". Full marks require mentioning `-1` and `errno`.

### 3.8 Three levels of file access (`p8`)

**Answer**
1. **File descriptor:** integer, per process. **Open file description:** offset, flags and pointer to the inode, shared by `fork` and `dup`. **Inode:** metadata and block pointers, shared by everyone who has the file open.
2. They share the inode. They each have their own file descriptor and their own open file description, hence their own offset.
3. They share the open file description, hence the offset. If one reads 100 bytes, the other is now at byte 100.

**Marking criteria:** This is one of the most precise questions in the course. Marks for all three levels. Full marks require saying that `fork` shares the offset.

### 3.9 open, read, write, close, lseek (`p9`)

**Answer**
1. `open` opens or creates and returns a file descriptor. `read` reads from the current offset and advances it. `write` writes and advances the offset. `close` releases the file descriptor. `lseek` moves the offset without reading.
2. ```c
   #include <fcntl.h>
   #include <unistd.h>
   #include <stdio.h>

   int main(void) {
       char buf[100];
       int fd = open("file.txt", O_RDONLY);
       if (fd < 0) { perror("open"); return 1; }
       ssize_t n = read(fd, buf, sizeof buf);
       if (n > 0) write(STDOUT_FILENO, buf, n);
       close(fd);
       return 0;
   }
   ```
3. Because `read()` can return fewer bytes than you asked for - at EOF, on a signal, or on a pipe. Without the count you do not know how much of the buffer is valid.

**Marking criteria:** Marks for the right system calls. Full marks require checking the return value from `read`.

### 3.10 dup and dup2 (`p10`)

**Answer**
1. `dup()` creates a new file descriptor that points to the same open file description. `dup2(old, new)` does the same, but to a specific number, and closes `new` first if it is open.
2. ```c
   int fd = open("out.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
   dup2(fd, STDOUT_FILENO);
   close(fd);
   printf("this goes to the file\n");
   ```
3. Because `close()` + `dup()` has a race: between the two calls another system call can take the freed number. `dup2()` is atomic.

**Marking criteria:** Marks for `dup2(fd, STDOUT_FILENO)`. Full marks require the atomicity justification.

### 3.11 A simple shell (`p11`)

**Answer**
1. Prompt → read line → parse → `fork` → `execve` in the child and `wait` in the parent → repeat.
2. ```c
   #include <stdio.h>
   #include <stdlib.h>
   #include <string.h>
   #include <unistd.h>
   #include <sys/wait.h>

   #define MAX_LINE 80
   #define TOKEN_DELIM " \t\r\n\a"

   void parse_command(char *line, char **args) {
       char *token;
       int i = 0;
       token = strtok(line, TOKEN_DELIM);
       while (token != NULL) {
           args[i++] = token;
           token = strtok(NULL, TOKEN_DELIM);
       }
       args[i] = NULL;
   }

   int main(void) {
       char line[MAX_LINE];
       char *args[MAX_LINE/2 + 1];
       int status;
       pid_t pid;

       while (1) {
           printf("simple_shell> ");
           fflush(stdout);
           if (!fgets(line, MAX_LINE, stdin))
               break;
           parse_command(line, args);
           if (args[0] == NULL)
               continue;

           pid = fork();
           if (pid < 0) {
               perror("Error");
               exit(EXIT_FAILURE);
           } else if (pid == 0) {
               if (execvp(args[0], args) == -1) {
                   perror("Error");
                   exit(EXIT_FAILURE);
               }
           } else {
               waitpid(pid, &status, 0);
           }
       }
       return 0;
   }
   ```
3. Because the shell itself must survive the command. `execve()` replaces the process, so without `fork()` the shell would be gone after the first command.

**Marking criteria:** Marks for `fork` + `execvp` + `waitpid`. Full marks require explaining why `fork` is needed.

### 3.12 Parsing the command line (`p12`)

**Answer**
1. `strtok()` splits the string on the first call and remembers the position internally on later calls with `NULL`. The pitfall is that it is stateful and not thread-safe, and that it modifies the string.
2. Because `fgets()` keeps the newline, so `"ls\n"` becomes the name of a file that does not exist. The fix is to include `\n` in `TOKEN_DELIM` (as above) or replace it with `\0`.
3. You lose the position in the first string, and the rest of it is never tokenised.

**Marking criteria:** Marks for the newline problem. Full marks require mentioning that `strtok` is stateful.

### 3.13 Redirection and pipes (`p13`)

**Answer**
1. A pipe is a kernel data structure with a buffer. `pipe(fd)` gives `fd[0]` for reading and `fd[1]` for writing.
2. ```c
   int fd[2];
   pipe(fd);
   pid_t p1 = fork();
   if (p1 == 0) {
       dup2(fd[1], STDOUT_FILENO);
       close(fd[0]); close(fd[1]);
       execlp("ls", "ls", NULL);
       _exit(1);
   }
   pid_t p2 = fork();
   if (p2 == 0) {
       dup2(fd[0], STDIN_FILENO);
       close(fd[0]); close(fd[1]);
       execlp("grep", "grep", "c", NULL);
       _exit(1);
   }
   close(fd[0]); close(fd[1]);
   waitpid(p1, NULL, 0);
   waitpid(p2, NULL, 0);
   ```
3. Because `read()` returns EOF only when *all* write ends are closed. If the parent keeps its write end open, the reader waits forever.

**Marking criteria:** Marks for `dup2` in both children. Full marks require closing both ends in the parent and justifying it.

### 3.14 Interprocess communication (`p14`)

**Answer**
1. **Pipe:** byte stream, one-way, requires kinship. **Socket:** byte stream or datagram, also over a network. **Shared memory:** fastest, but requires its own synchronisation. **Message queue:** structured messages with priority. **Signal:** asynchronous notification, no data.
2. Shared memory, because it avoids copying. 1 GB through a pipe would require 1 GB of copying in each direction.
3. Because shared memory has no built-in synchronisation - you must use a mutex or semaphore yourself to know when the data is ready. A pipe gives the synchronisation for free through blocking.

**Marking criteria:** Marks for choosing shared memory. Full marks require mentioning the synchronisation cost.

### 3.15 Why IPC is expensive (`p15`)

**Answer**
1. Two mode transfers, one or two copies, and a TLB effect.
2. Function call: a jump and a stack frame, about 1-5 ns. System call: two mode transfers, about 100-1000 ns. IPC: two system calls plus copying, about 1-10 µs.
3. Because threads share the address space and therefore avoid both the mode transfer and the copying. They can share a pointer directly.

**Marking criteria:** Marks for copying and mode transfer. Full marks require putting numbers on the ratio.

### 3.16 Signals (`p16`)

**Answer**
1. A signal is an asynchronous upcall to a process. `SIGKILL` and `SIGSTOP` cannot be caught.
2. ```c
   #include <stdio.h>
   #include <signal.h>
   #include <unistd.h>

   volatile sig_atomic_t got = 0;
   void handler(int sig) { got = 1; }

   int main(void) {
       struct sigaction sa = {0};
       sa.sa_handler = handler;
       sigemptyset(&sa.sa_mask);
       sigaction(SIGINT, &sa, NULL);
       while (!got) pause();
       printf("interrupted\n");
       return 0;
   }
   ```
3. Because the handler can interrupt anything, including `malloc` or `printf`. If you call `malloc` in the handler, you can corrupt the heap because `malloc` is not reentrant. The handler should therefore only set a `volatile sig_atomic_t` flag.

**Marking criteria:** Marks for `sigaction`. Full marks require the reentrancy justification.

### 3.17 C program memory layout (`p17`)

**Answer**
1. From low to high address: text, data, BSS, heap (grows up), free region, stack (grows down).
2. `static int x;` → BSS. A global `int y = 5;` → data. A local `int z;` → stack.
3. Because the compiler may reorder local variables to pack them better or to align addresses. The order is not part of the language.

**Marking criteria:** Marks for correct placement. Full marks require saying that the order is not guaranteed.

### 3.18 Pointers and arrays in C (`p18`)

**Answer**
1. `*` dereferences (fetches the value the pointer points to). `&` takes the address. `[]` is indexing, which is equivalent to `*(p + i)`.
2. `2 3`.
3. Because `a` is an array and `sizeof(a)` is the size of the whole array (12 bytes), while `p` is a pointer and `sizeof(p)` is the size of a pointer (8 bytes on 64-bit). The array "decays" to a pointer in expressions, but not in `sizeof`.

**Marking criteria:** Marks for `2 3`. Full marks require the `sizeof` justification.

### 3.19 File I/O in C (`p19`)

**Answer**
1. `fopen`/`fprintf`/`fclose` are library functions with buffering and a `FILE *` abstraction. `open`/`write`/`close` are system calls without buffering.
2. ```c
   #include <stdio.h>

   int main(void) {
       FILE *f = fopen("numbers.txt", "w");
       if (!f) { perror("fopen"); return 1; }
       for (int i = 1; i <= 30; i++)
           fprintf(f, "%d\n", i);
       fclose(f);
       return 0;
   }
   ```
3. Because `fprintf` buffers in user space. Without `fclose()` or `fflush()` the data may never be written. `fsync()` is necessary to guarantee that it is on disk and not just in the page cache.

**Marking criteria:** Marks for `fopen`/`fprintf`/`fclose`. Full marks require mentioning buffering.

### 3.20 Arguments to main (`p20`)

**Answer**
1. `argc` is the number of arguments including the program name. `argv` is the array of strings. `argv[0]` is the program name.
2. ```c
   #include <stdio.h>
   #include <stdlib.h>

   int main(int argc, char *argv[]) {
       if (argc != 3) {
           fprintf(stderr, "Usage: %s <N> <string>\n", argv[0]);
           return 1;
       }
       int n = atoi(argv[1]);
       for (int i = 0; i < n; i++)
           printf("%s", argv[2]);
       printf("\n");
       return 0;
   }
   ```
3. Because `atoi()` does not detect errors - it returns 0 both for `"0"` and for `"abc"`, and does not set `errno`. Use `strtol()` and check `endptr`.

**Marking criteria:** Marks for `argc`/`argv`. Full marks require mentioning the `atoi` problem.

---

## PART 4 - Threads and concurrency

### 4.1 Why threads (`t1`)

**Answer**
1. Because a process is a heavy unit: its own address space, its own PCB, an expensive context switch. Threads give concurrency inside the same address space, with cheap creation and cheap switching.
2. (a) A server handling many clients, (b) an application that wants to use several cores on the same data, (c) a GUI application that wants to keep the interface responsive while it works.
3. Because a thread does not run faster than a process - it has the same instructions and the same CPU. What is cheaper is the *creation* and the *switch*, not the execution itself.

**Marking criteria:** Marks for "cheaper to create". Full marks require specifying that it is the overhead and not the runtime that differs.

### 4.2 The thread abstraction (`t2`)

**Answer**
1. Each thread runs on its own virtual processor, with unpredictable and variable speed.
2. Because the thread sees a CPU it can run on, but it is shared with other threads and gets interrupted. It is virtual because it is not dedicated.
3. Because *unpredictable* is what forces you to synchronise. If the speed were merely variable but predictable, you could reason about the order. If it is unpredictable, any interleaving can occur, and you must prove correctness for all of them.

**Marking criteria:** Marks for "own virtual processor". Full marks require saying why unpredictability is the critical word.

### 4.3 Thread versus process (`t3`)

**Answer**
1. | Shared | Private |
   |---|---|
   | Text, data, BSS, heap | Stack |
   | Open files | Registers |
   | Signals (handlers) | Program counter |
   | Working directory | Scheduling state |
2. A race condition. The result depends on the interleaving, and updates can be lost.
3. Because the shared heap is what makes communication free - and therefore also what lets two threads write to the same memory without anything stopping them.

**Marking criteria:** Marks for the correct table. Full marks require the link between sharing and race conditions.

### 4.4 Thread control block (`t4`)

**Answer**
1. PC, stack pointer, registers, priority and state. It is needed because each thread has its own execution state that must be saved and restored.
2. Only the registers, PC and SP - the address space is the same and need not be switched.
3. Because the address space is not switched, so you avoid switching the page table and flushing the TLB. It is precisely the TLB flush that makes process switches expensive.

**Marking criteria:** Marks for the address space not being switched. Full marks require the TLB link.

### 4.5 Thread life cycle (`t5`)

**Answer**
1. Ready → running (scheduler), running → ready (preemption/yield), running → blocked (waiting), blocked → ready (event), running → terminated (exit).
2. Blocked, because it is waiting for the other thread to finish.
3. A terminated thread still has a TCB and a stack until someone joins it. A detached thread releases its resources automatically.

**Marking criteria:** Marks for the diagram. Full marks require the terminated/detached distinction.

### 4.6 pthread_create (`t6`)

**Answer**
1. `pthread_t *thread` (out), `const pthread_attr_t *attr` (attributes, often `NULL`), `void *(*start_routine)(void *)` (the function), `void *arg` (the argument).
2. ```c
   #include <pthread.h>
   #include <stdio.h>

   void *hi(void *arg) { printf("hi\n"); return NULL; }

   int main(void) {
       pthread_t t;
       pthread_create(&t, NULL, hi, NULL);
       pthread_join(t, NULL);
       return 0;
   }
   ```
3. Because it must be able to take an arbitrary argument and return an arbitrary value, without the library knowing the types. `void *` is the only type that can carry anything.

**Marking criteria:** Marks for the signature. Full marks require the `void *` justification.

### 4.7 pthread_join (`t7`)

**Answer**
1. It blocks until the thread is done and collects the return value. Without `join` the thread's resources remain until the process exits.
2. `void *retval; pthread_join(t, &retval);`
3. Because a detached thread has already released its resources, so there is no return value to collect and no TCB to wait for.

**Marking criteria:** Marks for `&retval`. Full marks require saying that resources leak without `join`.

### 4.8 pthread_exit and return value (`t8`)

**Answer**
1. With `pthread_exit((void *)value)` or by returning a `void *` from the function.
2. ```c
   void *calculateSum(void *args) {
       int sum = 0;
       for (int i = 1; i <= 1000; i++) sum += i;
       pthread_exit((void *)(long)sum);
   }
   ```
3. Because the local variable lives on the thread's stack, which is released when the thread exits. The pointer would point to freed memory.

**Marking criteria:** Marks for `pthread_exit`. Full marks require mentioning that casting `int` to `void *` is implementation-defined and that the `(long)` intermediate is safer.

### 4.9 pthread_detach (`t9`)

**Answer**
1. It marks the thread as detached, so its resources are released automatically when it exits.
2. When you do not need the return value and do not want to wait - for example a server that starts a thread per connection.
3. The TCB and the stack. The thread is dead, but the resources are not released.

**Marking criteria:** Marks for "releases automatically". Full marks require saying what leaks.

### 4.10 Shared and private state (`t10`)

**Answer**
1. Shared: text, data, BSS, heap, files. Private: stack, registers, PC.
2. `counter` rarely becomes 2000. It becomes a random number between 1000 and 2000, depending on the interleaving.
3. `counter++` is three instructions: `load counter, r1`, `add r1, 1`, `store r1, counter`. The interleaving happens when two threads have both loaded the same value before either has stored. Then one overwrites the other's update.

**Marking criteria:** Marks for "lost update". Full marks require showing the three instructions.

### 4.11 Context switch (`t11`)

**Answer**
1. (a) Save the registers of the running thread, (b) save PC and SP, (c) pick the next thread, (d) restore its registers, PC and SP, (e) jump to its PC.
2. Because a larger cache has more data that goes "cold" when another thread starts using it. The working set must be reloaded.
3. The more often you switch, the better the response but the more overhead. The optimal quantum is where the overhead is small relative to the work done between switches.

**Marking criteria:** Marks for the steps. Full marks require the cache link.

### 4.12 User-level and kernel threads (`t12`)

**Answer**
1. **User-level threads:** the library schedules, the kernel sees one process. **Kernel threads:** the kernel schedules each thread. **Many-to-many:** many user threads on fewer kernel threads.
2. The whole process blocks, because the kernel sees only one kernel thread and blocks it.
3. Because you must handle that a user thread blocks in a system call, that a kernel thread gets preempted, and that the number of user threads changes dynamically - all while preserving the threads' identity.

**Marking criteria:** Marks for the whole process blocking. Full marks require mentioning that the kernel does not see the user threads.

### 4.13 Cooperative and preemptive threading (`t13`)

**Answer**
1. Cooperative: the thread voluntarily gives up the CPU with `yield()`. Preemptive: the kernel interrupts it with a timer.
2. Preemptive, because something must interrupt the thread from outside. Cooperative needs no timer.
3. Because it never calls `yield()`. Then no other thread gets to run, and the system hangs.

**Marking criteria:** Marks for the timer requirement. Full marks require the infinite-loop scenario.

### 4.14 yield (`t14`)

**Answer**
1. The thread voluntarily gives up the CPU so the scheduler can pick another.
2. Because cooperative threading *requires* the thread to give up the CPU - without `yield` it never happens. In a preemptive model it happens anyway.
3. Because the scheduler may pick the same thread again if it has the highest priority or is the only ready one.

**Marking criteria:** Marks for "gives up the CPU". Full marks require saying that it is not a guarantee.

### 4.15 Amdahl's law (`t15`)

**Answer**
1. $S(N) = \dfrac{1}{(1-p) + \dfrac{p}{N}}$, where $p$ is the parallel fraction and $N$ is the number of processors.
2. $S(4) = \dfrac{1}{0.2 + 0.2} = \dfrac{1}{0.4} = 2.5$.
3. $S \to \dfrac{1}{1-p} = 5$ as $N \to \infty$. The serial fraction of 20 % sets a hard ceiling of 5× no matter how many cores you add.

**Marking criteria:** Marks for the formula. Full marks require computing the limit and explaining that the serial fraction is the ceiling.

### 4.16 Threading a server (`t16`)

**Answer**
1. Move the client handling into its own function, and call `pthread_create` after `accept()` has returned.
2. ```c
   void *handle_connection(void *arg) {
       int fd = *(int *)arg;
       free(arg);
       char buf[1024];
       ssize_t n;
       while ((n = read(fd, buf, sizeof buf)) > 0)
           write(fd, buf, n);
       close(fd);
       return NULL;
   }

   /* in main, after accept(): */
   int *pfd = malloc(sizeof *pfd);
   *pfd = client_fd;
   pthread_t t;
   pthread_create(&t, NULL, handle_connection, pfd);
   pthread_detach(t);
   ```
3. Because `counter++` is not atomic. Two threads can load the same value and overwrite each other's update.

**Marking criteria:** Marks for `pthread_create` after `accept`. Full marks require `malloc`-ing the argument, since `client_fd` can change before the thread reads it.

### 4.17 Thread-safe shared counter (`t17`)

**Answer**
1. A lost update: two threads read the same value, both increment, and one write overwrites the other.
2. Because `counter++` is three instructions and the threads interleave.
3. Because on one core the threads run sequentially between context switches, and the window for interleaving is small. With several cores they truly run at the same time, and the window becomes large.

**Marking criteria:** Marks for lost update. Full marks require explaining why several cores are needed to see the bug reliably.

---

## PART 5 - Synchronisation

### 5.1 Race condition (`s1`)

**Answer**
1. A situation where the correctness depends on the relative timing of concurrent accesses to shared state.
2. Two threads do `counter++`. Both read 5, both write 6. The result is 6 instead of 7.
3. A race condition gives a *wrong result* but the system makes progress. A deadlock gives *no progress* because everyone is waiting.

**Marking criteria:** Marks for "depends on timing". Full marks require the distinction from deadlock.

### 5.2 Critical section (`s2`)

**Answer**
1. Code that accesses a shared resource and must run by at most one thread at a time. The structure is entry (wait), critical (work), exit (release), remainder.
2. Only `sum = sum + local;` - the summation of 1 to 1000 is done in a local variable outside.
3. Because a large critical section serialises the threads and removes the whole point of concurrency. Performance becomes like sequential execution, but with lock overhead on top.

**Marking criteria:** Marks for identifying the minimal section. Full marks require saying that a large section kills parallelism.

### 5.3 The three requirements (`s3`)

**Answer**
1. **Mutual exclusion:** at most one thread in the critical section. **Progress:** if the section is free and someone wants in, one must get in. **Bounded waiting:** no thread may wait indefinitely while others get in ahead of it.
2. Bounded waiting.
3. Because mutual exclusion can be achieved by letting one thread hold the lock forever - that gives no race condition, but also no progress.

**Marking criteria:** Marks for all three. Full marks require showing that mutual exclusion alone is insufficient.

### 5.4 Atomic operation (`s4`)

**Answer**
1. An indivisible read-modify-write that cannot be interrupted. `++` is three instructions and can be interrupted between them.
2. **Test-and-set:** read the value and set it to 1 in one operation, return the old value. **Compare-and-swap:** compare with an expected value and swap only if equal, in one operation.
3. Because it is the only way to guarantee indivisibility. Software cannot make an atomic operation out of non-atomic parts without using another atomic operation.

**Marking criteria:** Marks for "indivisible". Full marks require saying that hardware support is necessary.

### 5.5 Spinlock (`s5`)

**Answer**
1. A lock that busy-waits with an atomic test in a loop.
2. ```c
   typedef struct { volatile int locked; } spinlock_t;

   void lock(spinlock_t *s) {
       while (__atomic_test_and_set(&s->locked, __ATOMIC_ACQUIRE))
           ; /* spin */
   }
   void unlock(spinlock_t *s) {
       __atomic_clear(&s->locked, __ATOMIC_RELEASE);
   }
   ```
3. A spinlock is better when the critical section is shorter than the time it takes to block and wake a thread (typically under a couple of microseconds). It is catastrophically bad when the section is long or when there are more threads than cores, because they spin and burn CPU that could have been used for work.

**Marking criteria:** Marks for the loop. Full marks require saying when it is bad.

### 5.6 Busy waiting (`s6`)

**Answer**
1. Waiting by spinning in a loop instead of sleeping.
2. On several cores the holder can actually run on another core, so the spinning is short. On one core the waiter spins while the holder does not get the CPU - so it spins forever.
3. A low-priority thread that spins can prevent a higher-priority thread from getting the CPU, so the lock holder never gets to run. That is a form of priority inversion.

**Marking criteria:** Marks for the single-core problem. Full marks require the link to priority inversion.

### 5.7 Blocking lock (`s7`)

**Answer**
1. It sets the thread to blocked and puts it in a queue. When the lock is released, a thread is woken from the queue.
2. The kernel puts the thread in the lock's wait queue, sets the state to blocked, and calls the scheduler. On release a thread is moved from the queue to ready.
3. Because blocking and waking require two context switches, which cost more than the short spin would have.

**Marking criteria:** Marks for "set to blocked". Full marks require mentioning the two context switches.

### 5.8 Mutex (`s8`)

**Answer**
1. A mutual exclusion lock with ownership: the one that locks is the only one that can unlock.
2. Because ownership is exactly what makes it a mutex. Without ownership it is a binary semaphore.
3. A mutex has ownership and can therefore detect misuse (unlocking by the wrong thread, recursive locking). A binary semaphore has no ownership and can be released by anyone - that is useful for signalling but dangerous for mutual exclusion.

**Marking criteria:** Marks for ownership. Full marks require the distinction from a binary semaphore.

### 5.9 pthread_mutex (`s9`)

**Answer**
1. `pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;` or `pthread_mutex_init(&m, NULL);` then `pthread_mutex_lock(&m)` and `pthread_mutex_unlock(&m)`.
2. ```c
   pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
   long counter = 0;

   void *worker(void *arg) {
       for (int i = 0; i < 1000; i++) {
           pthread_mutex_lock(&lock);
           counter++;
           pthread_mutex_unlock(&lock);
       }
       return NULL;
   }
   ```
3. The lock stays taken, and all other threads block forever. It is a deadlock caused by a missing `unlock`.

**Marking criteria:** Marks for init and lock/unlock. Full marks require mentioning the consequence of a missing unlock.

### 5.10 Condition variable (`s10`)

**Answer**
1. A wait object for a predicate becoming true. It must be used with a mutex because the predicate is shared state - without a mutex the predicate can change between the check and the `wait`.
2. Without a mutex there is a race between checking the predicate and going to sleep, which gives a lost wakeup.
3. Because a CV remembers nothing. A signal to a CV with no waiting threads is lost. A semaphore remembers it in the counter.

**Marking criteria:** Marks for "predicate". Full marks require the distinction from a semaphore.

### 5.11 wait, signal and broadcast (`s11`)

**Answer**
1. `pthread_cond_wait(&cv, &mutex)` releases the mutex and sleeps. When it is woken it takes the mutex again before returning.
2. `signal` wakes one waiting thread. `broadcast` wakes all. You must use `broadcast` when several threads wait on different predicates on the same CV, or when the woken thread may not be able to proceed.
3. Because if it did not release the mutex, no one else could change the predicate, and the thread would sleep forever. If it released it non-atomically, the signal could arrive in between and be lost.

**Marking criteria:** Marks for the mutex being released. Full marks require the atomicity justification.

### 5.12 Mesa semantics and the while loop (`s12`)

**Answer**
1. Mesa: `signal` is a hint, and the woken thread must compete for the mutex and re-test the predicate. Hoare: the woken thread runs immediately.
2. ```c
   pthread_mutex_lock(&m);
   while (!predicate)
       pthread_cond_wait(&cv, &m);
   /* critical section */
   pthread_mutex_unlock(&m);
   ```
3. Because `if` tests only once. If the predicate became false again before the thread got the mutex (barging), or if the wakeup was spurious, the thread proceeds with a false predicate and corrupts the state.

**Marking criteria:** Marks for `while`. Full marks require explaining why `if` fails.

### 5.13 Lost wakeup (`s13`)

**Answer**
1. A signal sent in the window between the thread checking the predicate and going to sleep, and which is therefore lost.
2. Without a mutex: thread A checks `!ready` (true), gets preempted. Thread B sets `ready = 1` and signals. No one is waiting, so the signal is lost. Thread A continues and sleeps - forever.
3. The mutex makes check-and-sleep atomic with respect to signalling, because the signaller must take the same mutex to change the predicate. The order must be `lock`, then `while (!pred) wait`, because `wait` releases the mutex atomically with going to sleep.

**Marking criteria:** Marks for the window. Full marks require showing how the mutex closes it.

### 5.14 Spurious wakeup (`s14`)

**Answer**
1. That `wait` returns without anyone having signalled.
2. Because the predicate may have become false again, or because the wakeup was spurious. `while` re-tests and sleeps again if necessary.
3. Because it is cheaper to implement on some architectures, and because it is impossible to guarantee that a wakeup always stems from a signal when several threads share a CV.

**Marking criteria:** Marks for the definition. Full marks require saying that `while` handles it.

### 5.15 Semaphore (`s15`)

**Answer**
1. A counter with two atomic operations: P (wait) decrements and blocks if it goes negative, V (post) increments and wakes a waiter.
2. Start at 2. After three `wait`: 1, 0, and the third blocks. After one `post`: 0, and one waiter is woken.
3. Because they must be indivisible to work as a counter. If they were not, two threads could both see the value 1 and both enter.

**Marking criteria:** Marks for P and V. Full marks require tracing the value correctly.

### 5.16 Binary and counting semaphore (`s16`)

**Answer**
1. Binary: the value is 0 or 1. Counting: the value can be any non-negative number.
2. Initialise to 10. Each connection does `sem_wait`, and each completion does `sem_post`.
3. Because a binary semaphore has no ownership. Any thread can call `sem_post` and thereby "unlock" for another. That is useful for signalling but dangerous for mutual exclusion.

**Marking criteria:** Marks for initialising to 10. Full marks require the ownership justification.

### 5.17 Semaphore as a lock (`s17`)

**Answer**
1. 1.
2. ```c
   sem_t s;
   sem_init(&s, 0, 1);

   sem_wait(&s);
   /* critical section */
   sem_post(&s);
   ```
3. With a semaphore any thread can call `sem_post` and release the lock, including one that does not own it. With a mutex the owner must release.

**Marking criteria:** Marks for 1. Full marks require the ownership difference.

### 5.18 Monitor (`s18`)

**Answer**
1. An abstraction that packs mutex, condition variables and shared state into one object, so that locking happens automatically on entry to methods.
2. You cannot forget to lock or unlock, and you cannot use the wrong lock. The compiler enforces it.
3. Because it requires the compiler to insert the locking, that is, the language must have the concept built in. A library cannot guarantee that all methods lock.

**Marking criteria:** Marks for encapsulation. Full marks require saying that it is a language construct.

### 5.19 Producer and consumer (`s19`)

**Answer**
1. Producers put data into a buffer with limited space, consumers take it out. The producer must wait if the buffer is full, the consumer if it is empty.
2. ```c
   #define N 10
   int buf[N], in = 0, out = 0;
   sem_t empty, full;
   pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

   void init(void) { sem_init(&empty, 0, N); sem_init(&full, 0, 0); }

   void *producer(void *arg) {
       for (;;) {
           int item = produce();
           sem_wait(&empty);
           pthread_mutex_lock(&m);
           buf[in] = item; in = (in + 1) % N;
           pthread_mutex_unlock(&m);
           sem_post(&full);
       }
   }

   void *consumer(void *arg) {
       for (;;) {
           sem_wait(&full);
           pthread_mutex_lock(&m);
           int item = buf[out]; out = (out + 1) % N;
           pthread_mutex_unlock(&m);
           sem_post(&empty);
           consume(item);
       }
   }
   ```
3. `sem_wait(&empty)` must come first because it waits for space. If you swap them, the producer takes the mutex and waits for space while holding the mutex - then the consumer can never take the mutex to free space, and it deadlocks.

**Marking criteria:** Marks for two semaphores plus a mutex. Full marks require explaining why the order of `sem_wait` is critical.

### 5.20 Readers and writers (`s20`)

**Answer**
1. Many readers can read at once, but a writer must be alone. Variants: reader priority, writer priority, fair.
2. Writer priority gives the writer precedence, and readers arriving while a writer waits are blocked. Readers can then starve if writers arrive continuously.
3. Because the requirements conflict: readers want in at the same time, writers want to be alone, and both want not to wait. Any policy must choose who loses.

**Marking criteria:** Marks for the three variants. Full marks require explaining the starvation mechanism.

### 5.21 Barging (`s21`)

**Answer**
1. That a new thread takes the lock ahead of a thread that has just been woken but has not yet got the mutex.
2. Because the woken thread must compete for the mutex on equal terms with everyone else. If new threads keep arriving, the woken one may never win.
3. Because it is a consequence of Mesa semantics, which were chosen because they are simpler to implement and give better performance. The `while` loop makes barging harmless for correctness, but not for fairness.

**Marking criteria:** Marks for the definition. Full marks require the link to Mesa and `while`.

### 5.22 Why semaphores are harmful (`s22`)

**Answer**
1. Semaphores have no ownership and do not distinguish between "wait for an event" and "mutual exclusion". That makes them easy to misuse, and the mistakes are hard to see.
2. A thread can call `sem_post` on a semaphore it does not own, and thereby release a critical section for another. With a mutex that would be an error.
3. Because the problem is that the semaphore is *too general*. It can be used for two things that require different discipline, and nothing in the type or the API says which you mean. Mutex + CV expresses the intent explicitly.

**Marking criteria:** Marks for the lack of ownership. Full marks require saying that it is structural and not a discipline problem.

### 5.23 Optimising a critical section (`s23`)

**Answer**
1. Do all work that does not touch shared state outside the lock, and keep only the update itself inside.
2. ```c
   /* Before: the lock is held around the whole loop */
   pthread_mutex_lock(&lock);
   for (int i = 0; i < N; i++) counter += work(i);
   pthread_mutex_unlock(&lock);

   /* After: only the update is inside */
   long local = 0;
   for (int i = 0; i < N; i++) local += work(i);
   pthread_mutex_lock(&lock);
   counter += local;
   pthread_mutex_unlock(&lock);
   ```
3. Because the result is correct in both cases - it is just slower. The threads are serialised unnecessarily, so you get no parallelism.

**Marking criteria:** Marks for moving the work out. Full marks require saying that it is a performance bug and not a correctness bug.

---

## PART 6 - Multi-object, performance and deadlock

### 6.1 Lock contention (`a1`)

**Answer**
1. That many threads compete for the same lock, so the queue and the cache traffic become the bottleneck.
2. Because the lock serialises. When contention is high, all threads queue, and the critical section is executed sequentially no matter how many cores you have.
3. Because the bottleneck is the lock, not the CPU. More cores just give more threads waiting.

**Marking criteria:** Marks for the serialisation. Full marks require saying that more cores do not help.

### 6.2 Cache coherence (`a2`)

**Answer**
1. That all cores see one consistent copy of memory, despite each core having its own cache.
2. It must be invalidated or updated, depending on the protocol (MESI).
3. Because each invalidation is a message on a shared bus. Even though the data is small, it is the messages that cost.

**Marking criteria:** Marks for "one copy". Full marks require mentioning invalidation.

### 6.3 False sharing (`a3`)

**Answer**
1. That two variables lie on the same cache line, so the cores believe they share data when they actually do not.
2. Because an `int` is 4 bytes and the cache line is 64 bytes. Both variables lie in the same line, so every write invalidates the other's copy.
3. By padding each variable to its own cache line, for example with `alignas(64)`. Then they no longer lie on the same line, and the invalidations disappear.

**Marking criteria:** Marks for "same cache line". Full marks require mentioning the padding fix.

### 6.4 Memory ordering and barriers (`a4`)

**Answer**
1. An instruction that prevents memory accesses from being reordered across the barrier.
2. Because it only sees dependencies through data, not through synchronisation. Two writes to different addresses look independent, even though the program requires one to happen before the other.
3. Because on one core the observation of memory is always in program order. On several cores each core can see a different order, and then you must state explicitly which order is required.

**Marking criteria:** Marks for reordering. Full marks require saying that the problem is multicore-specific.

### 6.5 Fine-grained and coarse-grained locking (`a5`)

**Answer**
1. Coarse-grained: one lock for the whole structure. Fine-grained: one lock per part.
2. One lock per bucket. Threads that hash to different buckets can work at the same time.
3. Because you can now take several locks in one operation (for example during resizing), and then you must watch the order. With one lock deadlock is impossible.

**Marking criteria:** Marks for one lock per bucket. Full marks require the deadlock link.

### 6.6 Lock ordering and hierarchy (`a6`)

**Answer**
1. All threads take locks in the same global order. It works because it makes circular waiting impossible - you cannot have a cycle if all edges go in increasing order.
2. Thread 1 takes A then B. Thread 2 takes B then A. Thread 1 holds A and waits for B, thread 2 holds B and waits for A. Fix: let both take A before B.
3. Because it requires all developers to know and follow the order, including in libraries they do not own. Nothing enforces it at runtime.

**Marking criteria:** Marks for the cycle being broken. Full marks require saying that it is hard to enforce.

### 6.7 MCS lock (`a7`)

**Answer**
1. Each waiting thread puts its own node in a queue and spins on its own node. When the predecessor releases the lock, it sets a flag in the successor's node.
2. Because if everyone spins on the same variable, every release invalidates all the cores' cache lines at once. If each spins on its own node, only one core gets an invalidation.
3. Because an ordinary spinlock gives $O(n)$ invalidations per release (all $n$ waiters must reload), while MCS gives $O(1)$ (only the successor).

**Marking criteria:** Marks for the queue. Full marks require the $O(1)$ versus $O(n)$ justification.

### 6.8 RCU (`a8`)

**Answer**
1. Readers do not lock. The writer makes a copy, modifies it, and publishes it atomically by switching the pointer. The old copy is freed only after a "grace period" in which all readers that could have seen it are done.
2. One.
3. Because the readers never block, so the read cost is almost zero. But the writer must copy the whole structure and wait for a grace period, which is expensive. With many writers the cost becomes dominant.

**Marking criteria:** Marks for "one writer". Full marks require explaining why readers must be many.

### 6.9 Deadlock (`a9`)

**Answer**
1. A state in which a set of processes wait for each other in a cycle, so none can proceed.
2. Thread 1 takes A, thread 2 takes B, thread 1 waits for B, thread 2 waits for A.
3. Because it arises from the *interaction* between processes, not from one process alone. Each process does something that is correct in isolation.

**Marking criteria:** Marks for the cycle. Full marks require saying that it is an interaction problem.

### 6.10 Coffman's four conditions (`a10`)

**Answer**
1. **Mutual exclusion:** the resource can be held by only one. **Hold and wait:** a process holds one resource and waits for another. **No preemption:** the resource cannot be taken by force. **Circular wait:** there is a cycle of waiting processes.
2. Circular wait.
3. Because if one of them does not hold, the cycle cannot close. Without hold-and-wait no one can hold anything while waiting; without circular wait there is no cycle.

**Marking criteria:** Marks for all four. Full marks require saying that all must hold at once.

### 6.11 Prevention (`a11`)

**Answer**
1. Removing one of the four conditions structurally, so that deadlock becomes impossible.
2. Mutual exclusion: make the resource shareable where possible. Hold and wait: require all resources to be taken at once. No preemption: take the resource from a blocked process. Circular wait: global lock order.
3. Because every measure costs. All-at-once reduces utilisation, preemption requires the state to be restorable, and lock ordering is hard to enforce.

**Marking criteria:** Marks for one measure per condition. Full marks require the cost consideration.

### 6.12 Avoidance and Banker's algorithm (`a12`)

**Answer**
1. Refusing a request that would lead to an unsafe state. Banker's requires each process to declare its maximum need in advance.
2. Because it is not enough that the resources exist now - they must also be enough for everyone to complete in some order. If the state is unsafe, a later request can lock the system.
3. Because it requires advance knowledge of the maximum need, which is rarely known. And because it is conservative: it refuses requests that would have worked out.

**Marking criteria:** Marks for "unsafe state". Full marks require saying that advance knowledge is the precondition.

### 6.13 Detection and recovery (`a13`)

**Answer**
1. By building a wait-for-graph and looking for cycles, or by the reduction algorithm.
2. Reduction: remove all processes that can complete with the available resources, release their resources, and repeat. If any remain at the end, they are deadlocked.
3. Because you must choose which processes to sacrifice, and roll them back to a consistent point. That requires the state to be saved, and that the rollback does not destroy anything else.

**Marking criteria:** Marks for the wait-for-graph. Full marks require mentioning rollback.

### 6.14 Safe state (`a14`)

**Answer**
1. A state in which there is at least one sequence in which all processes can complete.
2. Because an unsafe state is not a deadlock - it is only a state in which deadlock *can* arise if everyone makes their worst choice. A deadlock is an unsafe state in which it has already happened.
3. Because it is the only way to guarantee that deadlock never arises without knowing the future. The price is that some requests are refused unnecessarily.

**Marking criteria:** Marks for "a sequence exists". Full marks require the distinction from deadlock.

### 6.15 Starvation and livelock (`a15`)

**Answer**
1. **Starvation:** a process never gets the resource, but the system makes progress. **Livelock:** the processes change state all the time without anyone making real progress. **Deadlock:** no one changes state, everyone waits.
2. Two threads that both detect a conflict, both give up the lock, and both try again at the same time - forever.
3. Because the CPU is busy and the system looks active. A deadlock is visible as zero CPU usage; a livelock looks like work.

**Marking criteria:** Marks for the distinction. Full marks require saying that livelock is harder to detect.

### 6.16 Priority inversion and inheritance (`a16`)

**Answer**
1. A high priority is blocked indirectly by a low priority, because a medium priority takes the CPU.
2. Mars Pathfinder: a low-priority thread held a lock, a high-priority thread waited for it, and a medium-priority thread ran instead. The solution was priority inheritance: the low one inherited the high priority while it held the lock.
3. Because the low one can then not be preempted by medium priorities, so it gets out of the critical section. The cost is that priorities change dynamically, which makes scheduling more complex and can give chain effects.

**Marking criteria:** Marks for the definition. Full marks require mentioning Mars Pathfinder or a similar concrete case.

### 6.17 Fixing a semaphore deadlock (`a17`)

**Answer**
1. The producer takes `semP` then `semC`, the consumer takes `semC` then `semP`. That is circular wait.
2. Let both take the semaphores in the same order:
   ```c
   /* Producer */
   sem_wait(&semP);
   sem_wait(&semC);
   /* critical section */
   sem_post(&semC);
   sem_post(&semP);

   /* Consumer - same order */
   sem_wait(&semP);
   sem_wait(&semC);
   /* critical section */
   sem_post(&semC);
   sem_post(&semP);
   ```
3. Because it removes circular wait, which is the one of Coffman's conditions. Without a cycle, deadlock cannot arise.

**Marking criteria:** Marks for swapping the order. Full marks require linking it to circular wait.

---

## PART 7 - Scheduling

### 7.1 Scheduler and dispatcher (`c1`)

**Answer**
1. The scheduler picks the next thread from the queue. The dispatcher performs the switch itself.
2. The dispatcher.
3. Because it is a perfect example of policy (scheduler) and mechanism (dispatcher). You can change the scheduling policy without changing the dispatcher.

**Marking criteria:** Marks for the distinction. Full marks require the policy/mechanism link.

### 7.2 Metrics (`c2`)

**Answer**
1. **Response:** time from the job being ready to its first CPU allocation. **Turnaround:** time from submission to completion. **Wait:** total time in the queue. **Throughput:** completed jobs per unit time. **Fairness:** how evenly CPU time is shared.
2. Response = 2. Turnaround = 10. Wait = 10 - 8 = 2 (assuming the job needed 8 time units).
3. Because they measure different things. Response is prioritised in interactive systems, turnaround in batch systems, throughput in servers. You cannot optimise all at once.

**Marking criteria:** Marks for all five definitions. Full marks require saying that they conflict.

### 7.3 FIFO and FCFS (`c3`)

**Answer**
1. Jobs run in arrival order and are not interrupted.
2. Response: 0, 20, 21. Average = 41/3 ≈ **13.67**.
3. Because turnaround depends only on total time, not on the order, when all arrive at the same time. Response depends strongly on the order, and FIFO does not consider length.

**Marking criteria:** Marks for the computation. Full marks require saying that turnaround is order-independent.

### 7.4 The convoy effect (`c4`)

**Answer**
1. That a long job ahead of many short ones delays all the short ones.
2. Jobs 100, 1, 1, 1 in FIFO: response 0, 100, 101, 102. Average 75.75. With SJF: 0, 1, 2, 3. Average 1.5.
3. Because I/O-heavy jobs keep ending up behind CPU-heavy jobs in the queue, so the I/O device sits idle while the CPU works and vice versa.

**Marking criteria:** Marks for the numbers. Full marks require the I/O link.

### 7.5 SJF (`c5`)

**Answer**
1. The shortest job runs first. It assumes the job length is known in advance.
2. Jobs 100, 5, 5, 5:
   - FIFO: response 0, 100, 105, 110 → average **78.75**.
   - SJF: response 0, 5, 10, 15 → average **7.5**.
3. Because swapping two jobs so that the short one comes first always reduces the sum of waiting times. But the job length is not known in practice - which is why we use MLFQ, which approximates it by demoting jobs that use a lot of CPU.

**Marking criteria:** Marks for both computations. Full marks require saying that SJF is optimal *and* not directly implementable.

### 7.6 STCF (`c6`)

**Answer**
1. STCF is preemptive SJF: a new shorter job interrupts the running one.
2. Because it always runs the job with the least work left, and that minimises the sum of completion times.
3. Because a long job can be interrupted by a stream of new short jobs and never complete.

**Marking criteria:** Marks for "preemptive SJF". Full marks require the starvation scenario.

### 7.7 Round robin (`c7`)

**Answer**
1. Each job gets a fixed time quantum, then goes to the back of the queue.
2. Jobs 20, 1, 5, 2 with quantum 2. Timeline:

   | Time | Job | Note |
   |---|---|---|
   | 0-2 | J1 | 18 left |
   | 2-3 | J2 | done |
   | 3-5 | J3 | 3 left |
   | 5-7 | J4 | done |
   | 7-9 | J1 | 16 left |
   | 9-11 | J3 | 1 left |
   | 11-13 | J1 | 14 left |
   | 13-14 | J3 | done |
   | 14-28 | J1 | done |

   - Response: J1=0, J2=2, J3=3, J4=5 → average **2.5**.
   - Turnaround: J1=28, J2=3, J3=14, J4=7 → sum 52 → average **13**.
   - Wait: J1=8, J2=2, J3=9, J4=5 → sum 24 → average **6**.
3. Because RR gives everyone an early chance (good response) but interrupts jobs that could have finished (poor turnaround).

**Marking criteria:** Marks for the timeline. Full marks require all three metrics. This is the same question as the 2023 exam, where the key is 2.50 / 13.00 / 6.00.

### 7.8 The significance of the time quantum (`c8`)

**Answer**
1. As the quantum increases, overhead falls and response gets worse.
2. Quantum → infinity: RR becomes FIFO. Quantum → zero: overhead dominates completely, and the system spends all its time on context switches.
3. The optimal quantum is where the context switch cost is small relative to the quantum, while the quantum is small enough that interactive jobs get a response. Typically 1-100 ms.

**Marking criteria:** Marks for both directions. Full marks require mentioning the upper and lower bound.

### 7.9 Priority queue (`c9`)

**Answer**
1. The highest priority runs first.
2. Because a low-priority thread would otherwise never get the CPU if higher priorities keep arriving. Aging increases the priority with waiting time.
3. Because a user process with high priority can starve system services, and because a malicious process can set its own priority high.

**Marking criteria:** Marks for aging. Full marks require mentioning starvation.

### 7.10 MLFQ (`c10`)

**Answer**
1. Several queues with different priorities. New jobs start at the top. If a job uses the whole quantum it is moved down. If it gives up the CPU it stays. Aging moves jobs up.
2. Because an interactive job that gives up the CPU before the quantum is used is not punished - it stays in its queue. Only CPU-heavy jobs are demoted.
3. Because it demotes jobs that use a lot of CPU and therefore behave like long jobs, and lets short jobs stay at the top. It is an empirical approximation to SJF.

**Marking criteria:** Marks for demotion and aging. Full marks require the SJF link.

### 7.11 Multiprocessor scheduling (`c11`)

**Answer**
1. Global queue: one queue for all cores. Per-core queue: each core has its own.
2. Work stealing: an idle core takes a thread from the tail of another core's queue. It is needed because per-core queues can become unevenly loaded.
3. Because load balancing wants to move threads to idle cores, while cache affinity wants to keep them where the cache is warm. You cannot do both optimally.

**Marking criteria:** Marks for work stealing. Full marks require the conflict between balancing and affinity.

### 7.12 Cache affinity (`c12`)

**Answer**
1. That a thread preferably runs on the same core as last time, so the cache is warm.
2. Because migration flushes the old core's cache of the thread's data, and the new one must reload everything.
3. Because you must choose between using all cores evenly and preserving warm caches. Most schedulers choose affinity unless the imbalance is large.

**Marking criteria:** Marks for "warm cache". Full marks require the trade-off.

### 7.13 Real-time scheduling (`c13`)

**Answer**
1. Rate Monotonic: shortest period gets the highest priority, static. EDF: shortest absolute deadline first, dynamic.
2. Because EDF always runs the job under the most pressure, and that is proven optimal when utilisation is at most 1.
3. Because static priorities can be decided once and require no computation at each switch. EDF must sort by deadline all the time.

**Marking criteria:** Marks for the distinction. Full marks require saying that EDF is optimal.

### 7.14 Computing an RR schedule (`c14`)

**Answer**
1. Make a table with time, job and remaining time, and track the queue manually.
2. Jobs 20, 1, 5, 2 with quantum 5:

   | Time | Job | Note |
   |---|---|---|
   | 0-5 | J1 | 15 left |
   | 5-6 | J2 | done |
   | 6-11 | J3 | done |
   | 11-13 | J4 | done |
   | 13-18 | J1 | 10 left |
   | 18-23 | J1 | 5 left |
   | 23-28 | J1 | done |

   - Response: 0, 5, 6, 11 → average **5.5**.
   - Turnaround: 28, 6, 11, 13 → sum 58 → average **14.5**.
   - Wait: 8, 5, 6, 11 → sum 30 → average **7.5**.
3. Because a larger quantum gives fewer interruptions, so short jobs finish sooner (better turnaround) but must wait longer for their first run (worse response). The 2023 exam key is 5.50 / 14.50 / 7.50.

**Marking criteria:** Marks for the timeline. Full marks require all three metrics and the comparison with quantum 2.

---

## PART 8 - Address translation

### 8.1 Virtual and physical address (`m1`)

**Answer**
1. A virtual address is what the program sees and uses. A physical address is the address in RAM.
2. Because each process has its own page table, so the same virtual address maps to different physical frames.
3. Because it hides the physical frames and gives the process a contiguous illusion. It is the same principle as the file abstraction.

**Marking criteria:** Marks for the distinction. Full marks require saying that the page table is what makes them differ.

### 8.2 MMU (`m2`)

**Answer**
1. The MMU is the hardware that translates virtual to physical addresses on every memory access. It sits between the CPU and the memory bus.
2. The MMU raises a page fault (exception), and the kernel handles it.
3. Because the translation happens on every single memory access. Software would turn every access into several accesses.

**Marking criteria:** Marks for "on every access". Full marks require saying that it must be hardware for performance.

### 8.3 Base and bounds (`m3`)

**Answer**
1. Each process has a base register and a bound register. Physical address = virtual address + base, and the address must be less than the bound.
2. Virtual addresses 0 to 499.
3. Because each process gets its own, non-overlapping region. There is no mechanism for two processes to point at the same physical page.

**Marking criteria:** Marks for the formula. Full marks require saying that sharing is impossible.

### 8.4 Limitations of base and bounds (`m4`)

**Answer**
1. No sharing, non-expandable heap and stack, internal fragmentation, and the whole process must be contiguous.
2. Because the heap must grow into free space, but the region is fixed by the bound. To grow, the whole process must be moved.
3. Because free space between processes cannot be used by others, even if it is large enough in total.

**Marking criteria:** Marks for at least three. Full marks require explaining why the heap cannot grow.

### 8.5 Segmentation (`m5`)

**Answer**
1. The address space is divided into logical segments (text, data, stack), and each segment has its own base and bound pair.
2. Because each segment has its own rights, and two processes can share a segment by pointing at the same base.
3. Because the segments must still be contiguous in physical memory, so you get external fragmentation between segments.

**Marking criteria:** Marks for "one pair per segment". Full marks require saying that fragmentation remains.

### 8.6 Segment table (`m6`)

**Answer**
1. Base, length and rights per segment.
2. Yes, because 150 - 90 = 60, which is less than the length 100.
3. Because the base alone does not say how large the segment is. Without the length an address could point into another segment.

**Marking criteria:** Marks for the length being checked. Full marks require the justification.

### 8.7 Paging (`m7`)

**Answer**
1. Virtual and physical memory are divided into equal-sized pages and frames. A page can lie in an arbitrary frame.
2. Because the page table maps each page to a frame, regardless of placement.
3. Because paging eliminates external fragmentation (all frames are the same size), but a page that is not full uses a whole frame - that is internal fragmentation.

**Marking criteria:** Marks for "equal-sized". Full marks require the external/internal fragmentation distinction.

### 8.8 Page and frame (`m8`)

**Answer**
1. A page is the virtual unit, a frame the physical one.
2. Because the offset must be the same in both - otherwise you would have to recompute the offset, and the whole point of simple translation disappears.
3. Because the offset can then be extracted with a bitmask instead of a division.

**Marking criteria:** Marks for "same size". Full marks require the offset justification.

### 8.9 Address decomposition (`m9`)

**Answer**
1. VPN = address / page size, offset = address mod page size.
2. 1000 / 256 = 3 (integer division), offset = 1000 - 3·256 = 1000 - 768 = **232**. So VPN 3, offset 232.
3. Because the page and the frame have the same size, so the position inside the page is the same.

**Marking criteria:** Marks for VPN 3 and offset 232. Full marks require showing the working.

### 8.10 Page table and PTE (`m10`)

**Answer**
1. PFN, present bit, dirty bit, reference bit and rights (read/write/execute).
2. That the page is not in physical memory. An access gives a page fault.
3. Because dirty says whether the page must be written back on eviction, and reference says whether it has been used recently (the basis for LRU and clock).

**Marking criteria:** Marks for PFN and present. Full marks require explaining dirty and reference.

### 8.11 Physical address (`m11`)

**Answer**
1. Physical address = PFN · page size + offset.
2. 6 · 256 + 234 = 1536 + 234 = **1770**.
3. Because the PFN is a *frame number*, not a byte address. You must multiply by the page size to get the start address of the frame.

**Marking criteria:** Marks for 1770. Full marks require showing that you multiply the PFN by the page size.

### 8.12 Multi-level page table (`m12`)

**Answer**
1. The VPN is split into pieces, one per level. Each level points to the next level's table, and the last level gives the PFN.
2. Because you only allocate second-level tables for the regions actually in use. A single-level table must cover the whole address space.
3. Because each lookup now requires several memory accesses - one per level.

**Marking criteria:** Marks for the space saving. Full marks require mentioning that the lookup becomes more expensive.

### 8.13 Page table size (`m13`)

**Answer**
1. Offset = log₂(page size). VPN bits = virtual bits - offset bits. Number of pages = 2^VPN bits.
2. 256-byte pages give 8 offset bits. 20 - 8 = 12 VPN bits. Number of pages = 2¹² = **4096**. Virtual address space = 2²⁰ = **1 MB**.
3. 16 KB pages give 14 offset bits. 36 - 14 = 22 VPN bits. Two levels give 11 bits each → 2¹¹ = **2048 entries per table**.

**Marking criteria:** Marks for 4096 and 1 MB. Full marks require computing the two-level case correctly. This is the same arithmetic as the 2025 exam, where the key is 4096, 8 bits, 1M, and 2048.

### 8.14 Inverted page table (`m14`)

**Answer**
1. One entry per physical frame, with which process and which virtual page lies there.
2. Because the size depends on physical memory, not on the number of processes or the address space size.
3. Because you must search the table to find the right entry - there is no direct index from the VPN.

**Marking criteria:** Marks for "one per frame". Full marks require saying that the lookup becomes a search.

### 8.15 TLB (`m15`)

**Answer**
1. A small, fully associative cache for address translations.
2. Without a TLB: one access for the PTE plus one for the data (two accesses). With a TLB hit: only one access.
3. Because every TLB miss costs an extra memory access per level in the page table. If the hit rate is low, every access becomes several times more expensive.

**Marking criteria:** Marks for "cache for translations". Full marks require computing the cost with and without.

### 8.16 TLB flush on switch (`m16`)

**Answer**
1. Because the entries are process-specific - a VPN from process A points to a different frame than the same VPN in process B.
2. An ASID is a process identifier stored with the TLB entry, so you can have entries from several processes at once.
3. Because you must flush the whole TLB, and then get a period with many TLB misses until it is warmed up again.

**Marking criteria:** Marks for "process-specific". Full marks require the ASID solution.

### 8.17 Page fault (`m17`)

**Answer**
1. (a) The MMU finds present bit = 0, (b) exception, (c) the kernel finds a free frame or evicts a page, (d) fetches the page from disk, (e) updates the PTE, (f) re-executes the instruction.
2. Then the kernel sends `SIGSEGV` to the process, which dies.
3. Because the instruction was not completed - it failed midway. The kernel must resume it from the beginning.

**Marking criteria:** Marks for all the steps. Full marks require saying that the instruction is re-executed.

### 8.18 Demand paging (`m18`)

**Answer**
1. Pages are loaded only when they are referenced, not at startup.
2. Because only the pages actually used are loaded. A large program rarely uses the whole text segment.
3. Because every page fault costs a disk access. If the access pattern is poor there are many page faults, and then it is better to load everything sequentially.

**Marking criteria:** Marks for "loaded on demand". Full marks require mentioning that it can be worse with poor locality.

### 8.19 Copy-on-write (`m19`)

**Answer**
1. Pages are shared read-only between parent and child. On the first write the writing process takes a page fault, and the kernel copies the page.
2. Because `fork()` then avoids copying the whole address space. Only the pages actually written are copied.
3. Because if the page were writable, the child would write directly into the parent's memory. Read-only is what triggers the fault that gives the copy.

**Marking criteria:** Marks for "copied on the first write". Full marks require saying that read-only is the mechanism.

### 8.20 Zero-on-reference (`m20`)

**Answer**
1. That a page is zeroed only when it is referenced, not when it is allocated.
2. Because a process cannot read the remains of another's data. Without zeroing, a new page would contain old data.
3. Because you avoid zeroing pages that are never used. Allocation becomes cheaper, and security is the same.

**Marking criteria:** Marks for "on the first reference". Full marks require the security justification.

### 8.21 Protection bits (`m21`)

**Answer**
1. Valid (is the page in memory), dirty (has it been written), reference (has it been used), and rights (read/write/execute).
2. Read and execute, not write.
3. Because an attacker could then write code into the heap and jump to it. Without execute permission on the heap the attacker must use ROP.

**Marking criteria:** Marks for the bits. Full marks require saying that the heap must not be executable.

### 8.22 ASLR (`m22`)

**Answer**
1. Address Space Layout Randomization: the placement of stack, heap, libraries and text is randomised on each run.
2. Stack, heap, shared libraries and (with PIE) the text segment.
3. Because 32-bit has only 2³² addresses, and the entropy is so low that an attacker can brute-force with a few attempts. On 64-bit the space is so large that it is not practical.

**Marking criteria:** Marks for what is randomised. Full marks require the 32-bit weakness.

### 8.23 Software protection (`m23`)

**Answer**
1. Because the user can supply a pointer to kernel memory, to another process, or to an address that is changed between validation and use.
2. It validates that the pointer lies in the user's address space and copies the data into the kernel's buffer in one operation.
3. Because an unvalidated pointer gives an attacker arbitrary read and write in kernel mode.

**Marking criteria:** Marks for validation. Full marks require mentioning TOCTOU.

### 8.24 Segmented paging (`m24`)

**Answer**
1. The address space is divided into segments, and each segment consists of pages. The segment table points to a page table per segment.
2. Because paging alone gives all the functionality, and segmentation adds overhead without giving anything extra on x86-64. The segment registers are used only for thread-local storage.
3. You get logical division and rights per segment, combined with paging's flexible placement.

**Marking criteria:** Marks for the combination. Full marks require saying that x86-64 uses almost only paging.

---

## PART 9 - Caching and virtual memory

### 9.1 The cache principle (`v1`)

**Answer**
1. A small and fast copy of data that is used often. It builds on the access pattern having locality.
2. Because it is a trade-off between hit rate and hit time. A large cache is slow; a small one is fast but has a low hit rate. Several levels give both.
3. Because without locality every access would be a miss, and the cache would only add overhead.

**Marking criteria:** Marks for locality. Full marks require saying that the cache is worthless without locality.

### 9.2 Temporal locality (`v2`)

**Answer**
1. That what was used recently is likely to be used again soon.
2. ```c
   for (int i = 0; i < 1000; i++)
       sum += x;   /* the same x every time */
   ```
3. Because `x` is loaded into the cache once and stays there.

**Marking criteria:** Marks for the definition. Full marks require a code example.

### 9.3 Spatial locality (`v3`)

**Answer**
1. That what lies near something recently used is likely to be used soon.
2. Because the elements lie next to each other, so one cache line covers several elements.
3. Because row-wise traversal uses the whole cache line, while column-wise traversal skips whole rows and therefore gets one miss per element.

**Marking criteria:** Marks for the definition. Full marks require the row-wise/column-wise example.

### 9.4 The memory hierarchy (`v4`)

**Answer**
1. Register (bytes, <1 ns), L1 (32-64 KB, ~1 ns), L2 (256 KB-1 MB, ~4 ns), L3 (8-32 MB, ~15 ns), RAM (GB, ~100 ns), SSD (TB, ~100 µs), disk (TB, ~10 ms).
2. Because most accesses hit the small and fast level, and only a few go all the way down.
3. Because a higher hit rate requires more space, which requires slower technology. You cannot have both.

**Marking criteria:** Marks for the right order of magnitude. Full marks require the trade-off.

### 9.5 Cache line (`v5`)

**Answer**
1. The smallest unit moved between levels, typically 64 bytes.
2. Because spatial locality means the neighbours are likely needed soon. Fetching 64 bytes costs almost the same as 4.
3. Because a large line fetches more unused data (more bandwidth) and gives fewer lines for the same space (more conflict).

**Marking criteria:** Marks for 64 bytes. Full marks require saying that it both helps and hurts.

### 9.6 Hit and miss (`v6`)

**Answer**
1. Hit: the data is in the cache. Miss: it must be fetched. Three types of miss: **compulsory** (first access), **conflict** (collision in the set), **capacity** (the cache is too small).
2. First access → compulsory. Collision → conflict. After eviction → capacity (or conflict, depending on the cause).
3. Because they have different fixes: compulsory cannot be avoided, conflict is fixed with higher associativity, capacity is fixed only with a larger cache.

**Marking criteria:** Marks for the three types. Full marks require linking type to fix.

### 9.7 Direct-mapped cache (`v7`)

**Answer**
1. Each address has exactly one slot, determined by the index bits.
2. Because the index is the same, so they compete for the same slot.
3. Because it requires only one comparison and no replacement policy, but two addresses with the same index keep evicting each other.

**Marking criteria:** Marks for "one slot". Full marks require the conflict problem.

### 9.8 Set-associative cache (`v8`)

**Answer**
1. Each address can lie in one set with N ways. The index selects the set, and the tag is compared with all N ways.
2. Because it gives almost the same hit rate as fully associative but with only N comparisons. 8 ways covers most conflicts.
3. Because more ways give more comparisons and a larger multiplexer, which increases the hit time.

**Marking criteria:** Marks for "N ways". Full marks require the trade-off.

### 9.9 Fully associative cache (`v9`)

**Answer**
1. A block can lie anywhere, and the tag is compared with all lines in parallel.
2. Because the TLB is small (32-512 entries), so parallel comparison is manageable. L1 is larger and must be faster.
3. Because you must compare with all lines at once, which requires a large comparator bank.

**Marking criteria:** Marks for "anywhere". Full marks require saying that the search is expensive.

### 9.10 Cache address decomposition (`v10`)

**Answer**
1. Offset = log₂(line size). Index = log₂(number of sets). Tag = the rest.
2. 64-byte lines give 6 offset bits. 256 sets give 8 index bits. Tag = the rest of the address.
3. Because the index points at the set without comparing anything, and the tag is what determines whether it is the right block.

**Marking criteria:** Marks for the three parts. Full marks require computing the bits correctly.

### 9.11 Replacement policy (`v11`)

**Answer**
1. **MIN:** evict the one used furthest in the future. **LRU:** evict the one used least recently. **FIFO:** evict the one that came in first. **Random:** evict at random. **Clock:** approximately LRU with a reference bit and a circular pointer.
2. Because it requires knowledge of the future.
3. Because LRU captures actual use, while FIFO only looks at age. But LRU requires every access to update a list, which is expensive in hardware.

**Marking criteria:** Marks for all five. Full marks require saying why MIN is not implementable.

### 9.12 Belady's anomaly (`v12`)

**Answer**
1. That FIFO can get *more* page faults when the number of frames increases.
2. Because FIFO is not a stack algorithm - the set of pages in memory with $n$ frames is not a subset of the set with $n+1$ frames. LRU is a stack algorithm and therefore cannot be hit.
3. That more cache is not always better, and that you cannot assume monotonic performance when sizing.

**Marking criteria:** Marks for the definition. Full marks require saying that LRU is not hit.

### 9.13 Stack algorithms (`v13`)

**Answer**
1. An algorithm where the set of pages in memory with $n$ frames is always a subset of the set with $n+1$ frames.
2. Yes. LRU evicts the least recently used, and with more frames it is always the same or a more recent one that is evicted.
3. Because you can then measure the hit rate for one cache size and derive it for all smaller sizes.

**Marking criteria:** Marks for the subset property. Full marks require saying that LRU is a stack algorithm.

### 9.14 Write-through and write-back (`v14`)

**Answer**
1. Write-through writes to the level below immediately. Write-back writes only when the line is evicted.
2. Write-back, because it must know whether the line has been changed since it was fetched.
3. Because write-back coalesces several writes to the same line, but the data lies only in the cache - on a power failure it is lost.

**Marking criteria:** Marks for the distinction. Full marks require the dirty bit link.

### 9.15 Working set (`v15`)

**Answer**
1. The set of pages a process actually uses in a time window.
2. Because a process uses different pages in different phases. A short window gives a small working set, a long one gives a larger one.
3. Because the sum of the working sets of all processes says how much RAM you need to avoid thrashing.

**Marking criteria:** Marks for "in a time window". Full marks require linking it to thrashing.

### 9.16 Thrashing (`v16`)

**Answer**
1. That the system spends all its time on page faults and swapping because it has too few frames per process.
2. High disk activity, low CPU utilisation, and long response time.
3. Because more processes mean fewer frames per process, which makes the working set larger than what fits. Then it thrashes even more.

**Marking criteria:** Marks for "all time on page faults". Full marks require saying that more multiprogramming makes it worse.

### 9.17 Page fault rate (`v17`)

**Answer**
1. The number of page faults divided by the number of references.
2. 10/100 = **0.1**, that is 10 %.
3. Because the number of page faults depends on how long the run is. The rate makes it possible to compare different runs and different policies.

**Marking criteria:** Marks for 0.1. Full marks require saying why the rate is better.

### 9.18 Computing MIN, FIFO and LRU (`v18`)

**Answer**
1. Make a table with three frames, go through the references one by one, and mark each page fault.
2. Reference string `A B C A D B E F A C D`, 3 frames:

   **MIN (optimal):**
   | Ref | Frames | Fault? |
   |---|---|---|
   | A | A, -, - | yes |
   | B | A, B, - | yes |
   | C | A, B, C | yes |
   | A | A, B, C | no |
   | D | A, B, D (C evicted, used furthest away) | yes |
   | B | A, B, D | no |
   | E | A, D, E (B evicted, never used again) | yes |
   | F | A, D, F (E evicted, never used again) | yes |
   | A | A, D, F | no |
   | C | A, D, C (F evicted, never used again) | yes |
   | D | A, D, C | no |

   **MIN = 7 page faults.**

   **FIFO:**
   | Ref | Frames | Fault? |
   |---|---|---|
   | A | A, -, - | yes |
   | B | A, B, - | yes |
   | C | A, B, C | yes |
   | A | A, B, C | no |
   | D | B, C, D (A evicted) | yes |
   | B | B, C, D | no |
   | E | C, D, E (B evicted) | yes |
   | F | D, E, F (C evicted) | yes |
   | A | E, F, A (D evicted) | yes |
   | C | F, A, C (E evicted) | yes |
   | D | A, C, D (F evicted) | yes |

   **FIFO = 9 page faults.**

   **LRU:**
   | Ref | Frames | Fault? |
   |---|---|---|
   | A | A, -, - | yes |
   | B | A, B, - | yes |
   | C | A, B, C | yes |
   | A | A, B, C | no |
   | D | B, C, D (A evicted) | yes |
   | B | B, C, D | no |
   | E | C, D, E (B evicted) | yes |
   | F | D, E, F (C evicted) | yes |
   | A | E, F, A (D evicted) | yes |
   | C | F, A, C (E evicted) | yes |
   | D | A, C, D (F evicted) | yes |

   **LRU = 10 page faults.**

3. MIN gives the fewest because it knows the future. FIFO can give more than LRU because it evicts a page that was just used, simply because it came in early.

**Marking criteria:** Marks for the right method. Full marks require 7, 9 and 10. These are exactly the same numbers as the 2025 exam.

### 9.19 Memory-mapped files (`v19`)

**Answer**
1. `mmap()` maps a file into the address space, so reading and writing happen via ordinary memory accesses.
2. Because you avoid a system call per read - the page is fetched on a page fault and stays in the page cache.
3. Because every page fault costs a disk access. For sequential reading, `read()` with large buffers is often just as fast, and `mmap` gives more page faults.

**Marking criteria:** Marks for "maps the file in". Full marks require saying that it is not always faster.

### 9.20 Page cache and buffer cache (`v20`)

**Answer**
1. The kernel's cache of disk blocks in free RAM.
2. Because the second read hits the cache and avoids the disk.
3. Because `write()` only copies to the page cache. The data is not on disk until `fsync()` or the writeback happens.

**Marking criteria:** Marks for "cache of disk blocks". Full marks require saying that `write` is not `fsync`.

### 9.21 Swap (`v21`)

**Answer**
1. An area on disk where pages that do not fit in RAM are stored.
2. Because demand paging requires that a page which is evicted has somewhere to live. Without swap you can only evict clean pages.
3. Better because random reads are much faster on an SSD. Worse because every write wears the cells, and because SSDs have limited write endurance.

**Marking criteria:** Marks for the definition. Full marks require the SSD trade-off.

---

## PART 10 - Storage and file systems

### 10.1 Persistence (`f1`)

**Answer**
1. That data survives the loss of power. It is hard because writes can be interrupted midway, and because several writes must happen in the right order.
2. Because RAM is volatile - it loses its contents without power.
3. Because a crash between two writes can leave the structure inconsistent. If you write the inode first and the data afterwards, the inode can point at garbage.

**Marking criteria:** Marks for "survives power loss". Full marks require the ordering problem.

### 10.2 Mechanical disk (`f2`)

**Answer**
1. **Seek:** move the head to the right track. **Rotational delay:** wait for the right sector to come under the head. **Transfer:** move the data.
2. 7200 RPM = 120 revolutions per second. One revolution takes 1/120 s ≈ 8.33 ms. The average rotational delay is half, so **≈ 4.17 ms**.
3. Because seek is mechanical movement of the whole arm, typically 5-15 ms, while transferring one block is under 0.1 ms.

**Marking criteria:** Marks for 4.17 ms. Full marks require saying that seek dominates.

### 10.3 SSD and flash (`f3`)

**Answer**
1. An erase block is the smallest unit that can be erased, typically 128-512 KB. Flash can only write to empty cells, so you must erase a whole block to rewrite.
2. That a small logical write causes a whole erase block to be read, modified and rewritten.
3. Because each block has a limited number of write cycles. Wear levelling spreads the writes over all blocks so that none wears out first.

**Marking criteria:** Marks for the erase block. Full marks require write amplification and wear levelling.

### 10.4 Disk scheduling (`f4`)

**Answer**
1. **FCFS:** in arrival order. **SSTF:** nearest track first. **SCAN:** sweep back and forth like a lift. **C-SCAN:** sweep only one way and jump back.
2. Because a request near the head is always prioritised, so a distant request can wait a long time.
3. Because an SSD has no moving parts and no seek time. The access time is almost the same for all blocks.

**Marking criteria:** Marks for the four algorithms. Full marks require saying that the SSD makes it superfluous.

### 10.5 RAID (`f5`)

**Answer**
1. **RAID 0:** striping, no redundancy. **RAID 1:** mirroring. **RAID 4:** dedicated parity disk. **RAID 5:** distributed parity. **RAID 6:** double parity.
2. Because the parity makes it possible to reconstruct one lost disk. If you lose two, there is not enough information.
3. Because every write must read and update the parity, which gives four I/O operations per logical write (read-modify-write).

**Marking criteria:** Marks for the five levels. Full marks require the write-hole problem.

### 10.6 The file system abstraction (`f6`)

**Answer**
1. A file is a named byte sequence. A directory maps names to files.
2. Because the file system must not interpret the contents - that is the application's job. It makes the file system general.
3. Because it lets all applications use the same API, regardless of whether the content is text, an image or a database.

**Marking criteria:** Marks for "byte sequence". Full marks require saying that the file system does not interpret.

### 10.7 File system API (`f7`)

**Answer**
1. `open`, `read`, `write`, `close`, `lseek`, `unlink`, `mkdir`.
2. ```c
   #include <fcntl.h>
   #include <unistd.h>

   int main(void) {
       int fd = open("file.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
       if (fd < 0) return 1;
       write(fd, "hi\n", 3);
       close(fd);
       unlink("file.txt");
       return 0;
   }
   ```
3. Because deletion removes only the *name* (the link). The inode and the data disappear only when the link count reaches 0.

**Marking criteria:** Marks for `unlink`. Full marks require the link count justification.

### 10.8 Metadata and inode (`f8`)

**Answer**
1. Owner, group, rights, size, timestamps, link count and block pointers. Not the name.
2. Because the name is a property of the *directory*, not of the file. That is precisely why hard links work - several names for the same inode.
3. Because the inode number is an internal detail. The user should deal with names, not inode numbers.

**Marking criteria:** Marks for the name not being in the inode. Full marks require the hard link link.

### 10.9 Directory (`f9`)

**Answer**
1. A directory is a special file that maps names to inode numbers.
2. Look up `/` → find `home` → find `ola` → find `file.txt`. One lookup per component.
3. Because a lookup in a linear directory is $O(n)$. With many files that becomes many disk accesses. That is why modern file systems use B-trees or hash tables.

**Marking criteria:** Marks for "name to inode". Full marks require saying that the lookup is linear.

### 10.10 Hard link and symbolic link (`f10`)

**Answer**
1. A hard link is a new name for the same inode. A symbolic link is a separate file containing a path.
2. After `ln a b`: the link count is 2. After `ln -s a c`: `a` still has 2, and `c` is a new file with link count 1.
3. Because a hard link to a directory would create a cycle in the directory tree, which makes traversal impossible.

**Marking criteria:** Marks for link count 2. Full marks require the cycle justification.

### 10.11 FAT (`f11`)

**Answer**
1. One table with one entry per block. Each entry points to the next block in the file, like a linked list.
2. Because the whole chain must be followed for random access, and because the table must be in memory to be fast.
3. Because the table is simple to implement, but a single corrupt entry destroys the whole chain.

**Marking criteria:** Marks for chained allocation. Full marks require saying that random access is linear.

### 10.12 FAT volume size (`f12`)

**Answer**
1. Number of blocks = 2^(bits in the table). Largest volume = number of blocks · block size.
2. 32 - 4 = 28 bits. 2²⁸ blocks · 4096 bytes = 2²⁸ · 2¹² = 2⁴⁰ bytes = **1 TB**.
3. Because 4 of the 32 bits are reserved, so you have only 28 bits for block numbers. 2³² · 4096 would be 16 TB, but that is not available.

**Marking criteria:** Marks for 1 TB. Full marks require showing that you subtracted the 4 reserved bits.

### 10.13 FFS (`f13`)

**Answer**
1. Cylinder groups, inode array, 4 KiB blocks, and deliberate placement of data near the metadata for locality.
2. Because the data and metadata for the same file then lie on the same cylinder, so the seek time is minimal.
3. Because an array gives direct indexing by inode number, while a linked list requires following pointers.

**Marking criteria:** Marks for cylinder groups. Full marks require the locality justification.

### 10.14 FFS allocation (`f14`)

**Answer**
1. First fit: choose the first free block that is large enough.
2. Read the layout: count the blocks per file, and find the inode numbers. Then write the commands in the order that gives first fit.
3. Because it always chooses the first free place, which splits large free regions into small pieces.

**Marking criteria:** Marks for the method. Full marks require following the allocation block by block.

### 10.15 NTFS and MFT (`f15`)

**Answer**
1. The Master File Table: a table with one entry per file, containing attributes, name and data pointers.
2. In the file's own MFT entry.
3. Because the MFT gives direct indexing and can hold small files entirely inside the entry, while FAT must follow a chain per file.

**Marking criteria:** Marks for "the file's MFT entry". Full marks require saying that the name lives there and not in the directory.

### 10.16 Resident and non-resident data (`f16`)

**Answer**
1. That the data lies inside the MFT entry itself instead of in separate blocks.
2. Because you avoid an extra disk access for small files.
3. Because an MFT entry has a fixed size (typically 1 KB). If the file is larger, the data must lie in blocks.

**Marking criteria:** Marks for "inside the MFT". Full marks require saying that it saves an access.

### 10.17 File system comparison (`f17`)

**Answer**
1. Storage efficiency for small and large files, performance, maximum file size, fragmentation, locality and metadata overhead.
2. **FAT:** simple, little metadata, works everywhere, but poor for large files and lacks rights and journaling. **NTFS:** journaling, rights, MFT, but complex and requires more resources.
3. Because the camera needs simplicity, broad compatibility and low resource requirements. The server needs rights, journaling and performance on large files.

**Marking criteria:** Marks for both sides. Full marks require choosing FAT and justifying it with compatibility.

### 10.18 Journaling (`f18`)

**Answer**
1. Write the intention to a log first, then perform the operation, and finally mark it as complete in the log.
2. On restart the log is replayed: incomplete operations are rolled back or completed.
3. Because the journal only guarantees that the *metadata* is consistent. The data can still be lost if it had not been written yet.

**Marking criteria:** Marks for write-ahead. Full marks require saying that journaling does not guarantee the data.

### 10.19 Copy-on-write file system (`f19`)

**Answer**
1. New blocks are written to free space, and the root pointer is switched atomically. A crash before the switch leaves the old tree intact.
2. A copy of the file system at a particular point in time, which shares unchanged blocks with the original.
3. Because every write requires new blocks and therefore more allocation and more fragmentation. It also gives more metadata work.

**Marking criteria:** Marks for the atomic root pointer. Full marks require the snapshot concept.

### 10.20 fsck and crash consistency (`f20`)

**Answer**
1. A tool that walks the file system and repairs inconsistencies.
2. Because it must read the whole file system, and on a large file system that means millions of accesses.
3. Because a crash-consistent file system does not need fsck - it is always in a valid state. fsck is an emergency solution for file systems that are not.

**Marking criteria:** Marks for "repairs". Full marks require saying that fsck is a sign of missing crash consistency.

### 10.21 VFS and the page cache (`f21`)

**Answer**
1. Virtual File System: a common interface that all file systems implement, so the application sees the same API.
2. Because VFS translates `read()` to the FAT implementation without the application knowing.
3. Because it is a *layer* that forwards to an underlying file system, not a file system itself.

**Marking criteria:** Marks for "common interface". Full marks require saying that it is a layer.

### 10.22 File system operations in C (`f22`)

**Answer**
1. With `fopen`, `fprintf` and `fclose`, or `open`, `write` and `close`.
2. ```c
   #include <stdio.h>
   #include <stdlib.h>
   #include <unistd.h>
   #include <fcntl.h>
   #include <sys/time.h>

   static double now(void) {
       struct timeval tv;
       gettimeofday(&tv, NULL);
       return tv.tv_sec + tv.tv_usec / 1e6;
   }

   int main(void) {
       char *buf = malloc(100 * 1024);
       for (int i = 0; i < 100*1024; i++) buf[i] = 'x';

       double t0 = now();
       int fd = open("test.dat", O_WRONLY | O_CREAT | O_TRUNC, 0644);
       double t1 = now();
       write(fd, buf, 100*1024);
       double t2 = now();
       fsync(fd);
       double t3 = now();
       close(fd);
       unlink("test.dat");
       double t4 = now();

       printf("create: %.6f s\n", t1-t0);
       printf("write:  %.6f s\n", t2-t1);
       printf("fsync:  %.6f s\n", t3-t2);
       printf("delete: %.6f s\n", t4-t3);
       free(buf);
       return 0;
   }
   ```
3. Because `write()` only copies to the page cache. Without `fsync()` you measure how long it takes to copy to RAM, not to write to disk.

**Marking criteria:** Marks for `gettimeofday` and the four operations. Full marks require using `fsync` and justifying it.

### 10.23 Computing an FFS layout (`f23`)

**Answer**
1. Each row is a group. The first column is inodes, the rest are data blocks. Each character is one block or one inode.
2. Read the layout and count: which files exist, how many blocks each has, and which inode numbers they have. Then write the commands in the order that gives first fit.
3. Because first fit always chooses the first free place. If you change the order, the files get different blocks.

**Marking criteria:** Marks for the method. Full marks require showing that you followed the allocation step by step. Note that the 2024 question had a typo, and several answers were accepted.

---

## PART 11 - Security

### 11.1 Threat model (`x1`)

**Answer**
1. Who attacks, what do they have access to, and what must be protected.
2. Online bank: the attacker is an external actor without physical access, but with network access and the ability to trick the user. What is protected is transactions and login information.
3. Because a measure is only useful against a particular threat. Without a model you do not know whether you are protecting against the right things.

**Marking criteria:** Marks for the three questions. Full marks require saying that measures are model-dependent.

### 11.2 Authentication and authorisation (`x2`)

**Answer**
1. Authentication is proving who you are. Authorisation is deciding what you are allowed to do.
2. Passwords → authentication. File permissions → authorisation. `sudo` → authorisation (with authentication as a precondition).
3. Because you can then give rights to the wrong identity, or believe a user is authorised just because they are authenticated.

**Marking criteria:** Marks for the distinction. Full marks require saying that they are sequential but separate.

### 11.3 Least privilege (`x3`)

**Answer**
1. That a component has exactly enough rights to do the job, and no more.
2. Running a web server as root violates the principle. The other two follow it.
3. Because it requires knowing exactly which rights are needed, and because many programs are written to run with high rights.

**Marking criteria:** Marks for identifying the root web server. Full marks require saying why it is hard.

### 11.4 TCB and attack surface (`x4`)

**Answer**
1. All code and all interfaces an attacker can reach.
2. Because less code in the kernel means less code that can have a vulnerability with full access.
3. Because a small TCB can still have a critical bug, and because the TCB must be *correct*, not merely small.

**Marking criteria:** Marks for the definition. Full marks require saying that size is not the same as correctness.

### 11.5 Passwords and salt (`x5`)

**Answer**
1. Because salt makes two identical passwords give different hashes, so an attacker cannot hash every word in a dictionary once and compare with the whole database.
2. A precomputed table of hashes for common passwords.
3. Because salt only stops precomputation. A slow KDF makes each individual attempt expensive, so brute force becomes impractical even with salt.

**Marking criteria:** Marks for rainbow tables. Full marks require saying that salt does not stop brute force.

### 11.6 Setuid and effective UID (`x6`)

**Answer**
1. That the program runs with the file's owner as the effective UID instead of the user's.
2. Because `passwd` must write to `/etc/shadow`, which only root can write to.
3. Because a bug in a setuid program gives the attacker root. The program is part of the TCB, but is often large and written in C.

**Marking criteria:** Marks for the effective UID. Full marks require saying that it extends the TCB.

### 11.7 Access control (`x7`)

**Answer**
1. **ACL:** a list of who has which rights per object. **Capabilities:** an unforgeable token that grants a right. **DAC:** the owner decides. **MAC:** system-wide rules.
2. DAC.
3. Because DAC lets the owner give away rights, which violates "no write down" rules. MAC enforces the rules independently of the owner.

**Marking criteria:** Marks for DAC/MAC. Full marks require saying why DAC is not enough.

### 11.8 Buffer overflow on the stack (`x8`)

**Answer**
1. Data is written past the buffer and overwrites neighbouring variables, including the return address.
2. Before: `[buffer][saved rbp][retaddr]`. After: `[AAAA...][AAAA][attacker's address]`.
3. Because the return address determines where the program jumps when the function returns. The attacker can point it at their own code.

**Marking criteria:** Marks for the return address. Full marks require drawing the stack.

### 11.9 Buffer overflow on the heap (`x9`)

**Answer**
1. Data is written past the buffer and overwrites heap metadata or neighbouring data.
2. The attacker can corrupt the allocator so that a later `malloc` returns a pointer to an arbitrary address.
3. Because the heap has no return addresses, so you must find another route to control - typically through the allocator or through a function pointer in an object.

**Marking criteria:** Marks for metadata. Full marks require saying that it is harder than the stack.

### 11.10 Dangerous functions (`x10`)

**Answer**
1. Because `gets()` reads without knowing the buffer's size, so it writes as much as the user gives it.
2. ```c
   char buff[32];
   fgets(buff, sizeof buff, stdin);
   ```
3. Because `strcpy()` copies until it hits `\0`, without checking the destination's size. Use `strncpy()` or `snprintf()`.

**Marking criteria:** Marks for `fgets`. Full marks require mentioning `strcpy` as well.

### 11.11 Countermeasures (`x11`)

**Answer**
1. **Stack canary:** a random value before the return address, checked on return. **NX/DEP:** makes the stack and heap non-executable. **ASLR:** randomises placement. **RELRO:** makes the GOT read-only.
2. NX/DEP.
3. Because each measure can be bypassed: the canary can be leaked, NX can be bypassed with ROP, ASLR can be brute-forced on 32-bit. Together they make the attack impractical.

**Marking criteria:** Marks for at least three measures. Full marks require saying that they are complementary.

### 11.12 ROP and return-to-libc (`x12`)

**Answer**
1. **Return-to-libc:** jump to an existing function in libc, for example `system()`. **ROP:** chain together small pieces of code ("gadgets") that already exist in the program.
2. Because ROP reuses existing executable code. NX only stops *new* code, not reuse of old code.
3. Because ASLR randomises where the gadgets lie, so the attacker does not know the addresses.

**Marking criteria:** Marks for "reuse of existing code". Full marks require the ASLR link.

### 11.13 TOCTOU (`x13`)

**Answer**
1. Time-of-check to time-of-use: the state is checked at one time and used at another, and can change in between.
2. The program checks that a file is a regular file, and then opens it. The attacker swaps the file for a symbolic link to `/etc/shadow` in between.
3. By using atomic operations, for example `open()` with `O_NOFOLLOW` and then `fstat()` on the file descriptor instead of on the path.

**Marking criteria:** Marks for the window. Full marks require mentioning atomic opening.

### 11.14 Confused deputy (`x14`)

**Answer**
1. A privileged program is tricked into using its right on behalf of an unprivileged attacker.
2. A setuid program that writes to a file the attacker specifies, without checking whether the attacker is allowed to.
3. Because the problem is that the program has rights the attacker does not, and that it does not distinguish between "who asks" and "who is allowed". It is a design flaw, not a bug in one function.

**Marking criteria:** Marks for the definition. Full marks require saying that it is structural.

### 11.15 Symmetric and asymmetric crypto (`x15`)

**Answer**
1. Symmetric uses one shared key for both encryption and decryption. Asymmetric uses a public and a private key pair.
2. Because asymmetric is used to agree on a symmetric session key, which is then used for all the data.
3. Because asymmetric crypto is 100-1000 times slower. It is only practical for small amounts of data.

**Marking criteria:** Marks for the distinction. Full marks require saying that TLS uses both and why.

### 11.16 Hash, MAC and signature (`x16`)

**Answer**
1. **Hash:** a one-way function without a key. **MAC:** a hash with a shared key. **Signature:** a hash encrypted with the sender's private key.
2. Origin. A MAC only proves that someone with the shared key made it - not who.
3. Because anyone can compute a hash. Without a key it proves nothing about origin.

**Marking criteria:** Marks for the distinction. Full marks require saying that a MAC does not give origin.

### 11.17 TLS and key exchange (`x17`)

**Answer**
1. The client validates the server's certificate, and they agree on a session key with a key exchange (ECDHE).
2. ClientHello, ServerHello, certificate, key exchange, Finished, and then encrypted data.
3. Because if the certificate is not validated, a man-in-the-middle can present their own certificate and intercept everything.

**Marking criteria:** Marks for asymmetric being used only for the key agreement. Full marks require certificate validation.

### 11.18 DoS and sandboxing (`x18`)

**Answer**
1. **DoS:** making a service unavailable by exhausting its resources. **Sandboxing:** isolating code so that it can only do what it is allowed to.
2. By restricting system calls, file system access and network access, so that malicious code cannot do damage even though it runs.
3. Because the sandbox is itself code, and because it must allow enough for the program to work. The more it allows, the greater the chance of escape.

**Marking criteria:** Marks for both definitions. Full marks require saying that sandboxing is a trade-off.

---

## Appendix A - Exam-specific questions with answers

These are taken from past papers and are the questions that recur most often. They are worth knowing by heart.

### A.1 Paging arithmetic (2025 exam, question 24)

**Question:** 256-byte pages, 20-bit virtual address. How many entries does the page table have, how many offset bits, how large is the virtual address space, and what is the physical address for `0000 0000 1110 1010 1011`?

**Answer**
- Offset = log₂(256) = **8 bits**.
- VPN = 20 - 8 = 12 bits → **4096 entries**.
- Virtual address space = 2²⁰ = **1 MB**.
- Split the address: VPN = `0000 0000 1110` = 14, offset = `1010 1011` = 0xAB.
- VPN 14 → PFN `0001 0110 0000`, present = 1.
- Physical address = `0001 0110 0000` + `1010 1011` = **`0001 0110 0000 1010 1011`**.
- The page table is located in **RAM**.
- With 16 KB pages and a 36-bit address, two levels: offset = 14 bits, VPN = 22 bits, 11 bits per level → **2048 entries per table**.

**Marking criteria:** Marks for each sub-question. The most common mistake is forgetting that the offset is the same in both addresses.

### A.2 Page replacement (2025 exam, question 25)

**Question:** `A B C A D B E F A C D` with 3 frames. How many page faults for MIN, FIFO and LRU?

**Answer:** MIN = **7**, FIFO = **9**, LRU = **10**. See the working in [9.18](#918-computing-min-fifo-and-lru-v18).

**Marking criteria:** Marks for the right method. The numbers must be exact.

### A.3 Thread ordering (2025 exam, question 21)

**Question:** Given the code with `thread_A` and `thread_B`, in which order are the lines printed?

**Answer**
```
Beta 1
Alpha 1
Ready A updated
Alpha 2
Beta 2
Beta 3
Ready B updated
Alpha 3
```

**Reasoning:** `usleep(1000)` ensures B runs first. B takes `lock_A`, sees `ready_A == 0`, prints "Beta 1" and sleeps on `cond_A`. A prints "Alpha 1", takes `lock_A`, sets `ready_A = 1`, prints "Ready A updated" and "Alpha 2", signals and releases. B wakes, sees `ready_A == 1`, prints "Beta 2" and releases. A takes `lock_B`, sees `ready_B == 0` and sleeps. B prints "Beta 3", takes `lock_B`, sets `ready_B = 1`, prints "Ready B updated", signals and releases. A wakes and prints "Alpha 3".

**Marking criteria:** The order is deterministic because each dependency is enforced by a condition variable. Marks for each line in the right place.

### A.4 Shell with blanks (2025 exam, question 22)

**Answer**
```c
#include <sys/wait.h>          /* wait.h */

int main(void) {
    char line[MAX_LINE];       /* char */
    ...
    while (1) {                /* while */
        printf("simple_shell> ");   /* printf */
        ...
        if (args[0] == NULL)   /* args */
            continue;
        pid = fork();          /* fork */
        if (pid < 0) { ... }
        else if (pid == 0) {   /* 0 */
            if (execvp(args[0], args) == -1) {   /* execvp */
                ...
            }
        } else {
            waitpid(pid, &status, 0);   /* waitpid */
        }
    }
    return 0;                  /* return */
}
```

**Marking criteria:** Marks for each keyword. `execvp` and not `execve` because the shell must search `PATH`.

### A.5 C program with arguments (2025 exam, question 23)

**Answer**
```c
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <N> <string>\n", argv[0]);
        return 1;
    }
    int n = atoi(argv[1]);
    for (int i = 0; i < n; i++)
        printf("%s", argv[2]);
    printf("\n");
    return 0;
}
```

**Marking criteria:** Marks for `argc`/`argv`, `atoi` and the loop. Full marks require checking `argc`.

### A.6 Two-level page table (2024 exam, question 24)

**Question:** 8-bit level 1, 8-bit level 2, 16-bit offset. Translate `0x0003AB05`, `0x03008080` and `0x01044140`.

**Answer**
1. `0x0003AB05`: level 1 = `0x00` = 0 → table A. Level 2 = `0x03` = 3 → `0xCACA`. Offset = `0xAB05`. Physical = **`0xCACAAB05`**.
2. `0x03008080`: level 1 = `0x03` = 3 → table B. Level 2 = `0x00` = 0 → `0xBEEF`. Offset = `0x8080`. Physical = **`0xBEEF8080`**.
3. `0x01044140`: level 1 = `0x01` = 1 → **invalid**.

**Marking criteria:** Marks for each address. The most common mistake is swapping level 1 and level 2.

### A.7 Fork with exit (2024 exam, question 21)

**Question:** What is printed, and is the order guaranteed?

**Answer:** Five lines, `Process 0` to `Process 4`, one from each process. The order is **not** guaranteed, because the lines come from five different processes. The program terminates because the last process is orphaned and `wait(NULL)` returns `-1` with `ECHILD`.

**Marking criteria:** Marks for five lines. Full marks require saying that the order is not guaranteed *and* explaining why the program terminates.

### A.8 FAT volume (2023 exam, question 18)

**Answer:** 32 - 4 = 28 bits → 2²⁸ blocks · 4096 bytes = 2⁴⁰ = **1 TB**.

**Marking criteria:** Marks for 1 TB. Full marks require showing that you subtracted the 4 reserved bits.

### A.9 Round robin (2023 exam, question 17)

**Answer:** Jobs 20, 1, 5, 2.
- Quantum 2: response **2.50**, turnaround **13.00**, wait **6.00**.
- Quantum 5: response **5.50**, turnaround **14.50**, wait **7.50**.

**Marking criteria:** Marks for the timeline. The numbers must be exact.

### A.10 Forkbomb (2023 exam, question 9)

**Answer**
```c
#include <unistd.h>
int main(void) {
    while (1) fork();
    return 0;
}
```
The consequence is that the processes multiply exponentially and exhaust the process table and memory. The operating system can protect itself with a limit on the number of processes per user (`ulimit -u`), because `fork()` is a system call that the kernel can refuse.

**Marking criteria:** Marks for the loop. Full marks require saying that `fork` is a system call and that the kernel can refuse.

### A.11 Buffer overflow (2023 exam, question 21)

**Answer**
1. **Stack:** the return address is overwritten, and the attacker can control the program flow.
2. **Heap:** metadata or neighbouring data is overwritten, and the attacker can corrupt the allocator.
3. **Countermeasure:** stack canary (a random value checked on return), NX (makes the stack non-executable), or ASLR (randomises the addresses).

**Marking criteria:** Marks for the return address. Full marks require naming a countermeasure and describing it.

---

## Appendix B - The ten most common mistakes on this exam

1. **Calling a page fault an interrupt.** It is an exception: synchronous and repairable.
2. **Saying that `fork()` copies the whole address space.** It does not - it uses copy-on-write.
3. **Using `if` instead of `while` around `pthread_cond_wait`.** Mesa semantics require `while`.
4. **Forgetting that the offset is the same in the virtual and the physical address.** That is the whole point of paging.
5. **Saying that a mutex and a binary semaphore are the same.** A mutex has ownership, a semaphore does not.
6. **Computing turnaround as "end time minus start time".** It is end time minus *arrival time*.
7. **Saying that LRU can be hit by Belady's anomaly.** Only FIFO can.
8. **Forgetting that `execve()` does not return on success.** The code after the call runs only on failure.
9. **Saying that the file name is in the inode.** It is in the directory.
10. **Answering in Norwegian without naming the English term.** You are assessed on the concepts, and they are English in the textbook.
