# IDATT2202 – Exercises

**How to use this set.** The exercises follow exactly the same node structure as [Mind map (OS).html](<Mind map (OS).html>). Each part opens with a short *Prerequisites* line stating what you must know before you start, and then the exercises come in the order the knowledge is built. The node ID is in the heading, so you can look up the same node in the map.

**Three levels per topic.** `Explain` requires you to state the definition precisely. `Apply` requires you to use it on a concrete case. `Analyse` requires you to justify, compare or find the error. On the exam it is the `Analyse` type that separates an A from a B.

**Exam format.** The exam has two parts: multiple choice and short answer (2 marks per multiple-choice question), and longer questions with arithmetic, C code and discussion. Every past paper is in English, and the textbook and all lecture slides are in English, so this set is in English too. You may answer in English or Norwegian (bokmål/nynorsk) on the exam.

**Recommended workflow.** Solve without the solutions first. Then use [Solutions (OS).md](<Solutions (OS).md>) and read the *marking criteria* there – they show what earns marks, not just what the answer is.

---

## PART 1 – Foundations: what an operating system is

**Prerequisites:** none. This is the root of the whole map. Everything else builds on your being able to say precisely what an OS does and why it must do it.

### 1.1 What an operating system is (`g1`)

1. **Explain:** Name the three tasks an operating system has, and explain each with one concrete example.
2. **Apply:** You have two browser tabs that both try to print at the same time. Which of the three tasks is what makes this work?
3. **Analyse:** Why is it a problem that an operating system both *abstracts* and *multiplexes*? Give an example where the two goals pull in opposite directions.

### 1.2 Abstraction (`g2`)

1. **Explain:** What is an abstraction, and why is an abstraction always a *simplification* that hides something?
2. **Apply:** Name three abstractions an OS provides, and what is hidden behind each of them.
3. **Analyse:** Why is it an advantage that the application does not see the physical disk sectors? What does the application lose by not seeing them?

### 1.3 Multiplexing (`g3`)

1. **Explain:** Distinguish multiplexing in time from multiplexing in space.
2. **Apply:** Classify these as time or space: (a) two processes share one CPU, (b) two processes each have their own part of RAM, (c) many threads share one network card queue.
3. **Analyse:** Why does multiplexing in time require some form of preemption, while multiplexing in space does not?

### 1.4 Isolation (`g4`)

1. **Explain:** What does it mean that two processes are isolated from each other?
2. **Apply:** A process writes outside its own buffer. What happens if the system is isolated, and what happens if it is not?
3. **Analyse:** Isolation costs performance. Name two concrete costs, and explain why we pay them anyway.

### 1.5 Virtualisation (`g5`)

1. **Explain:** What is virtualisation, and how does it differ from multiplexing?
2. **Apply:** A process sees 4 GB of contiguous memory, but the machine has 8 GB shared between ten processes. What is virtualised here?
3. **Analyse:** Why is it correct to say that *each process gets its own illusion of owning the machine*?

### 1.6 Policy and mechanism (`g6`)

1. **Explain:** Define policy and mechanism, and give one example of each from scheduling.
2. **Apply:** You want to switch from FIFO to round robin without rewriting the kernel. Which parts are mechanism, and which are policy?
3. **Analyse:** Why is it an advantage to separate them? Give an example of what goes wrong if they are mixed.

### 1.7 Reliability and availability (`g7`)

1. **Explain:** Define MTTF and MTTR, and write the formula for availability.
2. **Apply:** A server has MTTF = 1000 hours and MTTR = 10 hours. Compute the availability.
3. **Analyse:** You can improve availability by increasing MTTF by 10 % or reducing MTTR by 10 %. Which gives the better effect, and why?

### 1.8 OS structures (`g8`)

1. **Explain:** Describe a monolithic kernel, a microkernel and a hybrid kernel in one sentence each.
2. **Apply:** Which structure builds on the philosophy "what can live in user space should"?
3. **Analyse:** A microkernel is safer but slower. Explain the exact reason it is slower.

### 1.9 The kernel (`g9`)

1. **Explain:** What is the kernel, and what characterises the code that runs there?
2. **Apply:** Name three services that typically live in the kernel, and three that can live outside it.
3. **Analyse:** Why is it dangerous to have a lot of code in the kernel, from a security perspective?

### 1.10 Hardware concepts (`g10`)

1. **Explain:** Describe the memory hierarchy from register to disk with respect to size, speed and cost per byte.
2. **Apply:** Why is it meaningless to say "the cache is faster than RAM" without saying which level you mean?
3. **Analyse:** Why does a hierarchy exist at all? What would happen if all memory were as fast as registers?

### 1.11 ISA and privileged instructions (`g11`)

1. **Explain:** What is an ISA, and what is the difference between an ISA and a microarchitecture?
2. **Apply:** Name four instructions that must be privileged, and justify each.
3. **Analyse:** Why is it the hardware and not the operating system that enforces that a privileged instruction fails in user mode?

### 1.12 Trusted Computing Base (`g12`)

1. **Explain:** What is the TCB, and why is the TCB a *set* concept rather than a place?
2. **Apply:** Is a web browser part of the operating system's TCB? Justify.
3. **Analyse:** Why is a small TCB easier to verify than a large one, and why is it still not enough just to make the TCB small?

---

## PART 2 – The kernel abstraction: process and mode transfer

**Prerequisites:** Part 1, especially `g4` isolation, `g9` the kernel and `g11` privileged instructions. You cannot explain dual-mode without knowing why isolation is required.

### 2.1 The process concept (`k1`)

1. **Explain:** What is a process, and what is the difference between a program and a process?
2. **Apply:** You start the same program twice. How many processes exist, and what do they share?
3. **Analyse:** Why is it imprecise to say that "a process is a program that is running"? What is missing from that formulation?

### 2.2 Process control block (`k2`)

1. **Explain:** List at least six fields in a PCB and say what each is used for.
2. **Apply:** A process is interrupted by the timer. Which fields in the PCB must be saved, and which are already saved?
3. **Analyse:** Why does the PCB live in kernel space and not in the process's own address space?

### 2.3 Process states (`k3`)

1. **Explain:** Draw the state diagram with running, ready and blocked, and name all the transitions.
2. **Apply:** A process calls `read()` on a file that is not in the cache. Describe the whole state sequence until the data is ready.
3. **Analyse:** Why is there no direct transition from blocked to running?

### 2.4 The address space (`k4`)

1. **Explain:** Draw and name the five parts of a process address space, and say what each is used for.
2. **Apply:** Place these in the right part: `int x = 5;` inside a function, `malloc(256)`, `static int y;`, the machine code itself, and the return address.
3. **Analyse:** Why does the stack grow down and the heap grow up? What would happen if both grew the same way?

### 2.5 Dual-mode operation (`k5`)

1. **Explain:** What is dual-mode operation, and which two modes exist?
2. **Apply:** Which of these can run in user mode: `int x = 5;`, `printf("hi\n");`, `c++;`, `char b[5];`?
3. **Analyse:** Why is it not enough to have two modes – why must the transfer between them also be controlled?

### 2.6 Privileged instructions (`k6`)

1. **Explain:** What makes an instruction privileged?
2. **Apply:** Explain what happens when a user program tries to execute `hlt`.
3. **Analyse:** Why must `iret` be privileged, while `ret` is not?

### 2.7 Mode transfer (`k7`)

1. **Explain:** What is a mode transfer, and which three events can trigger it?
2. **Apply:** Classify: (a) the timer fires, (b) the program calls `read()`, (c) the program divides by zero, (d) the disk is finished.
3. **Analyse:** Why is it important that the transfer is *atomic* with respect to which mode the CPU is in?

### 2.8 Interrupt (`k8`)

1. **Explain:** Define interrupt, and explain why it is called asynchronous.
2. **Apply:** Why is an interrupt better than polling (busy waiting) for a disk that finishes at an arbitrary time?
3. **Analyse:** What is the cost of an interrupt compared with polling when the event happens very often?

### 2.9 Trap (`k9`)

1. **Explain:** Define trap, and explain why it is called synchronous.
2. **Apply:** Is a system call a trap, an interrupt or an exception? Justify.
3. **Analyse:** Why is the distinction between trap and exception important when the kernel must decide what to do?

### 2.10 Exception (`k10`)

1. **Explain:** Define exception, and give four examples.
2. **Apply:** Is a page fault an interrupt, a trap or an exception? Justify carefully.
3. **Analyse:** Why is a page fault *not* an error even though it is called an exception?

### 2.11 Upcall (`k11`)

1. **Explain:** What is an upcall, and how does it differ from a system call?
2. **Apply:** Explain how `SIGWINCH` reaches a program when the terminal window changes size.
3. **Analyse:** Why is an upcall harder to implement safely than a system call?

### 2.12 Safe mode transfer (`k12`)

1. **Explain:** List the four requirements for a safe mode transfer.
2. **Apply:** Why must the arguments to a system call be validated by the kernel, even though the user program "knows" they are valid?
3. **Analyse:** Explain what can go wrong if the kernel uses the user's stack during a system call.

### 2.13 Interrupt stack (`k13`)

1. **Explain:** Why is a separate stack needed for interrupt handlers?
2. **Apply:** What happens if the user's stack pointer is corrupt when an interrupt arrives, and there is no separate stack?
3. **Analyse:** Why is this a security problem and not just a stability problem?

### 2.14 The trap table (`k14`)

1. **Explain:** What is the trap table, and who can change it?
2. **Apply:** How does the CPU find the right handler for interrupt number 33?
3. **Analyse:** Why must the address of the trap table live in a privileged register?

### 2.15 System call (`k15`)

1. **Explain:** What is a system call, and which steps are involved from the call to the reply?
2. **Apply:** How many mode transfers happen in one `read()` call that hits the cache?
3. **Analyse:** Why is a system call substantially more expensive than an ordinary function call?

### 2.16 Top and bottom half (`k16`)

1. **Explain:** What is the difference between the top and bottom half of an interrupt handler?
2. **Apply:** A network packet arrives. Which work is done in the top half, and which is deferred?
3. **Analyse:** Why must the bottom half be non-blocking, while the top half must be short?

### 2.17 Starting a new process (`k17`)

1. **Explain:** Describe how a new process is started in Linux, and how it is done in Windows.
2. **Apply:** Why does Linux need both `fork()` and `execve()` to start a program, while Windows manages with `CreateProcess()`?
3. **Analyse:** What is the advantage of `fork()` + `execve()` from a shell's perspective? What is the disadvantage?

### 2.18 Booting the kernel (`k18`)

1. **Explain:** Describe the sequence from power-on to `init` running.
2. **Apply:** Where in this chain is the security risk, and why?
3. **Analyse:** Why is it hard to secure the boot process against an attacker with physical access?

### 2.19 Virtual machines (`k19`)

1. **Explain:** What is trap-and-emulate, and which instructions are the problem?
2. **Apply:** How does VT-x solve the problem with sensitive instructions?
3. **Analyse:** Why is an upcall from the host kernel to a VM player analogous to an interrupt from the hardware to the CPU?

---

## PART 3 – The programming interface: system calls and C

**Prerequisites:** Part 2, especially `k15` system call and `k12` safe mode transfer. You must also know basic C (`p17`, `p18`).

### 3.1 System call API (`p1`)

1. **Explain:** What is the difference between a system call and a library function?
2. **Apply:** Is `printf()` a system call? Justify, and name the system call it eventually ends up in.
3. **Analyse:** Why is it a problem that some library functions hide many system calls?

### 3.2 Process management (`p2`)

1. **Explain:** Describe `fork`, `execve`, `wait`, `exit` and `getpid` in one sentence each.
2. **Apply:** Write a program that creates a child, lets the child print "child" and the parent print "parent", and waits for the child.
3. **Analyse:** Why is the order of the output not guaranteed?

### 3.3 fork in detail (`p3`)

1. **Explain:** What does `fork()` return in the child and in the parent, and why is it like that?
2. **Apply:** How many processes exist after this code?
   ```c
   for (int i = 0; i < 3; i++) fork();
   ```
3. **Analyse:** Explain what is printed and why, in this code:
   ```c
   for (int i = 0; i < 5; i++) {
       int f = fork();
       if (f > 0) { printf("Process %d checking in\n", i); exit(i); }
   }
   wait(NULL);
   ```

### 3.4 execve in detail (`p4`)

1. **Explain:** What does `execve()` replace, and what is preserved?
2. **Apply:** Why does `execve()` never return on success, and what does that mean for the code after the call?
3. **Analyse:** What happens to open file descriptors on `execve()`? Why is that useful?

### 3.5 wait and exit (`p5`)

1. **Explain:** What does `wait()` do, and what is the difference between `wait()` and `waitpid()`?
2. **Apply:** How does the parent extract the child's exit status?
3. **Analyse:** Why does `wait()` block instead of just returning immediately?

### 3.6 Zombie and orphan (`p6`)

1. **Explain:** Define zombie and orphan.
2. **Apply:** How does a zombie arise, and how does it go away?
3. **Analyse:** Why is a zombie a resource problem even though the process is dead?

### 3.7 File descriptor (`p7`)

1. **Explain:** What is a file descriptor, and what is it an index into?
2. **Apply:** What does `open()` return on error, and why is it important to check the return value?
3. **Analyse:** Why are file descriptors per process and not global?

### 3.8 Three levels of file access (`p8`)

1. **Explain:** Describe the three levels: file descriptor, open file description and inode.
2. **Apply:** Two processes open the same file with `open()`. What do they share, and what does each have separately?
3. **Analyse:** What happens to the file offset when a process has `fork()`-ed and both read from the same file descriptor?

### 3.9 open, read, write, close, lseek (`p9`)

1. **Explain:** Describe what each of the five system calls does.
2. **Apply:** Write C code that opens a file, reads 100 bytes and writes them to the screen.
3. **Analyse:** Why does `read()` return the number of bytes read instead of just 0 or 1?

### 3.10 dup and dup2 (`p10`)

1. **Explain:** What do `dup()` and `dup2()` do?
2. **Apply:** Write the code that redirects stdout to a file.
3. **Analyse:** Why is `dup2()` better than `close()` + `dup()` for redirection?

### 3.11 A simple shell (`p11`)

1. **Explain:** Describe the loop in a simple shell in five steps.
2. **Apply:** Write a complete shell in C that reads a command, forks, execs and waits.
3. **Analyse:** Why must the shell `fork()` instead of just calling `execve()` directly?

### 3.12 Parsing the command line (`p12`)

1. **Explain:** How does `strtok()` split a line, and what are the pitfalls?
2. **Apply:** Why does `execve()` fail if you forget to remove the newline from `fgets()`?
3. **Analyse:** What happens to `strtok()` if you call it again with a different string before you are finished?

### 3.13 Redirection and pipes (`p13`)

1. **Explain:** How does a pipe work, and which two file descriptors does `pipe()` give?
2. **Apply:** Write the code that connects `ls` to `grep` with a pipe.
3. **Analyse:** Why must the parent close the write end of the pipe before it can read to EOF?

### 3.14 Interprocess communication (`p14`)

1. **Explain:** Compare pipes, sockets, shared memory, message queues and signals.
2. **Apply:** Which IPC mechanism is best for transferring 1 GB between two processes on the same machine?
3. **Analyse:** Why is shared memory faster than a pipe, but harder to use correctly?

### 3.15 Why IPC is expensive (`p15`)

1. **Explain:** What costs does an IPC transfer have?
2. **Apply:** Compare the cost of a function call, a system call and an IPC transfer.
3. **Analyse:** Why is it often better to use threads than processes when data must be shared a lot?

### 3.16 Signals (`p16`)

1. **Explain:** What is a signal, and which signals cannot be caught?
2. **Apply:** Write a program that catches `SIGINT` and prints "interrupted" instead of terminating.
3. **Analyse:** Why is it dangerous to do almost anything inside a signal handler?

### 3.17 C program memory layout (`p17`)

1. **Explain:** Draw the memory layout and place text, data, BSS, heap and stack.
2. **Apply:** Where do `static int x;`, a global `int y = 5;`, and a local `int z;` go?
3. **Analyse:** Why is the order of the variables on the stack not guaranteed?

### 3.18 Pointers and arrays in C (`p18`)

1. **Explain:** What is the difference between `*`, `&` and `[]`?
2. **Apply:** What is printed?
   ```c
   int a[3] = {1,2,3};
   int *p = a;
   printf("%d %d\n", *(p+1), p[2]);
   ```
3. **Analyse:** Why are `a` and `&a[0]` equal, but `sizeof(a)` and `sizeof(p)` different?

### 3.19 File I/O in C (`p19`)

1. **Explain:** What is the difference between `fopen`/`fprintf`/`fclose` and `open`/`write`/`close`?
2. **Apply:** Write a program that writes the numbers 1 to 30, one per line, to `numbers.txt`.
3. **Analyse:** Why is it important to call `fclose()` or `fsync()` before you measure that the data is on disk?

### 3.20 Arguments to main (`p20`)

1. **Explain:** What are `argc` and `argv`, and what is in `argv[0]`?
2. **Apply:** Write a program that takes a number N and a string, and prints the string N times.
3. **Analyse:** Why is `atoi()` a poor choice for converting the argument, and what should you use instead?

---

## PART 4 – Threads and concurrency

**Prerequisites:** Parts 2 and 3, especially `k1` process, `k2` PCB and `p2` process management. A thread is defined *relative to* a process, so you must know the process concept first.

### 4.1 Why threads (`t1`)

1. **Explain:** Why do we introduce threads when we already have processes?
2. **Apply:** Name three situations where threads are clearly better than processes.
3. **Analyse:** Why is it imprecise to say that "threads are faster than processes"?

### 4.2 The thread abstraction (`t2`)

1. **Explain:** State the thread abstraction precisely.
2. **Apply:** Why do we say that each thread runs on its own *virtual* processor?
3. **Analyse:** Why is it important that the speed is *unpredictable* and not merely *variable*?

### 4.3 Thread versus process (`t3`)

1. **Explain:** Make a table of what threads share and what they have privately.
2. **Apply:** Two threads in the same process write to the same global variable. What is the consequence?
3. **Analyse:** Why is it precisely the shared heap that makes threads both useful and dangerous?

### 4.4 Thread control block (`t4`)

1. **Explain:** What does a TCB contain, and why is it needed?
2. **Apply:** What must be saved in a context switch between two threads in the same process?
3. **Analyse:** Why is a context switch between two threads in the same process cheaper than between two processes?

### 4.5 Thread life cycle (`t5`)

1. **Explain:** Draw the thread state diagram.
2. **Apply:** A thread calls `pthread_join()`. Which state does it enter?
3. **Analyse:** What is the difference between terminated and detached?

### 4.6 pthread_create (`t6`)

1. **Explain:** List the four parameters of `pthread_create()` and what each means.
2. **Apply:** Write the code that starts a thread that prints "hi".
3. **Analyse:** Why must the function have the signature `void *(*)(void *)`?

### 4.7 pthread_join (`t7`)

1. **Explain:** What does `pthread_join()` do, and what happens if you never call it?
2. **Apply:** How do you extract the return value from a thread?
3. **Analyse:** Why can you not join a detached thread?

### 4.8 pthread_exit and return value (`t8`)

1. **Explain:** How does a thread return a value?
2. **Apply:** Write a thread function that returns the sum of 1 to 1000.
3. **Analyse:** Why is it an error to return a pointer to a local variable from a thread function?

### 4.9 pthread_detach (`t9`)

1. **Explain:** What does `pthread_detach()` do?
2. **Apply:** When should you detach instead of joining?
3. **Analyse:** What leaks if you neither join nor detach?

### 4.10 Shared and private state (`t10`)

1. **Explain:** What is shared and what is private between threads?
2. **Apply:** Two threads do `counter++` 1000 times each. What does `counter` become, and why?
3. **Analyse:** Explain exactly which three machine instructions `counter++` consists of, and where the interleaving happens.

### 4.11 Context switch (`t11`)

1. **Explain:** What happens in a context switch, step by step?
2. **Apply:** Why does a context switch get more expensive the larger the cache you have?
3. **Analyse:** Why is there a trade-off between how often you switch and how much you gain from it?

### 4.12 User-level and kernel threads (`t12`)

1. **Explain:** Distinguish user-level threads, kernel threads and many-to-many.
2. **Apply:** A user-level thread blocks on I/O. What happens to the other threads in the process?
3. **Analyse:** Why is the many-to-many model hard to implement correctly?

### 4.13 Cooperative and preemptive threading (`t13`)

1. **Explain:** Distinguish cooperative and preemptive threading.
2. **Apply:** Which model requires a timer, and why?
3. **Analyse:** Why is cooperative threading dangerous if one thread enters an infinite loop?

### 4.14 yield (`t14`)

1. **Explain:** What does it mean that a thread yields?
2. **Apply:** Why is `yield()` useful in a cooperative model but almost superfluous in a preemptive one?
3. **Analyse:** Why is `yield()` not a guarantee that another thread actually runs?

### 4.15 Amdahl's law (`t15`)

1. **Explain:** Write Amdahl's law and explain each symbol.
2. **Apply:** 80 % of a program can be parallelised. What is the maximum speedup with 4 cores?
3. **Analyse:** What happens to the speedup as N goes to infinity, and why?

### 4.16 Threading a server (`t16`)

1. **Explain:** How do you make a sequential socket server multithreaded?
2. **Apply:** Rewrite `server.c` so that each connection is handled in its own thread.
3. **Analyse:** Why is it a problem that the threads share a global counter in this server?

### 4.17 Thread-safe shared counter (`t17`)

1. **Explain:** What is a lost update?
2. **Apply:** Two clients connect to the server and the counter should become 200. Why does it not?
3. **Analyse:** Why does this bug require several cores to show up reliably?

---

## PART 5 – Synchronisation: locks, CVs and semaphores

**Prerequisites:** Part 4, especially `t10` shared state. You cannot understand a lock without having seen the problem it solves.

### 5.1 Race condition (`s1`)

1. **Explain:** Define race condition.
2. **Apply:** Give an example with two threads and a shared counter, and show how the result depends on the timing.
3. **Analyse:** Why is a race condition not the same as a deadlock?

### 5.2 Critical section (`s2`)

1. **Explain:** Define critical section, and draw entry, critical and exit.
2. **Apply:** Find the smallest critical section in a function that sums 1 to 1000 and adds to a global sum.
3. **Analyse:** Why is it important that the critical section is as *small* as possible?

### 5.3 The three requirements (`s3`)

1. **Explain:** List and explain mutual exclusion, progress and bounded waiting.
2. **Apply:** Which requirement is broken if a thread can starve forever?
3. **Analyse:** Why is mutual exclusion alone not enough for a correct solution?

### 5.4 Atomic operation (`s4`)

1. **Explain:** What is an atomic operation, and why can an ordinary `++` not be used?
2. **Apply:** Describe test-and-set and compare-and-swap.
3. **Analyse:** Why must atomic operations be supported by the hardware?

### 5.5 Spinlock (`s5`)

1. **Explain:** What is a spinlock?
2. **Apply:** Write a spinlock with test-and-set.
3. **Analyse:** When is a spinlock better than a blocking lock, and when is it catastrophically bad?

### 5.6 Busy waiting (`s6`)

1. **Explain:** What is busy waiting?
2. **Apply:** Why is busy waiting acceptable on a multicore machine but not on a single-core machine?
3. **Analyse:** What is the connection between busy waiting and priority inversion?

### 5.7 Blocking lock (`s7`)

1. **Explain:** What does a blocking lock do when it is taken?
2. **Apply:** Describe what happens in the kernel when a thread blocks on a mutex.
3. **Analyse:** Why is a blocking lock more expensive for short critical sections?

### 5.8 Mutex (`s8`)

1. **Explain:** What is a mutex, and what does it mean that it has *ownership*?
2. **Apply:** Why can one thread not unlock a mutex that another thread owns?
3. **Analyse:** What is the difference between a mutex and a binary semaphore, and why does the difference matter?

### 5.9 pthread_mutex (`s9`)

1. **Explain:** How do you initialise and use a `pthread_mutex_t`?
2. **Apply:** Write the code that protects a shared counter with a mutex.
3. **Analyse:** What happens if you forget `pthread_mutex_unlock()` on one of the return paths?

### 5.10 Condition variable (`s10`)

1. **Explain:** What is a condition variable, and why must it be used together with a mutex?
2. **Apply:** Why is it an error to use a CV without a mutex?
3. **Analyse:** Why is a CV not a counter, while a semaphore is?

### 5.11 wait, signal and broadcast (`s11`)

1. **Explain:** What does `pthread_cond_wait()` do, and which lock does it release?
2. **Apply:** What is the difference between `signal()` and `broadcast()`, and when must you use `broadcast()`?
3. **Analyse:** Why must `pthread_cond_wait()` release the mutex atomically with the thread going to sleep?

### 5.12 Mesa semantics and the while loop (`s12`)

1. **Explain:** What are Mesa semantics, and what is the alternative?
2. **Apply:** Write the correct wait loop for a predicate.
3. **Analyse:** Why does `if` instead of `while` give a rare and hard-to-find bug?

### 5.13 Lost wakeup (`s13`)

1. **Explain:** What is a lost wakeup?
2. **Apply:** Show how a lost wakeup can occur without a mutex.
3. **Analyse:** Why does the mutex solve the problem, and what role does the order of `lock` and `while` play?

### 5.14 Spurious wakeup (`s14`)

1. **Explain:** What is a spurious wakeup?
2. **Apply:** Why is `while` necessary even when you know the signal was sent?
3. **Analyse:** Why is a spurious wakeup *permitted* behaviour in POSIX?

### 5.15 Semaphore (`s15`)

1. **Explain:** What is a semaphore, and what do P and V do?
2. **Apply:** Trace the value through: `sem_init(&s, 0, 2)`, then `sem_wait` three times and `sem_post` once.
3. **Analyse:** Why are P and V atomic, and what would happen if they were not?

### 5.16 Binary and counting semaphore (`s16`)

1. **Explain:** Distinguish a binary and a counting semaphore.
2. **Apply:** What do you use a counting semaphore for when you want to limit the number of concurrent connections to 10?
3. **Analyse:** Why can a binary semaphore not be used as a mutex without further ado?

### 5.17 Semaphore as a lock (`s17`)

1. **Explain:** Which initial value makes a semaphore act as a lock?
2. **Apply:** Write the code that uses a semaphore as a mutex.
3. **Analyse:** What is the difference between `sem_wait`/`sem_post` and `lock`/`unlock` with respect to who can release?

### 5.18 Monitor (`s18`)

1. **Explain:** What is a monitor?
2. **Apply:** What advantages does a monitor give over raw mutex and CV?
3. **Analyse:** Why is a monitor a *language construct* and not just a library?

### 5.19 Producer and consumer (`s19`)

1. **Explain:** Describe the bounded buffer problem.
2. **Apply:** Implement it with two semaphores and one mutex.
3. **Analyse:** Why must `sem_wait(&empty)` come before `sem_wait(&full)` in the producer, and what happens if you swap them?

### 5.20 Readers and writers (`s20`)

1. **Explain:** Describe the problem and the three variants.
2. **Apply:** Which variant gives the writer priority, and why can readers starve then?
3. **Analyse:** Why is it hard to give both readers and writers fairness at the same time?

### 5.21 Barging (`s21`)

1. **Explain:** What is barging?
2. **Apply:** How can barging cause a thread to starve?
3. **Analyse:** Why is barging permitted in Mesa semantics?

### 5.22 Why semaphores are harmful (`s22`)

1. **Explain:** What is the main objection to semaphores compared with mutex + CV?
2. **Apply:** Give an example where a semaphore is misused in a way a mutex would have prevented.
3. **Analyse:** Why is this a *structural* problem and not just a question of discipline?

### 5.23 Optimising a critical section (`s23`)

1. **Explain:** What is the principle for making a critical section minimal?
2. **Apply:** `mutex.c` holds the lock around the whole `for` loop. Rewrite it so the threads can work in parallel.
3. **Analyse:** Why is this a performance bug and not a correctness bug?

---

## PART 6 – Multi-object, performance and deadlock

**Prerequisites:** Part 5, especially `s5` spinlock and `s8` mutex. Deadlock is defined relative to locks, so the lock concept must be solid.

### 6.1 Lock contention (`a1`)

1. **Explain:** What is lock contention?
2. **Apply:** Why does performance get worse than linear when many threads compete for the same lock?
3. **Analyse:** Why does adding more cores not help when contention is high?

### 6.2 Cache coherence (`a2`)

1. **Explain:** What is cache coherence, and why is it needed?
2. **Apply:** Core 1 writes to address X. What must happen to core 2's copy?
3. **Analyse:** Why is coherence traffic a bottleneck even when the data is small?

### 6.3 False sharing (`a3`)

1. **Explain:** What is false sharing?
2. **Apply:** Two threads update their own `int` in the same array. Why is it slow?
3. **Analyse:** How do you fix it, and why does the fix work?

### 6.4 Memory ordering and barriers (`a4`)

1. **Explain:** What is a memory barrier, and why is it needed?
2. **Apply:** Why can a compiler reorder two writes that look independent?
3. **Analyse:** Why is memory ordering a problem on multicore systems but not on single-core systems?

### 6.5 Fine-grained and coarse-grained locking (`a5`)

1. **Explain:** Distinguish fine-grained and coarse-grained locking.
2. **Apply:** You have a hash table with 1024 buckets. How do you lock it fine-grained?
3. **Analyse:** Why does the deadlock risk increase when you go from coarse to fine?

### 6.6 Lock ordering and hierarchy (`a6`)

1. **Explain:** What is a global lock order, and why does it work?
2. **Apply:** Two threads take locks A and B in opposite order. Show the deadlock, and fix it.
3. **Analyse:** Why is it hard to enforce lock ordering in a large system?

### 6.7 MCS lock (`a7`)

1. **Explain:** How does an MCS lock work?
2. **Apply:** Why does each thread spin on its own node instead of on the lock itself?
3. **Analyse:** Why does MCS give constant coherence traffic while an ordinary spinlock gives linear?

### 6.8 RCU (`a8`)

1. **Explain:** How does read-copy-update work?
2. **Apply:** How many writers can be active at once in RCU?
3. **Analyse:** Why is RCU only suitable when readers vastly outnumber writers?

### 6.9 Deadlock (`a9`)

1. **Explain:** Define deadlock.
2. **Apply:** Give a minimal example with two threads and two locks.
3. **Analyse:** Why is deadlock a *system* problem and not a *program* problem?

### 6.10 Coffman's four conditions (`a10`)

1. **Explain:** List and explain the four conditions.
2. **Apply:** Which condition is broken by lock ordering?
3. **Analyse:** Why must *all four* hold at once for deadlock to occur?

### 6.11 Prevention (`a11`)

1. **Explain:** What is deadlock prevention?
2. **Apply:** Give one measure per condition that removes it.
3. **Analyse:** Why is prevention often too costly in practice?

### 6.12 Avoidance and Banker's algorithm (`a12`)

1. **Explain:** What is deadlock avoidance, and what does Banker's algorithm require?
2. **Apply:** Why can Banker's algorithm refuse a request even though the resources exist?
3. **Analyse:** Why is Banker's algorithm rarely used in real operating systems?

### 6.13 Detection and recovery (`a13`)

1. **Explain:** How do you detect a deadlock?
2. **Apply:** Describe the reduction algorithm.
3. **Analyse:** Why is recovery often harder than detection?

### 6.14 Safe state (`a14`)

1. **Explain:** What is a safe state?
2. **Apply:** Why is a safe state not the same as a deadlock-free state?
3. **Analyse:** Why is it conservative to allow only safe states?

### 6.15 Starvation and livelock (`a15`)

1. **Explain:** Distinguish starvation, livelock and deadlock.
2. **Apply:** Give an example of livelock with two threads that keep yielding to each other.
3. **Analyse:** Why is livelock harder to detect than deadlock?

### 6.16 Priority inversion and inheritance (`a16`)

1. **Explain:** What is priority inversion?
2. **Apply:** Describe the Mars Pathfinder problem and the solution.
3. **Analyse:** Why does priority inheritance solve the problem, and what is the cost?

### 6.17 Fixing a semaphore deadlock (`a17`)

1. **Explain:** What is the bug in `sem-deadlock.c`?
2. **Apply:** Rewrite the code so the deadlock disappears.
3. **Analyse:** Why is it enough to swap the order of two `sem_wait` calls?

---

## PART 7 – Scheduling

**Prerequisites:** Parts 4 and 5, especially `t5` thread life cycle and `t11` context switch. Scheduling is choosing among threads in the ready state.

### 7.1 Scheduler and dispatcher (`c1`)

1. **Explain:** Distinguish the scheduler and the dispatcher.
2. **Apply:** Which of them calls the context switch?
3. **Analyse:** Why is it useful to separate them, from a policy/mechanism perspective?

### 7.2 Metrics (`c2`)

1. **Explain:** Define response, turnaround, wait, throughput and fairness.
2. **Apply:** A job arrives at t=0, starts at t=2 and finishes at t=10. Compute response, turnaround and wait.
3. **Analyse:** Why can two metrics point in opposite directions, and which should be prioritised when?

### 7.3 FIFO and FCFS (`c3`)

1. **Explain:** How does FIFO work?
2. **Apply:** Three jobs of length 20, 1 and 1 arrive at the same time. Compute the average response.
3. **Analyse:** Why is FIFO optimal for turnaround but poor for response?

### 7.4 The convoy effect (`c4`)

1. **Explain:** What is the convoy effect?
2. **Apply:** Show it with numbers.
3. **Analyse:** Why does it hit I/O-heavy systems especially hard?

### 7.5 SJF (`c5`)

1. **Explain:** How does SJF work, and which assumption does it build on?
2. **Apply:** Four jobs of length 100, 5, 5, 5 arrive at the same time. Compute the average response for FIFO and SJF.
3. **Analyse:** Why is SJF optimal for response, and why is it still not directly implementable?

### 7.6 STCF (`c6`)

1. **Explain:** How does STCF differ from SJF?
2. **Apply:** Why does STCF give optimal turnaround?
3. **Analyse:** Why can STCF cause starvation?

### 7.7 Round robin (`c7`)

1. **Explain:** How does round robin work?
2. **Apply:** Jobs 20, 1, 5, 2 with quantum 2. Build the timeline and compute the average response, turnaround and wait.
3. **Analyse:** Why is RR fair but not optimal for turnaround?

### 7.8 The significance of the time quantum (`c8`)

1. **Explain:** What happens to overhead and response when the quantum increases?
2. **Apply:** What happens when the quantum goes to infinity, and when it goes to zero?
3. **Analyse:** Why is it a trade-off, and what determines the optimal quantum?

### 7.9 Priority queue (`c9`)

1. **Explain:** How does a priority queue work?
2. **Apply:** Why is aging needed?
3. **Analyse:** Why is a static priority dangerous in an interactive system?

### 7.10 MLFQ (`c10`)

1. **Explain:** How does MLFQ work?
2. **Apply:** How does MLFQ avoid punishing an interactive job for giving up the CPU?
3. **Analyse:** Why is MLFQ an approximation to SJF without knowing the job lengths?

### 7.11 Multiprocessor scheduling (`c11`)

1. **Explain:** Distinguish a global and a per-core queue.
2. **Apply:** What is work stealing, and why is it needed?
3. **Analyse:** Why are load balancing and cache affinity in conflict?

### 7.12 Cache affinity (`c12`)

1. **Explain:** What is cache affinity?
2. **Apply:** Why is it more expensive to migrate a thread than to let it stay?
3. **Analyse:** Why is it a trade-off between affinity and load balancing?

### 7.13 Real-time scheduling (`c13`)

1. **Explain:** Distinguish Rate Monotonic and EDF.
2. **Apply:** Why is EDF optimal?
3. **Analyse:** Why is Rate Monotonic simpler to implement but less efficient?

### 7.14 Computing an RR schedule (`c14`)

1. **Explain:** How do you set up a timeline for RR?
2. **Apply:** Jobs 20, 1, 5, 2 with quantum 5. Compute all three metrics.
3. **Analyse:** Why do the answers differ from quantum 2, and what does that say about the role of the quantum?

---

## PART 8 – Address translation

**Prerequisites:** Part 2, especially `k4` the address space and `k12` safe mode transfer. You must know what an address space is before you can translate addresses in it.

### 8.1 Virtual and physical address (`m1`)

1. **Explain:** Distinguish a virtual and a physical address.
2. **Apply:** Why do two processes see the same virtual address but different physical ones?
3. **Analyse:** Why is it correct to say that a virtual address is an *abstraction*?

### 8.2 MMU (`m2`)

1. **Explain:** What does the MMU do, and where does it sit?
2. **Apply:** What happens with an address that is not mapped?
3. **Analyse:** Why must the MMU be hardware and not software?

### 8.3 Base and bounds (`m3`)

1. **Explain:** How do base and bounds work?
2. **Apply:** Base = 1000, bound = 500. Which virtual addresses are legal?
3. **Analyse:** Why does base and bounds give no sharing between processes?

### 8.4 Limitations of base and bounds (`m4`)

1. **Explain:** List four limitations.
2. **Apply:** Why can the heap not grow with base and bounds?
3. **Analyse:** Why is fragmentation a problem even though each process is contiguous?

### 8.5 Segmentation (`m5`)

1. **Explain:** How does segmentation work?
2. **Apply:** Why does segmentation give sharing and protection per segment?
3. **Analyse:** Why does segmentation not solve the fragmentation problem?

### 8.6 Segment table (`m6`)

1. **Explain:** What does a segment table contain?
2. **Apply:** Segment 2 has base 90 and length 100. Is address 150 legal?
3. **Analyse:** Why must the length be checked and not just the base?

### 8.7 Paging (`m7`)

1. **Explain:** How does paging work?
2. **Apply:** Why can the pages lie anywhere in physical memory?
3. **Analyse:** Why does paging remove the *external* fragmentation problem but not the *internal* one?

### 8.8 Page and frame (`m8`)

1. **Explain:** Distinguish a page and a frame.
2. **Apply:** Why must they have the same size?
3. **Analyse:** Why is the page size always a power of two?

### 8.9 Address decomposition (`m9`)

1. **Explain:** How do you split a virtual address into VPN and offset?
2. **Apply:** Page size 256 bytes, address 1000. Find the VPN and the offset.
3. **Analyse:** Why is the offset the same in the virtual and the physical address?

### 8.10 Page table and PTE (`m10`)

1. **Explain:** What does a PTE contain?
2. **Apply:** What does it mean that the present bit is 0?
3. **Analyse:** Why are both the dirty and the reference bit needed?

### 8.11 Physical address (`m11`)

1. **Explain:** How do you compute the physical address from the PFN and the offset?
2. **Apply:** PFN = 6, page size 256, offset = 234. Find the physical address.
3. **Analyse:** Why is the physical address not just PFN + offset?

### 8.12 Multi-level page table (`m12`)

1. **Explain:** How does a two-level page table work?
2. **Apply:** Why does it save space?
3. **Analyse:** Why does it cost more per lookup?

### 8.13 Page table size (`m13`)

1. **Explain:** How do you compute the number of pages and the number of PTEs?
2. **Apply:** 20-bit virtual address, 256-byte pages. How many pages and how many PTEs?
3. **Analyse:** How does the answer change with two-level paging and 16 KB pages?

### 8.14 Inverted page table (`m14`)

1. **Explain:** How does an inverted page table work?
2. **Apply:** Why is it space-saving?
3. **Analyse:** Why is lookup harder?

### 8.15 TLB (`m15`)

1. **Explain:** What is the TLB, and what does it cache?
2. **Apply:** How many memory accesses does a lookup cost with and without a TLB hit?
3. **Analyse:** Why is the TLB hit rate so important for performance?

### 8.16 TLB flush on switch (`m16`)

1. **Explain:** Why must the TLB be flushed on a process switch?
2. **Apply:** What is an ASID, and how does it avoid the flush?
3. **Analyse:** Why is the flush especially expensive for a context switch?

### 8.17 Page fault (`m17`)

1. **Explain:** Describe the whole page fault sequence step by step.
2. **Apply:** What happens if the page does not exist on disk either?
3. **Analyse:** Why must the instruction be re-executed after the page has been fetched?

### 8.18 Demand paging (`m18`)

1. **Explain:** What is demand paging?
2. **Apply:** Why is starting a large program faster with demand paging?
3. **Analyse:** Why can demand paging give worse performance than loading everything in advance?

### 8.19 Copy-on-write (`m19`)

1. **Explain:** How does copy-on-write work?
2. **Apply:** Why is COW useful on `fork()`?
3. **Analyse:** Why must the page be marked read-only, and what happens if it is not?

### 8.20 Zero-on-reference (`m20`)

1. **Explain:** What is zero-on-reference?
2. **Apply:** Why is it useful for security?
3. **Analyse:** Why is it better than zeroing at allocation?

### 8.21 Protection bits (`m21`)

1. **Explain:** List the protection bits and what they mean.
2. **Apply:** Which rights should the text segment have?
3. **Analyse:** Why is it dangerous to give the heap execute permission?

### 8.22 ASLR (`m22`)

1. **Explain:** What is ASLR?
2. **Apply:** Which parts are randomised?
3. **Analyse:** Why is ASLR weaker on a 32-bit machine?

### 8.23 Software protection (`m23`)

1. **Explain:** Why can the kernel not trust a pointer from the user?
2. **Apply:** What does `copy_from_user()` do?
3. **Analyse:** Why is pointer validation a security requirement and not just a courtesy?

### 8.24 Segmented paging (`m24`)

1. **Explain:** How are segmentation and paging combined?
2. **Apply:** Why does x86-64 use almost only paging in practice?
3. **Analyse:** What is the advantage of having both mechanisms?

---

## PART 9 – Caching and virtual memory

**Prerequisites:** Part 8, especially `m17` page fault and `m10` PTE. You cannot understand a replacement policy without knowing what a page fault is.

### 9.1 The cache principle (`v1`)

1. **Explain:** What is a cache, and which assumption does it build on?
2. **Apply:** Why does a processor have several cache levels?
3. **Analyse:** Why is a cache only useful if the access pattern has locality?

### 9.2 Temporal locality (`v2`)

1. **Explain:** Define temporal locality.
2. **Apply:** Give a code example with strong temporal locality.
3. **Analyse:** Why is a loop that reads the same variable many times a good case?

### 9.3 Spatial locality (`v3`)

1. **Explain:** Define spatial locality.
2. **Apply:** Why is array traversal cache-friendly?
3. **Analyse:** Why is there a big difference between row-wise and column-wise traversal of a 2D array?

### 9.4 The memory hierarchy (`v4`)

1. **Explain:** Describe the hierarchy with numbers for size and latency.
2. **Apply:** Why is it a good idea to have a small and fast cache in front of a large and slow one?
3. **Analyse:** Why is it a trade-off between hit rate and hit time?

### 9.5 Cache line (`v5`)

1. **Explain:** What is a cache line, and why is it larger than one word?
2. **Apply:** Why do we fetch 64 bytes when we only need 4?
3. **Analyse:** Why can a large line both help and hurt?

### 9.6 Hit and miss (`v6`)

1. **Explain:** Distinguish a hit and a miss, and the three types of miss.
2. **Apply:** Classify: the first access to an array, an access that collides in a direct-mapped cache, and an access after the line was evicted.
3. **Analyse:** Why is it important to distinguish the miss types when you optimise?

### 9.7 Direct-mapped cache (`v7`)

1. **Explain:** How does a direct-mapped cache work?
2. **Apply:** Why do two addresses that map to the same set conflict?
3. **Analyse:** Why is a direct-mapped cache cheap but poor under conflict?

### 9.8 Set-associative cache (`v8`)

1. **Explain:** How does a set-associative cache work?
2. **Apply:** Why is 8-way a common choice?
3. **Analyse:** Why is it a trade-off between associativity and hit time?

### 9.9 Fully associative cache (`v9`)

1. **Explain:** How does a fully associative cache work?
2. **Apply:** Why is it used for the TLB but not for L1?
3. **Analyse:** Why is the search expensive?

### 9.10 Cache address decomposition (`v10`)

1. **Explain:** How is an address split into tag, index and offset?
2. **Apply:** 64-byte lines, 256 sets. How many bits go to each part?
3. **Analyse:** Why does the index determine the set and the tag determine whether it is a hit?

### 9.11 Replacement policy (`v11`)

1. **Explain:** Describe MIN, LRU, FIFO, random and clock.
2. **Apply:** Why is MIN not implementable?
3. **Analyse:** Why is LRU better than FIFO but more expensive?

### 9.12 Belady's anomaly (`v12`)

1. **Explain:** What is Belady's anomaly?
2. **Apply:** Why does it hit FIFO and not LRU?
3. **Analyse:** What does the anomaly say about the relationship between cache size and performance?

### 9.13 Stack algorithms (`v13`)

1. **Explain:** What is a stack algorithm?
2. **Apply:** Is LRU a stack algorithm? Justify.
3. **Analyse:** Why is the stack property useful when you choose a cache size?

### 9.14 Write-through and write-back (`v14`)

1. **Explain:** Distinguish write-through and write-back.
2. **Apply:** Which one needs the dirty bit, and why?
3. **Analyse:** Why is write-back faster but more dangerous on a power failure?

### 9.15 Working set (`v15`)

1. **Explain:** What is the working set?
2. **Apply:** Why does the working set depend on the time window?
3. **Analyse:** Why is the working set useful for sizing memory?

### 9.16 Thrashing (`v16`)

1. **Explain:** What is thrashing?
2. **Apply:** How do you detect that the system is thrashing?
3. **Analyse:** Why does increasing the degree of multiprogramming not help when the system is thrashing?

### 9.17 Page fault rate (`v17`)

1. **Explain:** How do you compute the page fault rate?
2. **Apply:** 10 page faults in 100 references. What is the rate?
3. **Analyse:** Why is the page fault rate a better measure than the number of page faults?

### 9.18 Computing MIN, FIFO and LRU (`v18`)

1. **Explain:** How do you set up a simulation?
2. **Apply:** The reference string A B C A D B E F A C D with 3 frames. Compute the number of page faults for MIN, FIFO and LRU.
3. **Analyse:** Why does MIN give the fewest page faults, and why can FIFO give more than LRU?

### 9.19 Memory-mapped files (`v19`)

1. **Explain:** What does `mmap()` do?
2. **Apply:** Why is `mmap` faster than `read` for large files?
3. **Analyse:** Why is `mmap` not always faster?

### 9.20 Page cache and buffer cache (`v20`)

1. **Explain:** What is the buffer cache?
2. **Apply:** Why is it fast to read a file twice?
3. **Analyse:** Why can the buffer cache make a write "succeed" before it is on disk?

### 9.21 Swap (`v21`)

1. **Explain:** What is swap?
2. **Apply:** Why is swap necessary for demand paging?
3. **Analyse:** Why is swap on an SSD both better and worse than on a mechanical disk?

---

## PART 10 – Storage and file systems

**Prerequisites:** Part 3, especially `p7` file descriptor and `p8` three levels of file access. A file system is the implementation behind the file abstraction.

### 10.1 Persistence (`f1`)

1. **Explain:** What does persistence mean, and why is it hard?
2. **Apply:** Why is RAM not persistent?
3. **Analyse:** Why is the order of the writes important for persistence?

### 10.2 Mechanical disk (`f2`)

1. **Explain:** Describe seek, rotational delay and transfer.
2. **Apply:** A disk rotates at 7200 RPM. What is the average rotational delay?
3. **Analyse:** Why is seek the dominant cost?

### 10.3 SSD and flash (`f3`)

1. **Explain:** What is an erase block, and why must flash be erased in blocks?
2. **Apply:** What is write amplification?
3. **Analyse:** Why is wear levelling needed?

### 10.4 Disk scheduling (`f4`)

1. **Explain:** Describe FCFS, SSTF, SCAN and C-SCAN.
2. **Apply:** Why is SSTF not optimal for fairness?
3. **Analyse:** Why is disk scheduling less important on an SSD?

### 10.5 RAID (`f5`)

1. **Explain:** Describe RAID 0, 1, 4, 5 and 6.
2. **Apply:** Why does RAID 5 survive one disk failure but not two?
3. **Analyse:** Why is RAID 5 poor for write-intensive workloads?

### 10.6 The file system abstraction (`f6`)

1. **Explain:** What is a file, and what is a directory?
2. **Apply:** Why is a file a byte sequence and not a record sequence?
3. **Analyse:** Why is it an advantage that the file system does not interpret the contents?

### 10.7 File system API (`f7`)

1. **Explain:** List the most important system calls.
2. **Apply:** Write the code that creates, writes and deletes a file.
3. **Analyse:** Why is `unlink()` the name for deletion in Unix?

### 10.8 Metadata and inode (`f8`)

1. **Explain:** What does an inode contain, and what does it not contain?
2. **Apply:** Why is the file name not in the inode?
3. **Analyse:** Why is it a problem that the inode number is visible to the user?

### 10.9 Directory (`f9`)

1. **Explain:** What does a directory do?
2. **Apply:** How do you find the inode of `/home/ola/file.txt`?
3. **Analyse:** Why is directory lookup a bottleneck for large directories?

### 10.10 Hard link and symbolic link (`f10`)

1. **Explain:** Distinguish a hard link and a symbolic link.
2. **Apply:** What is the link count after `ln a b` and `ln -s a c`?
3. **Analyse:** Why can you not make a hard link to a directory?

### 10.11 FAT (`f11`)

1. **Explain:** How does FAT allocate blocks?
2. **Apply:** Why is FAT poor for large files?
3. **Analyse:** Why is FAT simple but fragile?

### 10.12 FAT volume size (`f12`)

1. **Explain:** How do you compute the largest volume?
2. **Apply:** A 32-bit table with 4 reserved bits and 4096-byte blocks. What is the largest volume?
3. **Analyse:** Why is the answer 1 TB and not 4 TB?

### 10.13 FFS (`f13`)

1. **Explain:** What characterises FFS?
2. **Apply:** Why does FFS use cylinder groups?
3. **Analyse:** Why is the inode array better than a linked list?

### 10.14 FFS allocation (`f14`)

1. **Explain:** How does first fit work?
2. **Apply:** Given the layout in the exam, write the commands that produce it.
3. **Analyse:** Why does first fit cause fragmentation?

### 10.15 NTFS and MFT (`f15`)

1. **Explain:** What is the MFT?
2. **Apply:** Where is the file name stored in NTFS?
3. **Analyse:** Why is the MFT better than FAT for many small files?

### 10.16 Resident and non-resident data (`f16`)

1. **Explain:** What does resident mean?
2. **Apply:** Why is it an advantage for small files?
3. **Analyse:** Why can large files not be resident?

### 10.17 File system comparison (`f17`)

1. **Explain:** List the comparison criteria.
2. **Apply:** Compare FAT and NTFS for a digital camera.
3. **Analyse:** Why is FAT the right choice for the camera but the wrong one for a server?

### 10.18 Journaling (`f18`)

1. **Explain:** How does journaling work?
2. **Apply:** What happens if the power fails in the middle of a write?
3. **Analyse:** Why is journaling not enough to guarantee that the data has been written?

### 10.19 Copy-on-write file system (`f19`)

1. **Explain:** How does a COW file system give crash consistency?
2. **Apply:** What is a snapshot?
3. **Analyse:** Why are COW file systems poor for write-intensive workloads?

### 10.20 fsck and crash consistency (`f20`)

1. **Explain:** What does fsck do?
2. **Apply:** Why is fsck slow on large file systems?
3. **Analyse:** Why is fsck a sign that the file system is not crash-consistent?

### 10.21 VFS and the page cache (`f21`)

1. **Explain:** What is VFS?
2. **Apply:** Why can you read a file on a USB stick without knowing it is FAT?
3. **Analyse:** Why is VFS a layer and not a file system?

### 10.22 File system operations in C (`f22`)

1. **Explain:** How do you write a file in C?
2. **Apply:** Write the code that writes 100 KB, flushes and deletes the file, with timing.
3. **Analyse:** Why is `fsync()` necessary to measure correctly?

### 10.23 Computing an FFS layout (`f23`)

1. **Explain:** How do you read an FFS layout?
2. **Apply:** Given the layout, write the commands that produce it.
3. **Analyse:** Why is the order of the commands decisive?

---

## PART 11 – Security

**Prerequisites:** Parts 1 and 2, especially `g12` TCB and `k12` safe mode transfer. Security is protecting the boundary you have already built.

### 11.1 Threat model (`x1`)

1. **Explain:** What is a threat model, and which three questions does it answer?
2. **Apply:** Build a threat model for an online bank.
3. **Analyse:** Why is a threat model necessary to judge whether a measure is useful?

### 11.2 Authentication and authorisation (`x2`)

1. **Explain:** Distinguish authentication and authorisation.
2. **Apply:** Classify: passwords, file permissions, and `sudo`.
3. **Analyse:** Why is it a security error to mix them up?

### 11.3 Least privilege (`x3`)

1. **Explain:** What is least privilege?
2. **Apply:** Which of these violate the principle: running a web server as root, minimising kernel code, and removing setuid programs?
3. **Analyse:** Why is least privilege hard to implement in practice?

### 11.4 TCB and attack surface (`x4`)

1. **Explain:** What is the attack surface?
2. **Apply:** Why is a microkernel safer?
3. **Analyse:** Why is it not enough to make the TCB small?

### 11.5 Passwords and salt (`x5`)

1. **Explain:** Why are passwords salted?
2. **Apply:** What is a rainbow table?
3. **Analyse:** Why is a slow KDF necessary even with salt?

### 11.6 Setuid and effective UID (`x6`)

1. **Explain:** What does the setuid bit do?
2. **Apply:** Why is `passwd` a setuid program?
3. **Analyse:** Why are setuid programs a major risk?

### 11.7 Access control (`x7`)

1. **Explain:** Distinguish ACL and capabilities, and DAC and MAC.
2. **Apply:** Which model do Unix file permissions use?
3. **Analyse:** Why is DAC insufficient in a military system?

### 11.8 Buffer overflow on the stack (`x8`)

1. **Explain:** What happens when a buffer on the stack is overwritten?
2. **Apply:** Draw the stack before and after an overflow.
3. **Analyse:** Why does this give the attacker control of the program flow?

### 11.9 Buffer overflow on the heap (`x9`)

1. **Explain:** What happens when a buffer on the heap is overwritten?
2. **Apply:** What can an attacker achieve?
3. **Analyse:** Why is a heap overflow sometimes harder to exploit than a stack overflow?

### 11.10 Dangerous functions (`x10`)

1. **Explain:** Why is `gets()` dangerous?
2. **Apply:** Rewrite the code with `fgets()`.
3. **Analyse:** Why is `strcpy()` also dangerous, and what do you use instead?

### 11.11 Countermeasures (`x11`)

1. **Explain:** Describe stack canary, NX/DEP, ASLR and RELRO.
2. **Apply:** Which measure stops a return-to-stack attack?
3. **Analyse:** Why is none of them sufficient alone?

### 11.12 ROP and return-to-libc (`x12`)

1. **Explain:** What is return-to-libc, and what is ROP?
2. **Apply:** Why does ROP work even with NX enabled?
3. **Analyse:** How does ASLR counter ROP?

### 11.13 TOCTOU (`x13`)

1. **Explain:** What is TOCTOU?
2. **Apply:** Give an example with a file that is checked and then opened.
3. **Analyse:** How do you fix it?

### 11.14 Confused deputy (`x14`)

1. **Explain:** What is a confused deputy?
2. **Apply:** Give an example with a setuid program.
3. **Analyse:** Why is the problem structural and not a bug in one function?

### 11.15 Symmetric and asymmetric crypto (`x15`)

1. **Explain:** Distinguish symmetric and asymmetric crypto.
2. **Apply:** Why does TLS use both?
3. **Analyse:** Why is asymmetric crypto not used for all data?

### 11.16 Hash, MAC and signature (`x16`)

1. **Explain:** Distinguish a hash, a MAC and a digital signature.
2. **Apply:** What does a signature give that a MAC does not?
3. **Analyse:** Why can you not use a hash alone as a signature?

### 11.17 TLS and key exchange (`x17`)

1. **Explain:** How is asymmetric crypto used in TLS?
2. **Apply:** What happens in a TLS handshake?
3. **Analyse:** Why is certificate validation the critical point?

### 11.18 DoS and sandboxing (`x18`)

1. **Explain:** What is DoS, and what is sandboxing?
2. **Apply:** How does a sandbox protect against malicious code?
3. **Analyse:** Why is sandboxing never completely secure?
