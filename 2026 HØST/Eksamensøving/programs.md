# IDATT2202 - Programming Tasks

**What this is.** A set of small programming tasks that teach the *ideas* behind the concepts in [Mind-map.html](<Mind-map.html>). Each task names the concepts it covers (with the same node IDs as the map), says whether to write it in **C23** or **C++23**, and gives you a goal, a short list of requirements, and - where it saves you boilerplate - a starter framework.

**Language choice.** Emulation tasks are **C++23** (you get classes, `std::atomic`, `std::vector`, and no manual memory management). Real system tasks are **C23** (the exam uses C and the UNIX API: `fork`, `execve`, `wait`, `pipe`, `dup2`, `sigaction`, `pthread_*`). Every task says which one to use.

**Concept markers.** Inside the code, mark each concept at the line where it lives with a comment of exactly this form:

```c
// * Concept name
```

Use the concept name from the mind map (for example `// * Copy-on-write`, `// * Round robin`, `// * Coffman's four conditions`). The markers are how you check that you actually implemented the idea and not just something that happens to compile.

**Build commands.** On the Ubuntu machine (or WSL / MSYS2 with GCC 16):

```sh
gcc  -std=c23   -Wall -Wextra -O2 -pthread task.c   -o task
g++  -std=c++23 -Wall -Wextra -O2 -pthread task.cpp -o task
```

`-pthread` is needed for anything that uses `pthread_*` or `sem_t`. `-O2` matters for the timing tasks (false sharing, IPC cost, cache). For the security tasks you will also use `-fno-stack-protector`, `-z execstack`, and `-no-pie` - those are called out in the task.

**Sizes.** `S` ≈ 20-50 lines, `M` ≈ 50-100 lines, `L` ≈ 100-200 lines. Most tasks are `S` or `M`. The `L` tasks are the ones where the concept genuinely needs a small framework (scheduler, cache simulator, page replacement, user-level threads).

**How to work.** Write the code yourself before looking anything up. When it runs, check the *Check* line - that is the observation that proves you understood the concept, not just that the program compiled.

---

## Contents

- [Part 1 - Foundations](#part-1--foundations)
- [Part 2 - The kernel abstraction](#part-2--the-kernel-abstraction)
- [Part 3 - The programming interface](#part-3--the-programming-interface)
- [Part 4 - Threads and concurrency](#part-4--threads-and-concurrency)
- [Part 5 - Synchronisation](#part-5--synchronisation)
- [Part 6 - Multi-object, performance and deadlock](#part-6--multi-object-performance-and-deadlock)
- [Part 7 - Scheduling](#part-7--scheduling)
- [Part 8 - Address translation](#part-8--address-translation)
- [Part 9 - Caching and virtual memory](#part-9--caching-and-virtual-memory)
- [Part 10 - Storage and file systems](#part-10--storage-and-file-systems)
- [Part 11 - Security](#part-11--security)
- [Concept coverage table](#concept-coverage-table)

---

## Part 1 - Foundations

### T1 - Virtual disk: abstraction, multiplexing, isolation (`g2`, `g3`, `g4`, `g5`)

**Concepts:** `g2` Abstraction · `g3` Multiplexing · `g4` Isolation · `g5` Virtualisation
**Language:** C23 · **Size:** S

**Goal.** Build a tiny "virtual disk" on top of a plain `unsigned char disk[4096]`. The raw array is the hardware; the API you write is the operating system.

**Requirements.**
- `struct vdisk { unsigned char data[4096]; };`
- `struct handle { struct vdisk *disk; size_t base, len, pos; };`
- `vdisk_open(vdisk, base, len)` returns a handle; `vdisk_read(h, buf, n)` and `vdisk_write(h, buf, n)` move `pos` and refuse to go past `len`.
- Open two handles over disjoint regions of the same disk. Show that one cannot read the other's bytes.
- Print the handle's own address space as `0 .. len-1` even though the backing bytes live at `base .. base+len-1`.

**Starter.**

```c
#include <stdio.h>
#include <string.h>
#include <stddef.h>

struct vdisk { unsigned char data[4096]; };

struct handle {
    struct vdisk *disk;
    size_t base, len, pos;
};

// * Abstraction
// The caller never sees `disk->data`; it only sees open/read/write/close.
struct handle vdisk_open(struct vdisk *d, size_t base, size_t len) {
    return (struct handle){ .disk = d, .base = base, .len = len, .pos = 0 };
}

// * Multiplexing
// Two handles share one physical array.
// * Isolation
// Each handle is bounded to [base, base+len); a read past `len` fails.
// * Virtualisation
// Inside a handle the address space is 0..len-1, not base..base+len-1.
int vdisk_read(struct handle *h, void *buf, size_t n) {
    if (h->pos + n > h->len) return -1;
    memcpy(buf, h->disk->data + h->base + h->pos, n);
    h->pos += n;
    return 0;
}

int main(void) {
    struct vdisk d = {0};
    struct handle a = vdisk_open(&d, 0, 64);
    struct handle b = vdisk_open(&d, 64, 64);
    const char *msg = "hello";
    vdisk_write(&a, msg, 5);
    char out[8] = {0};
    vdisk_read(&b, out, 5);          /* must fail: b cannot see a's region */
    printf("b read: %d\n", vdisk_read(&b, out, 5));
    return 0;
}
```

**Check.** `vdisk_read(&b, ...)` returns `-1`. If you remove the bounds check, `b` reads `a`'s bytes - that is the isolation failure.

---

### T2 - Privilege levels, traps and system calls (`g11`, `k5`, `k6`, `k7`, `k9`, `k10`, `k14`, `k15`)

**Concepts:** `g11` ISA and privileged instructions · `k5` Dual-mode operation · `k6` Privileged instructions · `k7` Mode transfer · `k9` Trap · `k10` Exception · `k14` The trap table · `k15` System call
**Language:** C++23 · **Size:** L

**Goal.** Write a tiny instruction interpreter with two privilege levels. A privileged instruction executed in user mode must raise an exception; a `SYSCALL` instruction must switch to kernel mode and dispatch through a trap table.

**Requirements.**
- `enum class Mode { Kernel, User };`
- Registers `r[8]`, a program counter, a `mode` flag, and a `bool halted`.
- Instructions: `MOVI rd, imm`, `ADD rd, rs`, `HLT`, `IN rd, port`, `OUT port, rs`, `SYSCALL n`, `IRET`.
- `HLT`, `IN`, `OUT`, `IRET` are privileged. In `User` mode they raise exception 13 (general protection fault).
- A trap table: `std::array<Handler, 256>` where `Handler = void(*)(CPU&)`. `SYSCALL n` sets `mode = Kernel`, pushes the old PC and mode, and calls `table[n]`.
- `IRET` pops the saved mode and PC and returns to user mode.
- Print every mode transfer: `user -> kernel (trap 0)`, `kernel -> user (iret)`.

**Starter.**

```cpp
#include <array>
#include <cstdint>
#include <cstdio>
#include <vector>

enum class Mode { Kernel, User };

struct CPU {
    std::uint64_t r[8]{};
    std::uint64_t pc = 0;
    Mode mode = Mode::User;
    bool halted = false;
    std::vector<std::uint64_t> stack;   // saved (pc, mode) pairs
};

using Handler = void (*)(CPU &);

// * The trap table
// One handler per trap number. Only the kernel can change it.
std::array<Handler, 256> trap_table{};

// * Exception
// Raised synchronously by the instruction itself.
void raise(CPU &cpu, int code) {
    std::printf("exception %d in %s mode\n", code,
                cpu.mode == Mode::Kernel ? "kernel" : "user");
    cpu.halted = true;
}

// * Privileged instructions
// These are legal only in kernel mode.
bool privileged(CPU &cpu, int opcode) {
    if (cpu.mode == Mode::User) { raise(cpu, 13); return false; }
    return true;
}

// * Mode transfer
// * Trap
// * System call
void syscall(CPU &cpu, int n) {
    cpu.stack.push_back(cpu.pc);
    cpu.stack.push_back(static_cast<std::uint64_t>(cpu.mode));
    cpu.mode = Mode::Kernel;
    std::printf("user -> kernel (trap %d)\n", n);
    if (trap_table[n]) trap_table[n](cpu);
}

// * Dual-mode operation
// * Mode transfer
// kernel -> user
void iret(CPU &cpu) {
    if (!privileged(cpu, 0x1F)) return;
    auto m = static_cast<Mode>(cpu.stack.back()); cpu.stack.pop_back();
    cpu.pc = cpu.stack.back(); cpu.stack.pop_back();
    cpu.mode = m;
    std::printf("kernel -> user (iret)\n");
}
```

**Check.** A user-mode `HLT` prints `exception 13` and halts. A `SYSCALL 0` prints `user -> kernel (trap 0)`, runs the handler, and `IRET` prints `kernel -> user (iret)`.

---

### T3 - Interrupts, top half and bottom half (`k8`, `k16`, `k13`)

**Concepts:** `k8` Interrupt · `k16` Top and bottom half · `k13` Interrupt stack
**Language:** C++23 · **Size:** M

**Goal.** Extend T2's interpreter with an interrupt controller. A timer fires every N instructions. The top half must be short and must not block; the bottom half drains a deferred-work queue.

**Requirements.**
- `struct Interrupt { int number; std::string name; };`
- A `pending` queue of interrupts. Before each instruction, if `pending` is non-empty and interrupts are enabled, take one.
- Top half: save `pc` and `mode` on a **separate** interrupt stack, disable interrupts, acknowledge, push a work item onto `deferred`, re-enable, return.
- Bottom half: when the CPU is idle (no more instructions in the current slice), pop one item from `deferred` and run it.
- Show that the top half never calls anything that could block (no I/O, no waiting).

**Starter.**

```cpp
// * Interrupt stack
// The handler must not use the user's stack: it may be corrupt or too small.
std::vector<std::uint64_t> interrupt_stack;

// * Interrupt
// Asynchronous: it can arrive between any two instructions.
struct Interrupt { int number; const char *name; };

struct Work { int number; const char *what; };

// * Top and bottom half
// Top half: short, non-blocking, interrupts disabled.
void top_half(CPU &cpu, const Interrupt &irq, std::vector<Work> &deferred) {
    interrupt_stack.push_back(cpu.pc);
    interrupt_stack.push_back(static_cast<std::uint64_t>(cpu.mode));
    cpu.mode = Mode::Kernel;
    deferred.push_back({ irq.number, "deferred work" });
    // ... acknowledge the device ...
    cpu.mode = static_cast<Mode>(interrupt_stack.back()); interrupt_stack.pop_back();
    cpu.pc = interrupt_stack.back(); interrupt_stack.pop_back();
}

// Bottom half: heavier work, runs later, interrupts enabled.
void bottom_half(std::vector<Work> &deferred) {
    if (deferred.empty()) return;
    Work w = deferred.back(); deferred.pop_back();
    std::printf("bottom half: %s\n", w.what);
}
```

**Check.** The top half prints nothing heavy; the bottom half prints after the slice ends. If you put the heavy work in the top half, the timer interrupt is missed.

---

### T4 - Trap-and-emulate virtual machine (`k19`, `k12`, `m23`)

**Concepts:** `k19` Virtual machines · `k12` Safe mode transfer · `m23` Software protection
**Language:** C++23 · **Size:** L

**Goal.** Write a hypervisor that runs a guest interpreter. The guest has its own "privilege" flag and its own memory array. Sensitive instructions trap to the hypervisor, which emulates them.

**Requirements.**
- `struct Guest { std::vector<std::uint8_t> mem; bool guest_kernel; std::uint64_t pc; };`
- Guest instructions: `LOAD`, `STORE`, `CLI`, `STI`, `HLT`, `SYSCALL`.
- `CLI`, `STI`, `HLT` are *sensitive*: in guest-kernel mode they trap to the hypervisor; the hypervisor emulates them and returns.
- Guest memory is a separate `std::vector`; the hypervisor validates every guest address before touching it.
- Show that a guest `STORE` to an address outside its memory is rejected by the hypervisor, not by the guest.

**Starter.**

```cpp
// * Virtual machines
// The guest thinks it is privileged; the hypervisor decides what that means.
struct Guest {
    std::vector<std::uint8_t> mem;
    bool guest_kernel = false;
    std::uint64_t pc = 0;
};

// * Safe mode transfer
// * Software protection
// The hypervisor never trusts a guest address: it checks it first.
bool guest_ok(const Guest &g, std::uint64_t addr, std::size_t n) {
    return addr + n <= g.mem.size();
}

// * Virtual machines
// trap-and-emulate: a sensitive instruction in guest-kernel mode traps here.
void emulate(Guest &g, int opcode) {
    switch (opcode) {
        case 0xFA: std::printf("hypervisor: emulated CLI\n"); break;
        case 0xFB: std::printf("hypervisor: emulated STI\n"); break;
        case 0xF4: std::printf("hypervisor: emulated HLT\n"); break;
        default:   std::printf("hypervisor: unknown sensitive opcode %d\n", opcode);
    }
}
```

**Check.** A guest `STORE` past `mem.size()` prints a hypervisor rejection. A guest `CLI` prints `hypervisor: emulated CLI` and the guest continues.

---

## Part 2 - The kernel abstraction

### T5 - Process states and the PCB (`k1`, `k2`, `k3`)

**Concepts:** `k1` The process concept · `k2` Process control block · `k3` Process states
**Language:** C++23 · **Size:** S

**Goal.** Model a process as a PCB with a state machine. Print every transition.

**Requirements.**
- `enum class State { New, Ready, Running, Blocked, Terminated };`
- `struct PCB { int pid; State state; std::uint64_t pc, sp; int priority; };`
- Transitions: `admit` (New→Ready), `dispatch` (Ready→Running), `preempt` (Running→Ready), `block` (Running→Blocked), `wake` (Blocked→Ready), `exit` (Running→Terminated).
- Reject illegal transitions (for example `Blocked → Running`).
- Print `pid: old -> new`.

**Starter.**

```cpp
#include <cstdint>
#include <cstdio>

enum class State { New, Ready, Running, Blocked, Terminated };

const char *name(State s) {
    switch (s) {
        case State::New:        return "New";
        case State::Ready:      return "Ready";
        case State::Running:    return "Running";
        case State::Blocked:    return "Blocked";
        case State::Terminated: return "Terminated";
    }
    return "?";
}

// * Process control block
struct PCB {
    int pid;
    State state = State::New;
    std::uint64_t pc = 0, sp = 0;
    int priority = 0;
};

// * Process states
// * The process concept
// A process is a program in execution: PCB + address space + resources.
bool transition(PCB &p, State to) {
    // legal edges only
    static const bool ok[5][5] = {
        /* New        */ {false, true,  false, false, false},
        /* Ready      */ {false, false, true,  false, false},
        /* Running    */ {false, true,  false, true,  true },
        /* Blocked    */ {false, true,  false, false, false},
        /* Terminated */ {false, false, false, false, false},
    };
    if (!ok[static_cast<int>(p.state)][static_cast<int>(to)]) return false;
    std::printf("%d: %s -> %s\n", p.pid, name(p.state), name(to));
    p.state = to;
    return true;
}
```

**Check.** `transition(p, State::Running)` from `Blocked` returns `false` and prints nothing.

---

### T6 - Address space layout and ASLR (`k4`, `p17`, `p18`, `m22`)

**Concepts:** `k4` The address space · `p17` C program memory layout · `p18` Pointers and arrays in C · `m22` ASLR
**Language:** C23 · **Size:** S

**Goal.** Print the addresses of one variable from each part of the address space, and show that ASLR moves them between runs.

**Requirements.**
- Print the address of: a global `int`, a `static int`, a local `int`, a `malloc` block, a function pointer, and a string literal.
- Print the difference between two locals in the same function (stack grows down).
- Print the difference between two `malloc` blocks (heap grows up).
- Run the program twice and compare the addresses.

**Starter.**

```c
#include <stdio.h>
#include <stdlib.h>

int global_var = 1;
static int static_var = 2;

int main(void) {
    int local_a = 3, local_b = 4;
    int *heap_a = malloc(sizeof(int));
    int *heap_b = malloc(sizeof(int));

    // * C program memory layout
    // * The address space
    printf("text   (main)      = %p\n", (void *)main);
    printf("data   (global)    = %p\n", (void *)&global_var);
    printf("bss    (static)    = %p\n", (void *)&static_var);
    printf("heap   (malloc a)  = %p\n", (void *)heap_a);
    printf("heap   (malloc b)  = %p\n", (void *)heap_b);
    printf("stack  (local a)   = %p\n", (void *)&local_a);
    printf("stack  (local b)   = %p\n", (void *)&local_b);

    // * Pointers and arrays in C
    printf("stack grows %s\n", &local_b < &local_a ? "down" : "up");
    printf("heap  grows %s\n", heap_b > heap_a ? "up" : "down");

    // * ASLR
    // Run this program twice: the addresses change.
    free(heap_a); free(heap_b);
    return 0;
}
```

**Check.** Two runs give different addresses (ASLR). `&local_b < &local_a` (stack down), `heap_b > heap_a` (heap up).

---

### T7 - fork, execve, wait, exit, zombie, orphan (`k17`, `p2`, `p3`, `p4`, `p5`, `p6`)

**Concepts:** `k17` Starting a new process · `p2` Process management · `p3` fork in detail · `p4` execve in detail · `p5` wait and exit · `p6` Zombie and orphan
**Language:** C23 · **Size:** M

**Goal.** Write one program with three modes: `fork`, `exec`, and `zombie`.

**Requirements.**
- `fork` mode: `fork()`, print `pid`, `ppid`, and the return value in both processes.
- `exec` mode: child calls `execve("/bin/echo", argv, envp)`; parent calls `waitpid` and prints `WEXITSTATUS`.
- `zombie` mode: child exits immediately, parent sleeps 5 s. Run `ps -o pid,stat,cmd` in another terminal and see `Z`.
- `orphan` mode: parent exits immediately, child sleeps 5 s. The child's `ppid` becomes 1 (or the subreaper).
- Print the exit status with `WIFEXITED` / `WEXITSTATUS`.

**Starter.**

```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char **argv) {
    if (argc < 2) return 1;

    // * fork in detail
    // * Starting a new process
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        // * execve in detail
        // execve replaces the image; it never returns on success.
        char *args[] = { "/bin/echo", "hello from execve", NULL };
        execve("/bin/echo", args, environ);
        perror("execve");          // only reached on failure
        _exit(127);
    }

    // * wait and exit
    int status = 0;
    waitpid(pid, &status, 0);
    if (WIFEXITED(status))
        printf("child exited with %d\n", WEXITSTATUS(status));

    // * Zombie and orphan
    // zombie: child exits, parent sleeps -> child stays Z until reaped.
    // orphan: parent exits, child sleeps -> child is adopted by init.
    return 0;
}
```

**Check.** `ps` shows `Z` for the zombie. The orphan's `PPID` becomes 1. `WEXITSTATUS` prints the child's exit code.

---

### T8 - File descriptors and the three levels (`p7`, `p8`, `p9`, `p19`)

**Concepts:** `p7` File descriptor · `p8` Three levels of file access · `p9` open, read, write, close, lseek · `p19` File I/O in C
**Language:** C23 · **Size:** M

**Goal.** Show that a file descriptor is an index into a per-process table, that `fork` shares the open file description (and its offset), and that `dup` does too.

**Requirements.**
- Open a file, read 10 bytes, `lseek` back to 0, read again.
- `fork()`; both processes read 10 bytes; print the offset in each. They share the offset.
- `dup()` the fd; read from the duplicate; the original's offset moves too.
- Compare with `fopen`/`fprintf`/`fclose` (buffered, `FILE *`).

**Starter.**

```c
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    // * File descriptor
    // * open, read, write, close, lseek
    int fd = open("data.txt", O_RDONLY);
    if (fd < 0) { perror("open"); return 1; }

    char buf[16];
    read(fd, buf, 10);
    printf("after read: offset = %lld\n", (long long)lseek(fd, 0, SEEK_CUR));
    lseek(fd, 0, SEEK_SET);

    // * Three levels of file access
    // fd -> open file description (offset, flags) -> inode (metadata, blocks)
    // * fork in detail
    // fork shares the open file description, so the offset is shared.
    pid_t pid = fork();
    if (pid == 0) {
        read(fd, buf, 10);
        printf("child offset = %lld\n", (long long)lseek(fd, 0, SEEK_CUR));
        _exit(0);
    }
    waitpid(pid, NULL, 0);
    printf("parent offset = %lld\n", (long long)lseek(fd, 0, SEEK_CUR));

    // * File I/O in C
    FILE *f = fopen("data.txt", "r");
    if (f) { fclose(f); }
    close(fd);
    return 0;
}
```

**Check.** Child and parent print the same offset (20). With `dup`, reading from the duplicate moves the original's offset.

---

### T9 - dup2, pipes, redirection, IPC cost (`p10`, `p13`, `p14`, `p15`)

**Concepts:** `p10` dup and dup2 · `p13` Redirection and pipes · `p14` Interprocess communication · `p15` Why IPC is expensive
**Language:** C23 · **Size:** M

**Goal.** Connect `ls` to `grep` with a pipe, then measure the cost of a pipe against shared memory and a plain function call.

**Requirements.**
- `pipe(fd)`, `fork()` twice, `dup2(fd[1], STDOUT_FILENO)` in the first child, `dup2(fd[0], STDIN_FILENO)` in the second, `execlp("ls", ...)` and `execlp("grep", ...)`.
- Close both ends in the parent before waiting.
- Time 100 000 round-trips through a pipe, through `mmap(MAP_SHARED | MAP_ANONYMOUS)`, and through a function call.
- Print the three times.

**Starter.**

```c
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <time.h>

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

int main(void) {
    // * Redirection and pipes
    // * dup and dup2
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

    // * Interprocess communication
    // * Why IPC is expensive
    // A pipe crosses the protection boundary twice per round-trip.
    // Shared memory avoids the copy but still needs synchronisation.
    return 0;
}
```

**Check.** `ls | grep c` output appears. The pipe round-trip is orders of magnitude slower than a function call; shared memory is faster than the pipe but still slower than a call.

---

### T10 - Signals (`k11`, `p16`)

**Concepts:** `k11` Upcall · `p16` Signals
**Language:** C23 · **Size:** S

**Goal.** Catch `SIGINT` with `sigaction`, set a `volatile sig_atomic_t` flag, and exit cleanly. Show that `SIGKILL` cannot be caught.

**Requirements.**
- `struct sigaction sa = {0}; sa.sa_handler = handler; sigemptyset(&sa.sa_mask); sigaction(SIGINT, &sa, NULL);`
- Handler only sets `volatile sig_atomic_t got = 1;` - nothing else.
- Main loop: `while (!got) pause();`
- Try `sigaction(SIGKILL, ...)` and print the error (`EINVAL`).

**Starter.**

```c
#include <signal.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>

// * Upcall
// * Signals
// The kernel calls into user code asynchronously.
static volatile sig_atomic_t got = 0;

static void handler(int sig) {
    (void)sig;
    got = 1;                 // the only safe thing to do here
}

int main(void) {
    struct sigaction sa = {0};
    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);

    printf("pid %d: press Ctrl-C\n", getpid());
    while (!got) pause();
    printf("caught SIGINT\n");

    // SIGKILL cannot be caught or ignored.
    if (sigaction(SIGKILL, &sa, NULL) < 0)
        perror("sigaction(SIGKILL)");
    return 0;
}
```

**Check.** Ctrl-C prints `caught SIGINT` and exits 0. `sigaction(SIGKILL)` fails with `Invalid argument`.

---

### T11 - A simple shell (`p11`, `p12`, `p20`)

**Concepts:** `p11` A simple shell · `p12` Parsing the command line · `p20` Arguments to main
**Language:** C23 · **Size:** M

**Goal.** Write the shell from the exam: prompt, read a line, parse it, fork, exec, wait.

**Requirements.**
- `fgets` into a buffer, `strtok` with `" \t\r\n\a"` as delimiters.
- `fork()`, `execvp(args[0], args)` in the child, `waitpid` in the parent.
- Handle `exit` and an empty line.
- Print the exit status of the child.
- Optional: `&` at the end runs in the background.

**Starter.**

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 80
#define TOKEN_DELIM " \t\r\n\a"

// * Parsing the command line
static void parse_command(char *line, char **args) {
    int i = 0;
    char *tok = strtok(line, TOKEN_DELIM);
    while (tok) { args[i++] = tok; tok = strtok(NULL, TOKEN_DELIM); }
    args[i] = NULL;
}

int main(void) {
    char line[MAX_LINE];
    char *args[MAX_LINE / 2 + 1];

    // * A simple shell
    // * Arguments to main
    for (;;) {
        printf("simple_shell> ");
        fflush(stdout);
        if (!fgets(line, MAX_LINE, stdin)) break;
        parse_command(line, args);
        if (args[0] == NULL) continue;
        if (strcmp(args[0], "exit") == 0) break;

        pid_t pid = fork();
        if (pid < 0) { perror("fork"); continue; }
        if (pid == 0) {
            execvp(args[0], args);
            perror("execvp");
            _exit(127);
        }
        int status = 0;
        waitpid(pid, &status, 0);
        if (WIFEXITED(status))
            printf("exit %d\n", WEXITSTATUS(status));
    }
    return 0;
}
```

**Check.** `ls -l` works, `exit` leaves the shell, an unknown command prints `execvp: No such file or directory` and the shell survives.

---

## Part 3 - The programming interface

### T12 - Threads: create, join, exit, detach (`t1`, `t3`, `t6`, `t7`, `t8`, `t9`, `t10`)

**Concepts:** `t1` Why threads · `t3` Thread versus process · `t6` pthread_create · `t7` pthread_join · `t8` pthread_exit and return value · `t9` pthread_detach · `t10` Shared and private state
**Language:** C23 · **Size:** M

**Goal.** Create five threads, each returns its index through `pthread_exit`, join them and print the values. Then a detached thread. Then show shared vs private state.

**Requirements.**
- `pthread_create(&t, NULL, worker, (void *)(long)i)`.
- Worker returns `(void *)(long)(i * i)` via `pthread_exit`.
- `pthread_join(t, &ret)` and print `(long)ret`.
- One detached thread: `pthread_detach(t)` and no join.
- A global `int shared` and a local `int private`; show that the local is per-thread.

**Starter.**

```c
#include <pthread.h>
#include <stdio.h>

// * Shared and private state
// * Thread versus process
// Threads share globals and heap; each has its own stack and registers.
static int shared = 0;

static void *worker(void *arg) {
    long i = (long)arg;
    int private = (int)i;          // private: lives on this thread's stack
    shared += 1;                   // shared: race unless locked
    // * pthread_exit and return value
    pthread_exit((void *)(long)(i * i));
}

int main(void) {
    pthread_t t[5];
    // * pthread_create
    // * Why threads
    for (long i = 0; i < 5; i++)
        pthread_create(&t[i], NULL, worker, (void *)i);

    // * pthread_join
    for (int i = 0; i < 5; i++) {
        void *ret = NULL;
        pthread_join(t[i], &ret);
        printf("thread %d returned %ld\n", i, (long)ret);
    }

    // * pthread_detach
    pthread_t d;
    pthread_create(&d, NULL, worker, (void *)99L);
    pthread_detach(d);

    printf("shared = %d\n", shared);
    return 0;
}
```

**Check.** The five return values are 0, 1, 4, 9, 16. `shared` is 5 (or less without a lock - that is T13).

---

### T13 - Thread-safe counter and critical sections (`t17`, `s1`, `s2`, `s9`, `s23`)

**Concepts:** `t17` Thread-safe shared counter · `s1` Race condition · `s2` Critical section · `s9` pthread_mutex · `s23` Optimising a critical section
**Language:** C23 · **Size:** S

**Goal.** Four threads each increment a global counter 1 000 000 times. First without a lock (wrong), then with a mutex around the increment, then with the work outside the lock.

**Requirements.**
- `pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;`
- Version 1: no lock. Run it several times; the result is less than 4 000 000.
- Version 2: `pthread_mutex_lock(&lock); counter++; pthread_mutex_unlock(&lock);`
- Version 3: compute a local sum, then take the lock once and add it.
- Time all three.

**Starter.**

```c
#include <pthread.h>
#include <stdio.h>

static long counter = 0;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static void *worker(void *arg) {
    (void)arg;
    for (int i = 0; i < 1000000; i++) {
        // * Race condition
        // * Critical section
        // * pthread_mutex
        pthread_mutex_lock(&lock);
        counter++;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main(void) {
    pthread_t t[4];
    for (int i = 0; i < 4; i++) pthread_create(&t[i], NULL, worker, NULL);
    for (int i = 0; i < 4; i++) pthread_join(t[i], NULL);
    printf("counter = %ld (expected 4000000)\n", counter);

    // * Optimising a critical section
    // Move the work outside the lock and keep only the update inside.
    return 0;
}
```

**Check.** Without the lock the counter is below 4 000 000. With the lock it is exactly 4 000 000. Version 3 is faster than version 2.

---

### T14 - User-level threads: cooperative scheduler (`t2`, `t4`, `t5`, `t11`, `t12`, `t13`, `t14`)

**Concepts:** `t2` The thread abstraction · `t4` Thread control block · `t5` Thread life cycle · `t11` Context switch · `t12` User-level and kernel threads · `t13` Cooperative and preemptive threading · `t14` yield
**Language:** C++23 · **Size:** L

**Goal.** Write a tiny cooperative scheduler. Each thread has a TCB with its own stack and saved registers. `yield()` switches back to the scheduler, which picks the next ready thread.

**Requirements.**
- `struct TCB { std::uint64_t sp; State state; std::function<void()> fn; };`
- Use `ucontext_t` (`getcontext`, `makecontext`, `swapcontext`) - it is the portable way to do this on Linux.
- `yield()` calls `swapcontext(&current->ctx, &sched_ctx)`.
- Scheduler loop: pick the next `Ready` thread, `swapcontext(&sched_ctx, &t->ctx)`.
- Show round-robin: three threads that print their id and yield.

**Starter.**

```cpp
#include <ucontext.h>
#include <cstdio>
#include <functional>
#include <vector>

enum class State { Ready, Running, Blocked, Terminated };

// * Thread control block
struct TCB {
    ucontext_t ctx{};
    State state = State::Ready;
    std::function<void()> fn;
    std::vector<char> stack;
};

// * The thread abstraction
// * User-level and kernel threads
// The kernel sees one process; the library schedules the threads.
// * Cooperative and preemptive threading
// * yield
// A thread gives up the CPU voluntarily.
void yield(TCB *self, ucontext_t *sched) {
    swapcontext(&self->ctx, sched);
}

// * Context switch
// * Thread life cycle
void schedule(std::vector<TCB> &threads, ucontext_t &sched) {
    for (auto &t : threads) {
        if (t.state != State::Ready) continue;
        t.state = State::Running;
        swapcontext(&sched, &t.ctx);
        if (t.state == State::Running) t.state = State::Ready;
    }
}
```

**Check.** Three threads print `A`, `B`, `C`, `A`, `B`, `C`, … in round-robin order. If one thread never yields, the others never run.

---

### T15 - Amdahl's law (`t15`)

**Concepts:** `t15` Amdahl's law
**Language:** C++23 · **Size:** S

**Goal.** Read `p` (parallel fraction) and `N` (cores), print the speedup and the limit as `N → ∞`.

**Requirements.**
- `S(N) = 1 / ((1 - p) + p / N)`.
- Print a table for `N = 1, 2, 4, 8, 16, 64, 1024`.
- Print the limit `1 / (1 - p)`.
- Optional: measure a real parallel loop with `std::thread` and compare.

**Starter.**

```cpp
#include <cstdio>

// * Amdahl's law
double speedup(double p, int n) {
    return 1.0 / ((1.0 - p) + p / n);
}

int main() {
    double p = 0.8;
    for (int n : {1, 2, 4, 8, 16, 64, 1024})
        std::printf("N=%4d  S=%.3f\n", n, speedup(p, n));
    std::printf("limit = %.3f\n", 1.0 / (1.0 - p));
    return 0;
}
```

**Check.** With `p = 0.8`, `S(4) = 2.5` and the limit is `5.0`.

---

### T16 - Threaded echo server (`t16`)

**Concepts:** `t16` Threading a server
**Language:** C23 · **Size:** M

**Goal.** Turn a sequential TCP echo server into a threaded one: one thread per connection.

**Requirements.**
- `socket`, `bind`, `listen`, `accept` in a loop.
- After `accept`, `malloc` an `int` for the client fd, `pthread_create`, `pthread_detach`.
- Handler: `read`/`write` loop until EOF, then `close` and `free`.
- Test with two clients at once (`nc localhost 8080` in two terminals).

**Starter.**

```c
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// * Threading a server
static void *handle_connection(void *arg) {
    int fd = *(int *)arg;
    free(arg);
    char buf[1024];
    ssize_t n;
    while ((n = read(fd, buf, sizeof buf)) > 0)
        write(fd, buf, n);
    close(fd);
    return NULL;
}

int main(void) {
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = { .sin_family = AF_INET,
                                .sin_port = htons(8080),
                                .sin_addr.s_addr = htonl(INADDR_ANY) };
    bind(srv, (struct sockaddr *)&addr, sizeof addr);
    listen(srv, 16);

    for (;;) {
        int *pfd = malloc(sizeof *pfd);
        *pfd = accept(srv, NULL, NULL);
        if (*pfd < 0) { free(pfd); continue; }
        pthread_t t;
        pthread_create(&t, NULL, handle_connection, pfd);
        pthread_detach(t);
    }
}
```

**Check.** Two `nc` clients can talk at the same time. Without threads the second client waits until the first disconnects.

---

## Part 4 - Synchronisation

### T17 - Spinlock with atomics (`s3`, `s4`, `s5`, `s6`)

**Concepts:** `s3` The three requirements · `s4` Atomic operation · `s5` Spinlock · `s6` Busy waiting
**Language:** C++23 · **Size:** S

**Goal.** Implement a spinlock with `std::atomic_flag` and use it to protect a counter. Compare with `std::mutex`.

**Requirements.**
- `class Spinlock { std::atomic_flag f = ATOMIC_FLAG_INIT; public: void lock() { while (f.test_and_set(std::memory_order_acquire)) {} } void unlock() { f.clear(std::memory_order_release); } };`
- Use it to protect a counter with 4 threads.
- Time it against `std::mutex`.
- Explain in a comment why the spinlock is bad when the critical section is long.

**Starter.**

```cpp
#include <atomic>
#include <cstdio>
#include <thread>
#include <vector>

// * Atomic operation
// * Spinlock
// * Busy waiting
class Spinlock {
    std::atomic_flag f = ATOMIC_FLAG_INIT;
public:
    void lock() {
        while (f.test_and_set(std::memory_order_acquire)) {
            // spin: the thread burns CPU instead of sleeping
        }
    }
    void unlock() { f.clear(std::memory_order_release); }
};

// * The three requirements
// mutual exclusion, progress, bounded waiting
int main() {
    Spinlock s;
    long counter = 0;
    std::vector<std::thread> ts;
    for (int i = 0; i < 4; i++)
        ts.emplace_back([&] {
            for (int j = 0; j < 1000000; j++) {
                s.lock(); counter++; s.unlock();
            }
        });
    for (auto &t : ts) t.join();
    std::printf("counter = %ld\n", counter);
}
```

**Check.** `counter = 4000000`. The spinlock is faster than `std::mutex` for a tiny critical section and much slower for a long one.

---

### T18 - Condition variables: producer/consumer (`s10`, `s11`, `s12`, `s13`, `s14`, `s19`, `s21`)

**Concepts:** `s10` Condition variable · `s11` wait, signal and broadcast · `s12` Mesa semantics and the while loop · `s13` Lost wakeup · `s14` Spurious wakeup · `s19` Producer and consumer · `s21` Barging
**Language:** C23 · **Size:** M

**Goal.** Bounded buffer with a mutex and two condition variables. Then break it on purpose with `if` instead of `while`.

**Requirements.**
- `int buf[8], in = 0, out = 0, count = 0;`
- `pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;`
- `pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER, not_full = PTHREAD_COND_INITIALIZER;`
- Producer: lock, `while (count == 8) pthread_cond_wait(&not_full, &m);`, put, `pthread_cond_signal(&not_empty)`, unlock.
- Consumer: mirror image.
- Then change `while` to `if` and run with many threads; observe the corruption.

**Starter.**

```c
#include <pthread.h>
#include <stdio.h>

#define N 8
static int buf[N], in = 0, out = 0, count = 0;
static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER;
static pthread_cond_t not_full  = PTHREAD_COND_INITIALIZER;

// * Producer and consumer
// * Condition variable
// * wait, signal and broadcast
// * Mesa semantics and the while loop
// * Lost wakeup
// * Spurious wakeup
// * Barging
static void *producer(void *arg) {
    (void)arg;
    for (int i = 0; i < 1000; i++) {
        pthread_mutex_lock(&m);
        while (count == N) pthread_cond_wait(&not_full, &m);
        buf[in] = i; in = (in + 1) % N; count++;
        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&m);
    }
    return NULL;
}

static void *consumer(void *arg) {
    (void)arg;
    for (int i = 0; i < 1000; i++) {
        pthread_mutex_lock(&m);
        while (count == 0) pthread_cond_wait(&not_empty, &m);
        int v = buf[out]; out = (out + 1) % N; count--;
        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&m);
        (void)v;
    }
    return NULL;
}
```

**Check.** With `while` the program finishes and `count` ends at 0. With `if` it can hang or read garbage.

---

### T19 - Semaphores (`s15`, `s16`, `s17`, `s22`)

**Concepts:** `s15` Semaphore · `s16` Binary and counting semaphore · `s17` Semaphore as a lock · `s22` Why semaphores are harmful
**Language:** C23 · **Size:** S

**Goal.** Use a counting semaphore to limit concurrency to 3, and a binary semaphore as a lock. Then show that any thread can `sem_post`.

**Requirements.**
- `sem_t s; sem_init(&s, 0, 3);` - 10 workers, at most 3 inside at once.
- `sem_init(&b, 0, 1);` - use as a mutex.
- Show that a thread that did not `sem_wait` can still `sem_post` (unlike a mutex).
- Comment on why that is dangerous.

**Starter.**

```c
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

// * Semaphore
// * Binary and counting semaphore
static sem_t slots;

static void *worker(void *arg) {
    long id = (long)arg;
    sem_wait(&slots);
    printf("worker %ld inside\n", id);
    usleep(100000);
    sem_post(&slots);
    return NULL;
}

int main(void) {
    sem_init(&slots, 0, 3);          // counting: at most 3 at once
    pthread_t t[10];
    for (long i = 0; i < 10; i++) pthread_create(&t[i], NULL, worker, (void *)i);
    for (int i = 0; i < 10; i++) pthread_join(t[i], NULL);

    // * Semaphore as a lock
    // * Why semaphores are harmful
    // A binary semaphore has no owner: any thread can sem_post it.
    return 0;
}
```

**Check.** At most three `worker ... inside` lines appear at a time. A `sem_post` from a non-owner succeeds.

---

### T20 - Readers and writers (`s20`)

**Concepts:** `s20` Readers and writers
**Language:** C23 · **Size:** M

**Goal.** Implement reader-preference and writer-preference variants with a mutex and condition variables.

**Requirements.**
- Shared `int readers = 0; bool writer = false;`
- Reader: lock, wait while `writer`, `readers++`, unlock, read, lock, `readers--`, signal, unlock.
- Writer: lock, wait while `writer || readers > 0`, `writer = true`, unlock, write, lock, `writer = false`, broadcast, unlock.
- Run 5 readers and 2 writers; print the order.
- Then add writer preference and show that readers can starve.

**Starter.**

```c
#include <pthread.h>
#include <stdio.h>

static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t ok_to_read  = PTHREAD_COND_INITIALIZER;
static pthread_cond_t ok_to_write = PTHREAD_COND_INITIALIZER;
static int readers = 0;
static int writer = 0;

// * Readers and writers
static void *reader(void *arg) {
    (void)arg;
    pthread_mutex_lock(&m);
    while (writer) pthread_cond_wait(&ok_to_read, &m);
    readers++;
    pthread_mutex_unlock(&m);

    printf("read (readers=%d)\n", readers);

    pthread_mutex_lock(&m);
    readers--;
    if (readers == 0) pthread_cond_signal(&ok_to_write);
    pthread_mutex_unlock(&m);
    return NULL;
}

static void *writer_fn(void *arg) {
    (void)arg;
    pthread_mutex_lock(&m);
    while (writer || readers > 0) pthread_cond_wait(&ok_to_write, &m);
    writer = 1;
    pthread_mutex_unlock(&m);

    printf("write\n");

    pthread_mutex_lock(&m);
    writer = 0;
    pthread_cond_broadcast(&ok_to_read);
    pthread_cond_signal(&ok_to_write);
    pthread_mutex_unlock(&m);
    return NULL;
}
```

**Check.** Readers run together; a writer runs alone. With writer preference, a stream of writers can starve readers.

---

### T21 - Monitor (`s18`)

**Concepts:** `s18` Monitor
**Language:** C++23 · **Size:** S

**Goal.** Wrap a mutex, condition variables and the shared state in one class so the caller cannot forget to lock.

**Requirements.**
- `class BoundedBuffer { std::mutex m; std::condition_variable not_empty, not_full; std::vector<int> buf; std::size_t cap; public: void push(int); int pop(); };`
- `push` and `pop` lock internally; the caller never sees the mutex.
- Use `std::unique_lock` and `wait(lock, predicate)`.
- Compare with the raw C version in T18.

**Starter.**

```cpp
#include <condition_variable>
#include <mutex>
#include <vector>

// * Monitor
// Mutex + condition variables + shared state in one object.
class BoundedBuffer {
    std::mutex m;
    std::condition_variable not_empty, not_full;
    std::vector<int> buf;
    std::size_t cap;
public:
    explicit BoundedBuffer(std::size_t n) : cap(n) {}

    void push(int v) {
        std::unique_lock lk(m);
        not_full.wait(lk, [&] { return buf.size() < cap; });
        buf.push_back(v);
        not_empty.notify_one();
    }

    int pop() {
        std::unique_lock lk(m);
        not_empty.wait(lk, [&] { return !buf.empty(); });
        int v = buf.front();
        buf.erase(buf.begin());
        not_full.notify_one();
        return v;
    }
};
```

**Check.** The caller cannot forget to lock. The `wait(lock, predicate)` form is the C++ spelling of the `while` loop.

---

## Part 5 - Multi-object, performance and deadlock

### T22 - Deadlock, Coffman's conditions, lock ordering, livelock (`a9`, `a10`, `a11`, `a6`, `a15`)

**Concepts:** `a9` Deadlock · `a10` Coffman's four conditions · `a11` Prevention · `a6` Lock ordering and hierarchy · `a15` Starvation and livelock
**Language:** C++23 · **Size:** M

**Goal.** Two threads, two mutexes, opposite order → deadlock. Then fix it with lock ordering. Then a livelock demo.

**Requirements.**
- Thread 1: lock A, sleep 10 ms, lock B. Thread 2: lock B, sleep 10 ms, lock A.
- Detect the deadlock with a watchdog thread that prints after 2 s.
- Fix: both threads lock A then B.
- Livelock: two threads that both release and retry when they see the other; print a counter that never advances.

**Starter.**

```cpp
#include <chrono>
#include <cstdio>
#include <mutex>
#include <thread>

std::mutex A, B;

// * Deadlock
// * Coffman's four conditions
// mutual exclusion, hold-and-wait, no preemption, circular wait
void deadlock_demo() {
    std::thread t1([] {
        std::lock_guard g1(A);
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        std::lock_guard g2(B);          // waits for B
    });
    std::thread t2([] {
        std::lock_guard g1(B);
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        std::lock_guard g2(A);          // waits for A
    });
    t1.join(); t2.join();
}

// * Prevention
// * Lock ordering and hierarchy
// Both threads take A before B: no cycle, no deadlock.
void fixed_demo() {
    std::thread t1([] {
        std::lock_guard g1(A);
        std::lock_guard g2(B);
    });
    std::thread t2([] {
        std::lock_guard g1(A);
        std::lock_guard g2(B);
    });
    t1.join(); t2.join();
}

// * Starvation and livelock
// Both threads keep yielding to each other and neither makes progress.
```

**Check.** `deadlock_demo` hangs (the watchdog fires). `fixed_demo` finishes. The livelock demo prints a counter that never advances.

---

### T23 - Banker's algorithm and safe states (`a12`, `a14`, `a13`)

**Concepts:** `a12` Avoidance and Banker's algorithm · `a14` Safe state · `a13` Detection and recovery
**Language:** C++23 · **Size:** M

**Goal.** Given `available`, `max`, and `allocation`, compute a safe sequence. Refuse a request that would lead to an unsafe state.

**Requirements.**
- `need[i][j] = max[i][j] - allocation[i][j]`.
- Safety check: repeatedly find a process whose `need <= work`, add its `allocation` to `work`, mark it done. If all finish, the state is safe.
- Print the safe sequence.
- `request(i, req)`: if `req <= need[i]` and `req <= available`, pretend to allocate, run the safety check, and roll back if unsafe.

**Starter.**

```cpp
#include <cstdio>
#include <vector>

// * Safe state
// * Avoidance and Banker's algorithm
// * Detection and recovery
bool safe(const std::vector<std::vector<int>> &alloc,
          const std::vector<std::vector<int>> &need,
          std::vector<int> work,
          std::vector<int> &seq) {
    int n = alloc.size(), m = work.size();
    std::vector<bool> done(n, false);
    seq.clear();
    for (int k = 0; k < n; k++) {
        bool found = false;
        for (int i = 0; i < n; i++) {
            if (done[i]) continue;
            bool ok = true;
            for (int j = 0; j < m; j++)
                if (need[i][j] > work[j]) { ok = false; break; }
            if (!ok) continue;
            for (int j = 0; j < m; j++) work[j] += alloc[i][j];
            done[i] = true;
            seq.push_back(i);
            found = true;
            break;
        }
        if (!found) return false;
    }
    return true;
}
```

**Check.** The classic example (5 processes, 3 resource types) gives a safe sequence. A request that leaves no process able to finish is refused.

---

### T24 - False sharing, cache coherence, memory ordering (`a2`, `a3`, `a4`)

**Concepts:** `a2` Cache coherence · `a3` False sharing · `a4` Memory ordering and barriers
**Language:** C++23 · **Size:** M

**Goal.** Measure false sharing, then fix it with padding. Then show a memory-ordering reorder with `memory_order_relaxed`.

**Requirements.**
- Two threads increment `int a[2]` (adjacent, same cache line) 10 000 000 times each. Time it.
- Same with `struct alignas(64) Padded { int v; }; Padded p[2];`. Time it.
- Print both times; the padded version is much faster.
- Memory ordering: a producer sets `data = 42; ready = true;` with `relaxed`; a consumer spins on `ready` and reads `data`. With `relaxed` the consumer can see `ready` before `data`. Fix with `release`/`acquire`.

**Starter.**

```cpp
#include <atomic>
#include <chrono>
#include <cstdio>
#include <thread>

// * False sharing
// * Cache coherence
// Two ints on the same 64-byte cache line: every write invalidates the other core's copy.
int adjacent[2];

// * False sharing
// fixed: each int on its own 64-byte cache line
struct alignas(64) Padded { int v; };
Padded padded[2];

// * Memory ordering and barriers
std::atomic<bool> ready{false};
int data = 0;

int main() {
    auto bench = [](auto get) {
        auto t0 = std::chrono::steady_clock::now();
        std::thread t1([&] { for (int i = 0; i < 10000000; i++) get(0)++; });
        std::thread t2([&] { for (int i = 0; i < 10000000; i++) get(1)++; });
        t1.join(); t2.join();
        return std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    };
    std::printf("adjacent: %.3f s\n", bench([](int i) -> int & { return adjacent[i]; }));
    std::printf("padded:   %.3f s\n", bench([](int i) -> int & { return padded[i].v; }));
}
```

**Check.** `padded` is several times faster than `adjacent`. With `relaxed` the consumer can print `data = 0` after seeing `ready = true`.

---

### T25 - Lock contention, fine-grained locking, MCS lock (`a1`, `a5`, `a7`)

**Concepts:** `a1` Lock contention · `a5` Fine-grained and coarse-grained locking · `a7` MCS lock
**Language:** C++23 · **Size:** L

**Goal.** A hash table with one global lock vs one lock per bucket. Then implement an MCS lock.

**Requirements.**
- `struct Table { std::mutex global; std::array<std::mutex, 64> bucket; std::array<std::vector<int>, 64> data; };`
- Coarse: lock `global` for every insert. Fine: lock `bucket[h]` only.
- 8 threads, 1 000 000 inserts each; time both.
- MCS lock: each thread has a `Node { std::atomic<Node*> next; std::atomic<bool> locked; }`; `lock` appends to the tail and spins on its own node; `unlock` hands off to `next`.

**Starter.**

```cpp
#include <atomic>
#include <cstdio>
#include <mutex>
#include <thread>
#include <vector>

// * Lock contention
// * Fine-grained and coarse-grained locking
struct Table {
    std::mutex global;
    std::array<std::mutex, 64> bucket;
    std::array<std::vector<int>, 64> data;
};

// * MCS lock
struct MCSNode {
    std::atomic<MCSNode *> next{nullptr};
    std::atomic<bool> locked{false};
};

class MCSLock {
    std::atomic<MCSNode *> tail{nullptr};
public:
    void lock(MCSNode *me) {
        me->next = nullptr;
        me->locked = true;
        MCSNode *prev = tail.exchange(me);
        if (prev) {
            prev->next = me;
            while (me->locked.load(std::memory_order_acquire)) {}
        }
    }
    void unlock(MCSNode *me) {
        if (!me->next) {
            if (tail.compare_exchange_strong(me, nullptr)) return;
            while (!me->next) {}
        }
        me->next.load()->locked.store(false, std::memory_order_release);
    }
};
```

**Check.** Fine-grained is faster than coarse under contention. MCS gives constant coherence traffic (each thread spins on its own node).

---

### T26 - RCU (`a8`)

**Concepts:** `a8` RCU
**Language:** C++23 · **Size:** M

**Goal.** A linked list where readers never lock and a writer copies, publishes atomically, and frees after a grace period.

**Requirements.**
- `struct Node { int value; Node *next; };`
- Readers: `for (Node *p = head.load(); p; p = p->next) sum += p->value;` - no lock.
- Writer: build a new list, `head.store(new_head, std::memory_order_release)`, then wait for readers to finish before freeing the old list.
- Show that readers never block.

**Starter.**

```cpp
#include <atomic>
#include <cstdio>

struct Node { int value; Node *next; };

// * RCU
// Readers do not lock; the writer publishes a new copy atomically.
std::atomic<Node *> head{nullptr};

int read_sum() {
    int sum = 0;
    for (Node *p = head.load(std::memory_order_acquire); p; p = p->next)
        sum += p->value;
    return sum;
}

void publish(Node *new_head) {
    Node *old = head.exchange(new_head, std::memory_order_acq_rel);
    // grace period: wait until no reader can still see `old`, then free it
    (void)old;
}
```

**Check.** Readers never block. The writer's `exchange` is the atomic publish; the old list is freed only after the grace period.

---

### T27 - Priority inversion and inheritance (`a16`)

**Concepts:** `a16` Priority inversion and inheritance
**Language:** C++23 · **Size:** M

**Goal.** Three threads with low, medium and high priority share a mutex. Show that the high-priority thread is blocked by the medium one. Then add priority inheritance.

**Requirements.**
- Low locks the mutex and sleeps. High tries to lock and blocks. Medium runs and preempts low.
- Print the order; high waits for medium.
- With inheritance: low temporarily gets high's priority while holding the lock, so medium cannot preempt it.
- On Linux you can use `pthread_setschedparam` with `SCHED_FIFO` (needs root) or just simulate the priorities in a small scheduler.

**Starter.**

```cpp
#include <cstdio>
#include <mutex>
#include <thread>

std::mutex m;

// * Priority inversion and inheritance
// Low holds the lock, high waits for it, medium preempts low.
// Inheritance: low runs at high's priority while it holds the lock.
void demo() {
    std::thread low([] {
        std::lock_guard g(m);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    std::thread high([] {
        std::lock_guard g(m);   // blocks behind low
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    std::thread medium([] {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    });
    low.join(); high.join(); medium.join();
}
```

**Check.** High finishes after medium, not before. With inheritance, high finishes as soon as low releases.

---

### T28 - Fix the semaphore deadlock (`a17`)

**Concepts:** `a17` Fixing a semaphore deadlock
**Language:** C23 · **Size:** S

**Goal.** The producer takes `semP` then `semC`; the consumer takes `semC` then `semP`. Fix it.

**Requirements.**
- Reproduce the deadlock (run it in a loop until it hangs).
- Fix by taking the semaphores in the same order in both threads.
- Explain in a comment which of Coffman's conditions you removed.

**Starter.**

```c
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

static sem_t semP, semC;

// * Fixing a semaphore deadlock
// * Coffman's four conditions
// Circular wait: producer takes P then C, consumer takes C then P.
// Fix: both take P then C.
static void *producer(void *arg) {
    (void)arg;
    for (;;) {
        sem_wait(&semP);
        sem_wait(&semC);
        /* critical section */
        sem_post(&semC);
        sem_post(&semP);
    }
    return NULL;
}

static void *consumer(void *arg) {
    (void)arg;
    for (;;) {
        sem_wait(&semP);       // was sem_wait(&semC)
        sem_wait(&semC);       // was sem_wait(&semP)
        /* critical section */
        sem_post(&semC);
        sem_post(&semP);
    }
    return NULL;
}
```

**Check.** The fixed version runs forever without hanging. The buggy version hangs within a few iterations.

---

## Part 6 - Scheduling

### T29 - Scheduler emulation (`c1`-`c14`)

**Concepts:** `c1` Scheduler and dispatcher · `c2` Metrics · `c3` FIFO and FCFS · `c4` The convoy effect · `c5` SJF · `c6` STCF · `c7` Round robin · `c8` The significance of the time quantum · `c9` Priority queue · `c10` MLFQ · `c11` Multiprocessor scheduling · `c12` Cache affinity · `c13` Real-time scheduling · `c14` Computing an RR schedule
**Language:** C++23 · **Size:** L

**Goal.** Write a scheduler emulation with a `Process` struct and a `Scheduler` interface. Implement FIFO, SJF, STCF, RR, priority, MLFQ, EDF and Rate Monotonic. Compute response, turnaround and wait.

**Requirements.**
- `struct Process { int pid, arrival, burst, priority, remaining; int first_run = -1, finish = -1; };`
- `struct Metrics { double response, turnaround, wait; };`
- `class Scheduler { virtual int pick(std::vector<Process>&, int now) = 0; virtual bool preemptive() const; virtual int quantum() const; };`
- Run the same workload through every scheduler and print a table.
- Show the convoy effect (FIFO with one long job first).
- Show the quantum trade-off (RR with q = 1, 2, 5, 10).
- MLFQ: 3 queues, demote after using the quantum, aging.
- EDF and RM: sort by deadline / period.

**Starter.**

```cpp
#include <algorithm>
#include <cstdio>
#include <vector>

struct Process {
    int pid, arrival, burst, priority;
    int remaining;
    int first_run = -1, finish = -1;
};

struct Metrics { double response, turnaround, wait; };

// * Scheduler and dispatcher
// The scheduler picks; the dispatcher performs the switch.
class Scheduler {
public:
    virtual ~Scheduler() = default;
    virtual const char *name() const = 0;
    virtual int pick(std::vector<Process> &ready, int now) = 0;
    virtual bool preemptive() const { return false; }
    virtual int quantum() const { return 0; }
};

// * FIFO and FCFS
// * The convoy effect
class FIFO : public Scheduler {
public:
    const char *name() const override { return "FIFO"; }
    int pick(std::vector<Process> &ready, int) override { return 0; }
};

// * SJF
// * STCF
class SJF : public Scheduler {
public:
    const char *name() const override { return "SJF"; }
    int pick(std::vector<Process> &ready, int) override {
        int best = 0;
        for (int i = 1; i < (int)ready.size(); i++)
            if (ready[i].burst < ready[best].burst) best = i;
        return best;
    }
};

// * Round robin
// * The significance of the time quantum
// * Computing an RR schedule
class RR : public Scheduler {
    int q;
public:
    explicit RR(int quantum) : q(quantum) {}
    const char *name() const override { return "RR"; }
    bool preemptive() const override { return true; }
    int quantum() const override { return q; }
    int pick(std::vector<Process> &, int) override { return 0; }
};

// * Priority queue
// * MLFQ
// * Multiprocessor scheduling
// * Cache affinity
// * Real-time scheduling
// * Metrics
```

**Check.** For jobs 20, 1, 5, 2 with RR q = 2 you get response 2.50, turnaround 13.00, wait 6.00. With q = 5 you get 5.50, 14.50, 7.50. FIFO with 100, 5, 5, 5 gives response 78.75; SJF gives 7.5.

---

## Part 7 - Address translation

### T30 - Base and bounds (`m1`, `m2`, `m3`, `m4`)

**Concepts:** `m1` Virtual and physical address · `m2` MMU · `m3` Base and bounds · `m4` Limitations of base and bounds
**Language:** C++23 · **Size:** S

**Goal.** A tiny MMU with base and bound registers. Translate a virtual address; raise a fault if it is out of bounds.

**Requirements.**
- `struct MMU { std::uint64_t base, bound; };`
- `translate(mmu, vaddr)` returns `base + vaddr` if `vaddr < bound`, else `std::nullopt`.
- Two processes with disjoint `[base, base+bound)`; show that neither can reach the other.
- Comment on the four limitations: no sharing, non-expandable heap/stack, fragmentation, no protection bits.

**Starter.**

```cpp
#include <cstdint>
#include <optional>
#include <cstdio>

// * MMU
// * Base and bounds
struct MMU {
    std::uint64_t base, bound;
    std::optional<std::uint64_t> translate(std::uint64_t vaddr) const {
        if (vaddr >= bound) return std::nullopt;   // * Limitations of base and bounds
        return base + vaddr;
    }
};

int main() {
    // * Virtual and physical address
    MMU p1{ 1000, 500 };
    MMU p2{ 2000, 500 };
    std::printf("p1[10] = %llu\n", (unsigned long long)*p1.translate(10));
    std::printf("p1[600] = %s\n", p1.translate(600) ? "ok" : "fault");
    std::printf("p2[10] = %llu\n", (unsigned long long)*p2.translate(10));
}
```

**Check.** `p1[600]` faults. `p1[10]` and `p2[10]` map to different physical addresses.

---

### T31 - Segmentation and segmented paging (`m5`, `m6`, `m24`)

**Concepts:** `m5` Segmentation · `m6` Segment table · `m24` Segmented paging
**Language:** C++23 · **Size:** M

**Goal.** A segment table with base, length and rights. Translate a `(segment, offset)` pair; check the rights.

**Requirements.**
- `struct Segment { std::uint64_t base, length; bool read, write, exec; };`
- `translate(table, seg, off, access)` returns the physical address or a fault.
- Fault if `seg` is out of range, `off >= length`, or the access right is missing.
- Then add a page table per segment (segmented paging).

**Starter.**

```cpp
#include <cstdint>
#include <optional>
#include <vector>

// * Segment table
struct Segment {
    std::uint64_t base, length;
    bool read, write, exec;
};

// * Segmentation
// * Segmented paging
std::optional<std::uint64_t> translate(const std::vector<Segment> &table,
                                       std::uint64_t seg, std::uint64_t off,
                                       char access) {
    if (seg >= table.size()) return std::nullopt;
    const Segment &s = table[seg];
    if (off >= s.length) return std::nullopt;
    if (access == 'r' && !s.read)  return std::nullopt;
    if (access == 'w' && !s.write) return std::nullopt;
    if (access == 'x' && !s.exec)  return std::nullopt;
    return s.base + off;
}
```

**Check.** Writing to the text segment faults. Reading past the segment length faults.

---

### T32 - Paging and page tables (`m7`, `m8`, `m9`, `m10`, `m11`, `m21`)

**Concepts:** `m7` Paging · `m8` Page and frame · `m9` Address decomposition · `m10` Page table and PTE · `m11` Physical address · `m21` Protection bits
**Language:** C++23 · **Size:** M

**Goal.** A page table mapping VPN → PFN with present, dirty, reference and rights bits. Translate a virtual address; raise a page fault if not present.

**Requirements.**
- `struct PTE { std::uint64_t pfn; bool present, dirty, referenced; bool read, write, exec; };`
- `vpn = vaddr >> offset_bits; offset = vaddr & ((1 << offset_bits) - 1);`
- `phys = (pfn << offset_bits) | offset;`
- Fault if `!present` or the access right is missing.
- Set `referenced` on every access; set `dirty` on a write.

**Starter.**

```cpp
#include <cstdint>
#include <optional>
#include <vector>

// * Page table and PTE
// * Protection bits
struct PTE {
    std::uint64_t pfn = 0;
    bool present = false, dirty = false, referenced = false;
    bool read = true, write = false, exec = false;
};

// * Paging
// * Page and frame
// * Address decomposition
// * Physical address
std::optional<std::uint64_t> translate(std::vector<PTE> &pt,
                                       std::uint64_t vaddr,
                                       int offset_bits,
                                       char access) {
    std::uint64_t vpn = vaddr >> offset_bits;
    std::uint64_t off = vaddr & ((1ULL << offset_bits) - 1);
    if (vpn >= pt.size()) return std::nullopt;
    PTE &e = pt[vpn];
    if (!e.present) return std::nullopt;          // page fault
    if (access == 'w' && !e.write) return std::nullopt;
    if (access == 'x' && !e.exec)  return std::nullopt;
    e.referenced = true;
    if (access == 'w') e.dirty = true;
    return (e.pfn << offset_bits) | off;
}
```

**Check.** A not-present page faults. A write to a read-only page faults. A write sets `dirty`.

---

### T33 - Multi-level and inverted page tables (`m12`, `m13`, `m14`)

**Concepts:** `m12` Multi-level page table · `m13` Page table size · `m14` Inverted page table
**Language:** C++23 · **Size:** M

**Goal.** A two-level page table. Compute the number of entries per level. Compare with a single-level table and an inverted table.

**Requirements.**
- `vpn` split into `l1` and `l2`; `l1` indexes the top table, `l2` indexes the second-level table.
- Only allocate second-level tables for regions in use.
- Compute: `offset_bits = log2(page_size)`, `vpn_bits = virt_bits - offset_bits`, entries per level = `2^(vpn_bits / levels)`.
- Inverted table: one entry per physical frame, search by `(pid, vpn)`.

**Starter.**

```cpp
#include <cstdint>
#include <optional>
#include <vector>

// * Multi-level page table
// * Page table size
struct TwoLevel {
    std::vector<std::vector<std::uint64_t>> l1;   // l1[i] -> second-level table
    int l1_bits, l2_bits, offset_bits;

    std::optional<std::uint64_t> translate(std::uint64_t vaddr) const {
        std::uint64_t off = vaddr & ((1ULL << offset_bits) - 1);
        std::uint64_t l2 = (vaddr >> offset_bits) & ((1ULL << l2_bits) - 1);
        std::uint64_t l1i = (vaddr >> (offset_bits + l2_bits)) & ((1ULL << l1_bits) - 1);
        if (l1i >= l1.size() || l2 >= l1[l1i].size()) return std::nullopt;
        return (l1[l1i][l2] << offset_bits) | off;
    }
};

// * Inverted page table
struct InvertedEntry { int pid; std::uint64_t vpn; std::uint64_t pfn; };
```

**Check.** For 20-bit virtual, 256-byte pages: 8 offset bits, 12 VPN bits, 4096 pages. For 36-bit virtual, 16 KB pages, two levels: 14 offset bits, 22 VPN bits, 11 bits per level, 2048 entries per table.

---

### T34 - TLB and TLB flush (`m15`, `m16`)

**Concepts:** `m15` TLB · `m16` TLB flush on switch
**Language:** C++23 · **Size:** M

**Goal.** A small fully-associative TLB with ASID. Count hits and misses. Flush on context switch.

**Requirements.**
- `struct TLBEntry { int asid; std::uint64_t vpn, pfn; };`
- `lookup(asid, vpn)` returns the PFN or `std::nullopt`.
- On a miss, walk the page table and insert into the TLB.
- On a context switch, either flush the TLB or change the ASID.
- Print hit rate for a reference string.

**Starter.**

```cpp
#include <cstdint>
#include <optional>
#include <vector>

// * TLB
struct TLBEntry { int asid; std::uint64_t vpn, pfn; };

class TLB {
    std::vector<TLBEntry> entries;
    std::size_t cap;
public:
    explicit TLB(std::size_t n) : cap(n) {}

    std::optional<std::uint64_t> lookup(int asid, std::uint64_t vpn) const {
        for (const auto &e : entries)
            if (e.asid == asid && e.vpn == vpn) return e.pfn;
        return std::nullopt;
    }

    void insert(int asid, std::uint64_t vpn, std::uint64_t pfn) {
        if (entries.size() == cap) entries.erase(entries.begin());
        entries.push_back({ asid, vpn, pfn });
    }

    // * TLB flush on switch
    void flush() { entries.clear(); }
};
```

**Check.** Hit rate rises with locality. After `flush()` the next lookup misses.

---

### T35 - Page fault, demand paging, COW, zero-on-reference (`m17`, `m18`, `m19`, `m20`)

**Concepts:** `m17` Page fault · `m18` Demand paging · `m19` Copy-on-write · `m20` Zero-on-reference
**Language:** C++23 · **Size:** L

**Goal.** A page table with a backing store. On a fault, load the page. Implement COW on fork and zero-on-reference.

**Requirements.**
- `struct Frame { std::vector<std::uint8_t> data; int refcount; bool cow; };`
- `fault(vpn)`: allocate a frame, copy from the backing store (or zero it), set `present`.
- `fork()`: mark all frames `cow = true`, `refcount++`, clear `write` on both page tables.
- On a write to a COW page: allocate a new frame, copy, decrement the old refcount, clear `cow`.
- Zero-on-reference: a fresh frame is zeroed only when first touched.

**Starter.**

```cpp
#include <cstdint>
#include <vector>

// * Page fault
// * Demand paging
// * Copy-on-write
// * Zero-on-reference
struct Frame {
    std::vector<std::uint8_t> data;
    int refcount = 0;
    bool cow = false;
};

struct PageTable {
    std::vector<std::uint64_t> pfn;
    std::vector<bool> present, write, cow;
};
```

**Check.** A read to an unmapped page faults and loads it. A write to a COW page copies it. A fresh page reads as zero.

---

### T36 - Software protection (`k12`, `m23`)

**Concepts:** `k12` Safe mode transfer · `m23` Software protection
**Language:** C++23 · **Size:** S

**Goal.** A syscall that takes a user pointer. Validate it against the user's address space and copy in/out.

**Requirements.**
- `struct UserSpace { std::uint64_t base, size; };`
- `copy_from_user(dst, user_ptr, n)` checks `user_ptr >= base && user_ptr + n <= base + size` before copying.
- Reject a pointer into kernel memory or past the end.
- Comment on TOCTOU: validate and copy in one operation.

**Starter.**

```cpp
#include <cstdint>
#include <cstring>
#include <optional>
#include <vector>

// * Safe mode transfer
// * Software protection
struct UserSpace { std::uint64_t base, size; };

bool copy_from_user(void *dst, const UserSpace &u,
                    std::uint64_t user_ptr, std::size_t n) {
    if (user_ptr < u.base) return false;
    if (user_ptr + n > u.base + u.size) return false;
    std::memcpy(dst, reinterpret_cast<const void *>(user_ptr), n);
    return true;
}
```

**Check.** A pointer into kernel memory is rejected. A pointer past the end is rejected.

---

## Part 8 - Caching and virtual memory

### T37 - Cache simulator (`v1`-`v14`)

**Concepts:** `v1` The cache principle · `v2` Temporal locality · `v3` Spatial locality · `v4` The memory hierarchy · `v5` Cache line · `v6` Hit and miss · `v7` Direct-mapped cache · `v8` Set-associative cache · `v9` Fully associative cache · `v10` Cache address decomposition · `v11` Replacement policy · `v12` Belady's anomaly · `v13` Stack algorithms · `v14` Write-through and write-back
**Language:** C++23 · **Size:** L

**Goal.** A cache simulator with configurable size, line size, associativity and replacement policy. Run a reference string and report the hit rate. Show Belady's anomaly with FIFO.

**Requirements.**
- `struct Cache { int sets, ways, line_size; std::vector<std::vector<Line>> data; };`
- `Line { bool valid; std::uint64_t tag; bool dirty; std::uint64_t last_used; };`
- Address split: `offset = log2(line_size)`, `index = log2(sets)`, `tag = rest`.
- Policies: LRU, FIFO, random, MIN (needs the future reference string).
- Run the same string with 3 and 4 frames under FIFO; show that 4 frames can give more misses.
- Show that LRU is a stack algorithm (more frames never gives more misses).

**Starter.**

```cpp
#include <cstdint>
#include <vector>

// * Cache line
struct Line {
    bool valid = false;
    std::uint64_t tag = 0;
    bool dirty = false;
    std::uint64_t last_used = 0;
};

// * Direct-mapped cache
// * Set-associative cache
// * Fully associative cache
// * Cache address decomposition
// * Hit and miss
// * Replacement policy
// * Belady's anomaly
// * Stack algorithms
// * Write-through and write-back
struct Cache {
    int sets, ways, line_size;
    std::vector<std::vector<Line>> data;
    std::uint64_t tick = 0;

    bool access(std::uint64_t addr, bool write) {
        int off_bits = __builtin_ctz(line_size);
        int idx_bits = __builtin_ctz(sets);
        std::uint64_t tag = addr >> (off_bits + idx_bits);
        int idx = (addr >> off_bits) & (sets - 1);
        auto &set = data[idx];
        for (auto &l : set) {
            if (l.valid && l.tag == tag) {
                l.last_used = ++tick;
                if (write) l.dirty = true;
                return true;                       // hit
            }
        }
        // miss: evict LRU
        int victim = 0;
        for (int i = 1; i < ways; i++)
            if (set[i].last_used < set[victim].last_used) victim = i;
        set[victim] = { true, tag, write, ++tick };
        return false;
    }
};
```

**Check.** Direct-mapped has more conflict misses than 8-way. FIFO with 4 frames can have more misses than with 3 (Belady). LRU never does.

---

### T38 - Page replacement, working set, thrashing (`v15`, `v16`, `v17`, `v18`, `v21`)

**Concepts:** `v15` Working set · `v16` Thrashing · `v17` Page fault rate · `v18` Computing MIN, FIFO and LRU · `v21` Swap
**Language:** C++23 · **Size:** M

**Goal.** Simulate MIN, FIFO and LRU on a reference string with N frames. Compute the fault rate and the working set. Show thrashing when frames < working set.

**Requirements.**
- `int faults(const std::string &refs, int frames, Policy p);`
- MIN: evict the page whose next use is furthest away.
- FIFO: evict the oldest.
- LRU: evict the least recently used.
- Working set: pages referenced in the last `W` references.
- Thrashing: if `frames < working_set`, the fault rate approaches 1.

**Starter.**

```cpp
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

// * Computing MIN, FIFO and LRU
// * Page fault rate
// * Working set
// * Thrashing
// * Swap
int faults(const std::string &refs, int frames, const char *policy) {
    std::vector<char> mem;
    int f = 0;
    for (std::size_t i = 0; i < refs.size(); i++) {
        char r = refs[i];
        if (std::find(mem.begin(), mem.end(), r) != mem.end()) continue;
        f++;
        if ((int)mem.size() < frames) { mem.push_back(r); continue; }
        if (policy[0] == 'F') {
            mem.erase(mem.begin());
            mem.push_back(r);
        } else if (policy[0] == 'L') {
            // evict least recently used
            int victim = 0;
            for (int k = 1; k < (int)mem.size(); k++) {
                auto a = refs.rfind(mem[k], i);
                auto b = refs.rfind(mem[victim], i);
                if (a < b) victim = k;
            }
            mem[victim] = r;
        } else {
            // MIN: evict the page used furthest in the future
            int victim = 0, far = -1;
            for (int k = 0; k < (int)mem.size(); k++) {
                auto nxt = refs.find(mem[k], i + 1);
                int d = (nxt == std::string::npos) ? 1000000 : (int)nxt;
                if (d > far) { far = d; victim = k; }
            }
            mem[victim] = r;
        }
    }
    return f;
}
```

**Check.** `ABCADBEFACD` with 3 frames: MIN = 7, FIFO = 9, LRU = 10. With 2 frames the fault rate rises; with 1 frame it is 1.0.

---

### T39 - mmap and the page cache (`v19`, `v20`)

**Concepts:** `v19` Memory-mapped files · `v20` Page cache and buffer cache
**Language:** C23 · **Size:** S

**Goal.** Read a file with `read()` and with `mmap()`. Time both. Read it twice to show the page cache.

**Requirements.**
- `open`, `fstat` for the size, `mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0)`.
- Sum the bytes with a pointer loop.
- Time `read()` vs `mmap()` on a 100 MB file.
- Read the file twice; the second read is much faster (page cache).

**Starter.**

```c
#include <fcntl.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

int main(void) {
    int fd = open("big.bin", O_RDONLY);
    struct stat st;
    fstat(fd, &st);

    // * Memory-mapped files
    double t0 = now();
    unsigned char *p = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    unsigned long sum = 0;
    for (off_t i = 0; i < st.st_size; i++) sum += p[i];
    double t1 = now();
    munmap(p, st.st_size);

    // * Page cache and buffer cache
    // The second read hits the page cache and is much faster.
    printf("mmap: %.3f s (sum %lu)\n", t1 - t0, sum);
    close(fd);
    return 0;
}
```

**Check.** The second read is much faster. `mmap` is not always faster than `read` for sequential access.

---

## Part 9 - Storage and file systems

### T40 - Disk scheduling (`f2`, `f4`)

**Concepts:** `f2` Mechanical disk · `f4` Disk scheduling
**Language:** C++23 · **Size:** M

**Goal.** Simulate FCFS, SSTF, SCAN and C-SCAN on a request queue. Compute total head movement.

**Requirements.**
- `std::vector<int> requests`, `int head`, `int max_cylinder`.
- FCFS: in order.
- SSTF: nearest request first.
- SCAN: sweep up to the end, then down.
- C-SCAN: sweep up, jump back to 0, sweep up again.
- Print total movement for each.

**Starter.**

```cpp
#include <algorithm>
#include <cstdio>
#include <vector>

// * Mechanical disk
// * Disk scheduling
int fcfs(std::vector<int> r, int head) {
    int total = 0;
    for (int x : r) { total += std::abs(x - head); head = x; }
    return total;
}

int sstf(std::vector<int> r, int head) {
    int total = 0;
    while (!r.empty()) {
        auto it = std::min_element(r.begin(), r.end(),
            [&](int a, int b) { return std::abs(a - head) < std::abs(b - head); });
        total += std::abs(*it - head);
        head = *it;
        r.erase(it);
    }
    return total;
}

// SCAN and C-SCAN: sort, sweep, jump.
```

**Check.** SSTF has lower total movement than FCFS but can starve a far request. SCAN bounds the wait.

---

### T41 - RAID (`f5`)

**Concepts:** `f5` RAID
**Language:** C++23 · **Size:** M

**Goal.** Simulate RAID 0, 1 and 5. Write, read, fail a disk, reconstruct.

**Requirements.**
- RAID 0: stripe blocks across N disks.
- RAID 1: mirror each block on two disks.
- RAID 5: stripe with parity; `parity = block0 ^ block1 ^ ...`.
- Fail one disk; reconstruct its blocks from the parity.
- Show that RAID 5 survives one failure but not two.

**Starter.**

```cpp
#include <cstdint>
#include <cstdio>
#include <vector>

// * RAID
struct Raid5 {
    int n;
    std::vector<std::vector<std::uint8_t>> disk;
    explicit Raid5(int disks) : n(disks), disk(disks) {}

    void write(int block, std::uint8_t value) {
        int stripe = block / (n - 1);
        int idx = block % (n - 1);
        int parity_disk = stripe % n;
        int data_disk = (parity_disk + 1 + idx) % n;
        disk[data_disk].push_back(value);
        // recompute parity for this stripe
        std::uint8_t p = 0;
        for (int d = 0; d < n; d++)
            if (d != parity_disk) p ^= disk[d].back();
        disk[parity_disk].push_back(p);
    }
};
```

**Check.** After failing one disk, every block is still readable. After failing two, one block is lost.

---

### T42 - FAT (`f11`, `f12`)

**Concepts:** `f11` FAT · `f12` FAT volume size
**Language:** C++23 · **Size:** M

**Goal.** A FAT table with chained allocation. Read and write a file. Compute the maximum volume size.

**Requirements.**
- `std::vector<int> fat;` - `fat[i]` is the next block, `-1` is end of chain, `-2` is free.
- `write_file(blocks)` allocates a chain; `read_file(start)` follows it.
- `max_volume(bits, block_size) = (1ULL << bits) * block_size`.
- For 32-bit entries with 4 reserved bits and 4096-byte blocks: 1 TB.

**Starter.**

```cpp
#include <cstdint>
#include <cstdio>
#include <vector>

// * FAT
// * FAT volume size
struct FAT {
    std::vector<int> table;
    explicit FAT(int n) : table(n, -2) {}

    int alloc_chain(int n) {
        int first = -1, prev = -1;
        for (int i = 0; i < (int)table.size() && n > 0; i++) {
            if (table[i] != -2) continue;
            if (first < 0) first = i;
            if (prev >= 0) table[prev] = i;
            prev = i;
            n--;
        }
        if (prev >= 0) table[prev] = -1;
        return first;
    }

    std::vector<int> read_chain(int start) const {
        std::vector<int> out;
        for (int b = start; b >= 0; b = table[b]) out.push_back(b);
        return out;
    }
};

int main() {
    std::printf("max FAT volume: %llu bytes\n",
        (unsigned long long)((1ULL << 28) * 4096ULL));   // 1 TB
}
```

**Check.** `read_chain` returns the blocks in order. The volume calculation prints 1 TB.

---

### T43 - FFS allocation (`f13`, `f14`, `f23`)

**Concepts:** `f13` FFS · `f14` FFS allocation · `f23` Computing an FFS layout
**Language:** C++23 · **Size:** L

**Goal.** A simple FFS with cylinder groups, an inode array and first-fit allocation. Run the exam commands.

**Requirements.**
- `struct Group { std::vector<int> inodes; std::vector<int> blocks; };`
- `file(path, blocks)`: allocate the first free run of `blocks` blocks, create an inode.
- `dir(path)`: create a directory inode.
- `delete(path)`: free the blocks and the inode.
- Run the 2024 exam sequence and print the layout.

**Starter.**

```cpp
#include <cstdio>
#include <string>
#include <vector>

// * FFS
// * FFS allocation
// * Computing an FFS layout
struct Group {
    std::vector<int> inodes;   // inode number per slot, -1 = free
    std::vector<int> blocks;   // owner id per block, -1 = free
};

struct FFS {
    std::vector<Group> groups;
    int next_inode = 0;

    int alloc_blocks(int n) {
        for (auto &g : groups) {
            for (int i = 0; i + n <= (int)g.blocks.size(); i++) {
                bool ok = true;
                for (int k = 0; k < n; k++)
                    if (g.blocks[i + k] != -1) { ok = false; break; }
                if (!ok) continue;
                for (int k = 0; k < n; k++) g.blocks[i + k] = next_inode;
                return i;
            }
        }
        return -1;
    }
};
```

**Check.** The layout matches the exam figure. First fit picks the first free run.

---

### T44 - NTFS MFT and resident data (`f15`, `f16`)

**Concepts:** `f15` NTFS and MFT · `f16` Resident and non-resident data
**Language:** C++23 · **Size:** M

**Goal.** An MFT with one entry per file. Small files are resident (inside the entry); large files use runlists.

**Requirements.**
- `struct MFTEntry { std::string name; std::vector<std::uint8_t> resident; std::vector<std::pair<int,int>> runs; };`
- If the file fits in the entry (say 64 bytes), store it in `resident`.
- Otherwise store `(start, length)` runs.
- Print whether each file is resident or not.

**Starter.**

```cpp
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

// * NTFS and MFT
// * Resident and non-resident data
struct MFTEntry {
    std::string name;
    std::vector<std::uint8_t> resident;
    std::vector<std::pair<int, int>> runs;   // (start, length)
};

void store(MFTEntry &e, const std::vector<std::uint8_t> &data) {
    if (data.size() <= 64) {
        e.resident = data;                    // resident: inside the MFT entry
    } else {
        e.runs.push_back({ 0, (int)data.size() });   // non-resident: runlist
    }
}
```

**Check.** A 10-byte file is resident; a 1 KB file is not.

---

### T45 - Journaling, COW file system, fsck (`f18`, `f19`, `f20`)

**Concepts:** `f18` Journaling · `f19` Copy-on-write file system · `f20` fsck and crash consistency
**Language:** C++23 · **Size:** L

**Goal.** A journaled write (intent, data, commit). Simulate a crash and replay. Then a COW root pointer switch.

**Requirements.**
- `struct Journal { std::vector<Op> ops; bool committed; };`
- Write: append the intent to the journal, write the data, set `committed = true`.
- Crash before commit: replay discards the incomplete op.
- Crash after commit: replay completes it.
- COW: write new blocks, switch the root pointer atomically; a crash before the switch leaves the old tree intact.

**Starter.**

```cpp
#include <cstdio>
#include <string>
#include <vector>

// * Journaling
// * fsck and crash consistency
struct Op { std::string what; bool done = false; };

struct Journal {
    std::vector<Op> ops;
    bool committed = false;

    void begin(const std::string &what) { ops.push_back({ what, false }); }
    void commit() { committed = true; }

    // * fsck and crash consistency
    void replay() {
        if (!committed) { ops.clear(); return; }   // roll back
        for (auto &o : ops) o.done = true;         // roll forward
    }
};

// * Copy-on-write file system
// New blocks are written, then the root pointer is switched atomically.
struct COWFS {
    int root = 0;
    void write_new(int new_root) { root = new_root; }
};
```

**Check.** A crash before `commit()` leaves the old state. A crash after `commit()` replays the op. COW leaves the old tree intact until the root switch.

---

### T46 - File system operations in C (`f1`, `f6`, `f7`, `f8`, `f9`, `f10`, `f21`, `f22`)

**Concepts:** `f1` Persistence · `f6` The file system abstraction · `f7` File system API · `f8` Metadata and inode · `f9` Directory · `f10` Hard link and symbolic link · `f21` VFS and the page cache · `f22` File system operations in C
**Language:** C23 · **Size:** M

**Goal.** Create, write, `fsync`, `stat`, `readdir`, `link`, `symlink`, `unlink`. Print inode numbers and link counts.

**Requirements.**
- `open("a.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644)`, `write`, `fsync`, `close`.
- `stat("a.txt", &st)` → print `st_ino`, `st_nlink`, `st_size`.
- `link("a.txt", "b.txt")` → `st_nlink` becomes 2.
- `symlink("a.txt", "c.txt")` → `lstat` shows a symlink.
- `opendir`/`readdir` to list the directory.
- `unlink("a.txt")` → `st_nlink` drops to 1.

**Starter.**

```c
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

int main(void) {
    // * File system API
    // * File system operations in C
    // * Persistence
    int fd = open("a.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    write(fd, "hello\n", 6);
    fsync(fd);                       // force to disk
    close(fd);

    // * Metadata and inode
    struct stat st;
    stat("a.txt", &st);
    printf("ino=%llu nlink=%llu size=%lld\n",
           (unsigned long long)st.st_ino,
           (unsigned long long)st.st_nlink,
           (long long)st.st_size);

    // * Hard link and symbolic link
    link("a.txt", "b.txt");
    symlink("a.txt", "c.txt");

    // * Directory
    DIR *d = opendir(".");
    struct dirent *e;
    while ((e = readdir(d))) printf("%s\n", e->d_name);
    closedir(d);

    // * The file system abstraction
    // * VFS and the page cache
    unlink("a.txt");
    return 0;
}
```

**Check.** `nlink` goes 1 → 2 after `link`. `lstat("c.txt")` shows `S_ISLNK`. `unlink` drops the link count.

---

## Part 10 - Security

### T47 - Buffer overflow and countermeasures (`x8`, `x9`, `x10`, `x11`)

**Concepts:** `x8` Buffer overflow on the stack · `x9` Buffer overflow on the heap · `x10` Dangerous functions · `x11` Countermeasures
**Language:** C23 · **Size:** S

**Goal.** A vulnerable `scanf("%s")` program. Show the overflow. Fix it with `fgets`. Compile with `-fstack-protector` and show the canary.

**Requirements.**
- `char buf[32]; scanf("%s", buf); printf("%s", buf);` - compile with `-fno-stack-protector -no-pie`.
- Feed 40 `A`s; observe the crash or the corrupted return address.
- Fix: `fgets(buf, sizeof buf, stdin);`.
- Recompile with `-fstack-protector-all`; the overflow now prints `*** stack smashing detected ***`.
- Comment on NX, ASLR and RELRO.
- Note: `gets()` was removed from the C standard in C11 and is not in C23. `scanf("%s")` is the same bug and still compiles.

**Starter.**

```c
#include <stdio.h>

int main(void) {
    char buf[32];
    // * Dangerous functions
    // scanf("%s") reads without a bound: it can write past buf.
    // (gets() was removed from the C standard in C11; it is the same bug.)
    scanf("%s", buf);
    printf("%s\n", buf);

    // * Buffer overflow on the stack
    // * Buffer overflow on the heap
    // * Countermeasures
    // fgets(buf, sizeof buf, stdin);   // the fix
    return 0;
}
```

**Check.** 40 `A`s crash the unprotected build. With `-fstack-protector-all` you get `stack smashing detected`. With `fgets` the overflow is impossible.

---

### T48 - TOCTOU and confused deputy (`x13`, `x14`, `x6`, `x3`)

**Concepts:** `x13` TOCTOU · `x14` Confused deputy · `x6` Setuid and effective UID · `x3` Least privilege
**Language:** C23 · **Size:** M

**Goal.** A setuid program that checks a file and then opens it. Show the race. Fix it with `open` + `fstat`.

**Requirements.**
- `access(path, W_OK)` then `open(path, O_WRONLY)` - the attacker swaps the file in between.
- Fix: `open(path, O_NOFOLLOW)` then `fstat(fd, &st)` on the descriptor.
- Print `getuid()` and `geteuid()` to show the effective UID.
- Comment on least privilege: why the program should drop privileges after the check.

**Starter.**

```c
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc < 2) return 1;

    // * Setuid and effective UID
    printf("uid=%d euid=%d\n", getuid(), geteuid());

    // * TOCTOU
    // Check and use happen at different times: the file can change in between.
    if (access(argv[1], W_OK) == 0) {
        int fd = open(argv[1], O_WRONLY);
        if (fd >= 0) { write(fd, "x", 1); close(fd); }
    }

    // * Confused deputy
    // * Least privilege
    // Fix: open with O_NOFOLLOW, then fstat the descriptor.
    return 0;
}
```

**Check.** The `access` + `open` version can be raced. The `open` + `fstat` version cannot.

---

### T49 - Password hashing and salt (`x2`, `x5`, `x7`)

**Concepts:** `x2` Authentication and authorisation · `x5` Passwords and salt · `x7` Access control
**Language:** C++23 · **Size:** S

**Goal.** Hash a password with a salt. Show that two identical passwords give different hashes. Show a rainbow table attack without salt.

**Requirements.**
- A simple hash (for example FNV-1a or `std::hash`); salt is a random 16-byte value.
- `hash(password, salt)` → store `(salt, hash)`.
- Two users with the same password get different hashes.
- Without salt, a precomputed table of common passwords matches both.
- Comment on why a slow KDF (bcrypt, scrypt, Argon2) is needed.

**Starter.**

```cpp
#include <cstdint>
#include <cstdio>
#include <string>

// * Passwords and salt
// * Authentication and authorisation
// * Access control
std::uint64_t fnv1a(const std::string &s) {
    std::uint64_t h = 1469598103934665603ULL;
    for (unsigned char c : s) { h ^= c; h *= 1099511628211ULL; }
    return h;
}

std::uint64_t hash_password(const std::string &pw, const std::string &salt) {
    return fnv1a(salt + pw);
}

int main() {
    std::string salt1 = "a1b2c3d4", salt2 = "e5f6g7h8";
    std::printf("user1: %llu\n", (unsigned long long)hash_password("hunter2", salt1));
    std::printf("user2: %llu\n", (unsigned long long)hash_password("hunter2", salt2));
    // Same password, different hashes: the salt defeats the rainbow table.
}
```

**Check.** The two hashes differ. Without salt they would be identical.

---

### T50 - Symmetric, asymmetric crypto, hash, MAC, signature (`x15`, `x16`, `x17`)

**Concepts:** `x15` Symmetric and asymmetric crypto · `x16` Hash, MAC and signature · `x17` TLS and key exchange
**Language:** C++23 · **Size:** M

**Goal.** XOR cipher (symmetric), toy RSA (asymmetric), hash/MAC/signature, and a toy key exchange.

**Requirements.**
- XOR: `c[i] = p[i] ^ k[i % klen]`; decrypt is the same operation.
- RSA: pick `p, q`, `n = p*q`, `phi = (p-1)(q-1)`, `e` coprime to `phi`, `d = e^-1 mod phi`. Encrypt `m^e mod n`, decrypt `c^d mod n`.
- Hash: FNV-1a. MAC: `hash(key || message)`. Signature: `hash(message)^d mod n`.
- Key exchange: Alice sends `g^a mod p`, Bob sends `g^b mod p`, both compute `g^(ab) mod p`.

**Starter.**

```cpp
#include <cstdint>
#include <cstdio>
#include <string>

// * Symmetric and asymmetric crypto
// * Hash, MAC and signature
// * TLS and key exchange
std::uint64_t modpow(std::uint64_t b, std::uint64_t e, std::uint64_t m) {
    std::uint64_t r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = (r * b) % m;
        b = (b * b) % m;
        e >>= 1;
    }
    return r;
}

std::uint64_t fnv1a(const std::string &s) {
    std::uint64_t h = 1469598103934665603ULL;
    for (unsigned char c : s) { h ^= c; h *= 1099511628211ULL; }
    return h;
}

int main() {
    // toy RSA
    std::uint64_t p = 61, q = 53, n = p * q, phi = (p - 1) * (q - 1);
    std::uint64_t e = 17, d = 2753;   // e*d mod phi == 1
    std::uint64_t m = 65;
    std::uint64_t c = modpow(m, e, n);
    std::printf("RSA: %llu -> %llu -> %llu\n",
        (unsigned long long)m, (unsigned long long)c,
        (unsigned long long)modpow(c, d, n));

    // key exchange
    std::uint64_t P = 23, G = 5, a = 6, b = 15;
    std::uint64_t A = modpow(G, a, P), B = modpow(G, b, P);
    std::printf("shared: %llu == %llu\n",
        (unsigned long long)modpow(B, a, P),
        (unsigned long long)modpow(A, b, P));
}
```

**Check.** RSA decrypts back to `m`. Both sides compute the same shared secret. A MAC with the wrong key does not match.

---

### T51 - DoS and sandboxing (`x18`)

**Concepts:** `x18` DoS and sandboxing
**Language:** C23 · **Size:** S

**Goal.** A fork bomb limited by `setrlimit(RLIMIT_NPROC)`. Then a sandbox using `setrlimit` and `chroot` (or `unshare`).

**Requirements.**
- `struct rlimit rl = { .rlim_cur = 50, .rlim_max = 50 }; setrlimit(RLIMIT_NPROC, &rl);`
- Fork in a loop; after 50 processes `fork()` fails with `EAGAIN`.
- Sandbox: `chroot("/tmp/jail")` (needs root), `setrlimit(RLIMIT_CPU, ...)`, `setrlimit(RLIMIT_AS, ...)`.
- Print the error when the limit is hit.

**Starter.**

```c
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/resource.h>
#include <unistd.h>

int main(void) {
    // * DoS and sandboxing
    struct rlimit rl = { .rlim_cur = 50, .rlim_max = 50 };
    if (setrlimit(RLIMIT_NPROC, &rl) < 0) perror("setrlimit");

    for (int i = 0; i < 100; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            printf("fork %d failed: %s\n", i, strerror(errno));
            break;
        }
        if (pid == 0) _exit(0);
    }
    return 0;
}
```

**Check.** `fork` fails with `Resource temporarily unavailable` after the limit. The sandbox limits CPU and memory.

---

## Concept coverage table

Every node in the mind map, and the task that teaches it. `-` means the concept is conceptual only (no programming task is a good fit).

| Node | Concept | Task |
|---|---|---|
| `g1` | What an operating system is | - |
| `g2` | Abstraction | T1 |
| `g3` | Multiplexing | T1 |
| `g4` | Isolation | T1 |
| `g5` | Virtualisation | T1, T4 |
| `g6` | Policy and mechanism | T29 |
| `g7` | Reliability and availability | - |
| `g8` | OS structures | - |
| `g9` | The kernel | - |
| `g10` | Hardware concepts | T37 |
| `g11` | ISA and privileged instructions | T2 |
| `g12` | Trusted Computing Base | - |
| `k1` | The process concept | T5 |
| `k2` | Process control block | T5 |
| `k3` | Process states | T5 |
| `k4` | The address space | T6 |
| `k5` | Dual-mode operation | T2 |
| `k6` | Privileged instructions | T2 |
| `k7` | Mode transfer | T2 |
| `k8` | Interrupt | T3 |
| `k9` | Trap | T2 |
| `k10` | Exception | T2 |
| `k11` | Upcall | T10 |
| `k12` | Safe mode transfer | T4, T36 |
| `k13` | Interrupt stack | T3 |
| `k14` | The trap table | T2 |
| `k15` | System call | T2 |
| `k16` | Top and bottom half | T3 |
| `k17` | Starting a new process | T7 |
| `k18` | Booting the kernel | - |
| `k19` | Virtual machines | T4 |
| `p1` | System call API | T8 |
| `p2` | Process management | T7 |
| `p3` | fork in detail | T7 |
| `p4` | execve in detail | T7 |
| `p5` | wait and exit | T7 |
| `p6` | Zombie and orphan | T7 |
| `p7` | File descriptor | T8 |
| `p8` | Three levels of file access | T8 |
| `p9` | open, read, write, close, lseek | T8 |
| `p10` | dup and dup2 | T9 |
| `p11` | A simple shell | T11 |
| `p12` | Parsing the command line | T11 |
| `p13` | Redirection and pipes | T9 |
| `p14` | Interprocess communication | T9 |
| `p15` | Why IPC is expensive | T9 |
| `p16` | Signals | T10 |
| `p17` | C program memory layout | T6 |
| `p18` | Pointers and arrays in C | T6 |
| `p19` | File I/O in C | T8 |
| `p20` | Arguments to main | T11 |
| `t1` | Why threads | T12 |
| `t2` | The thread abstraction | T14 |
| `t3` | Thread versus process | T12 |
| `t4` | Thread control block | T14 |
| `t5` | Thread life cycle | T14 |
| `t6` | pthread_create | T12 |
| `t7` | pthread_join | T12 |
| `t8` | pthread_exit and return value | T12 |
| `t9` | pthread_detach | T12 |
| `t10` | Shared and private state | T12 |
| `t11` | Context switch | T14 |
| `t12` | User-level and kernel threads | T14 |
| `t13` | Cooperative and preemptive threading | T14 |
| `t14` | yield | T14 |
| `t15` | Amdahl's law | T15 |
| `t16` | Threading a server | T16 |
| `t17` | Thread-safe shared counter | T13 |
| `s1` | Race condition | T13 |
| `s2` | Critical section | T13 |
| `s3` | The three requirements | T17 |
| `s4` | Atomic operation | T17 |
| `s5` | Spinlock | T17 |
| `s6` | Busy waiting | T17 |
| `s7` | Blocking lock | T18 |
| `s8` | Mutex | T13 |
| `s9` | pthread_mutex | T13 |
| `s10` | Condition variable | T18 |
| `s11` | wait, signal and broadcast | T18 |
| `s12` | Mesa semantics and the while loop | T18 |
| `s13` | Lost wakeup | T18 |
| `s14` | Spurious wakeup | T18 |
| `s15` | Semaphore | T19 |
| `s16` | Binary and counting semaphore | T19 |
| `s17` | Semaphore as a lock | T19 |
| `s18` | Monitor | T21 |
| `s19` | Producer and consumer | T18 |
| `s20` | Readers and writers | T20 |
| `s21` | Barging | T18 |
| `s22` | Why semaphores are harmful | T19 |
| `s23` | Optimising a critical section | T13 |
| `a1` | Lock contention | T25 |
| `a2` | Cache coherence | T24 |
| `a3` | False sharing | T24 |
| `a4` | Memory ordering and barriers | T24 |
| `a5` | Fine-grained and coarse-grained locking | T25 |
| `a6` | Lock ordering and hierarchy | T22 |
| `a7` | MCS lock | T25 |
| `a8` | RCU | T26 |
| `a9` | Deadlock | T22 |
| `a10` | Coffman's four conditions | T22 |
| `a11` | Prevention | T22 |
| `a12` | Avoidance and Banker's algorithm | T23 |
| `a13` | Detection and recovery | T23 |
| `a14` | Safe state | T23 |
| `a15` | Starvation and livelock | T22 |
| `a16` | Priority inversion and inheritance | T27 |
| `a17` | Fixing a semaphore deadlock | T28 |
| `c1` | Scheduler and dispatcher | T29 |
| `c2` | Metrics | T29 |
| `c3` | FIFO and FCFS | T29 |
| `c4` | The convoy effect | T29 |
| `c5` | SJF | T29 |
| `c6` | STCF | T29 |
| `c7` | Round robin | T29 |
| `c8` | The significance of the time quantum | T29 |
| `c9` | Priority queue | T29 |
| `c10` | MLFQ | T29 |
| `c11` | Multiprocessor scheduling | T29 |
| `c12` | Cache affinity | T29 |
| `c13` | Real-time scheduling | T29 |
| `c14` | Computing an RR schedule | T29 |
| `m1` | Virtual and physical address | T30 |
| `m2` | MMU | T30 |
| `m3` | Base and bounds | T30 |
| `m4` | Limitations of base and bounds | T30 |
| `m5` | Segmentation | T31 |
| `m6` | Segment table | T31 |
| `m7` | Paging | T32 |
| `m8` | Page and frame | T32 |
| `m9` | Address decomposition | T32 |
| `m10` | Page table and PTE | T32 |
| `m11` | Physical address | T32 |
| `m12` | Multi-level page table | T33 |
| `m13` | Page table size | T33 |
| `m14` | Inverted page table | T33 |
| `m15` | TLB | T34 |
| `m16` | TLB flush on switch | T34 |
| `m17` | Page fault | T35 |
| `m18` | Demand paging | T35 |
| `m19` | Copy-on-write | T35 |
| `m20` | Zero-on-reference | T35 |
| `m21` | Protection bits | T32 |
| `m22` | ASLR | T6 |
| `m23` | Software protection | T4, T36 |
| `m24` | Segmented paging | T31 |
| `v1` | The cache principle | T37 |
| `v2` | Temporal locality | T37 |
| `v3` | Spatial locality | T37 |
| `v4` | The memory hierarchy | T37 |
| `v5` | Cache line | T37 |
| `v6` | Hit and miss | T37 |
| `v7` | Direct-mapped cache | T37 |
| `v8` | Set-associative cache | T37 |
| `v9` | Fully associative cache | T37 |
| `v10` | Cache address decomposition | T37 |
| `v11` | Replacement policy | T37 |
| `v12` | Belady's anomaly | T37 |
| `v13` | Stack algorithms | T37 |
| `v14` | Write-through and write-back | T37 |
| `v15` | Working set | T38 |
| `v16` | Thrashing | T38 |
| `v17` | Page fault rate | T38 |
| `v18` | Computing MIN, FIFO and LRU | T38 |
| `v19` | Memory-mapped files | T39 |
| `v20` | Page cache and buffer cache | T39 |
| `v21` | Swap | T38 |
| `f1` | Persistence | T46 |
| `f2` | Mechanical disk | T40 |
| `f3` | SSD and flash | - |
| `f4` | Disk scheduling | T40 |
| `f5` | RAID | T41 |
| `f6` | The file system abstraction | T46 |
| `f7` | File system API | T46 |
| `f8` | Metadata and inode | T46 |
| `f9` | Directory | T46 |
| `f10` | Hard link and symbolic link | T46 |
| `f11` | FAT | T42 |
| `f12` | FAT volume size | T42 |
| `f13` | FFS | T43 |
| `f14` | FFS allocation | T43 |
| `f15` | NTFS and MFT | T44 |
| `f16` | Resident and non-resident data | T44 |
| `f17` | File system comparison | - |
| `f18` | Journaling | T45 |
| `f19` | Copy-on-write file system | T45 |
| `f20` | fsck and crash consistency | T45 |
| `f21` | VFS and the page cache | T46 |
| `f22` | File system operations in C | T46 |
| `f23` | Computing an FFS layout | T43 |
| `x1` | Threat model | - |
| `x2` | Authentication and authorisation | T49 |
| `x3` | Least privilege | T48 |
| `x4` | TCB and attack surface | - |
| `x5` | Passwords and salt | T49 |
| `x6` | Setuid and effective UID | T48 |
| `x7` | Access control | T49 |
| `x8` | Buffer overflow on the stack | T47 |
| `x9` | Buffer overflow on the heap | T47 |
| `x10` | Dangerous functions | T47 |
| `x11` | Countermeasures | T47 |
| `x12` | ROP and return-to-libc | - |
| `x13` | TOCTOU | T48 |
| `x14` | Confused deputy | T48 |
| `x15` | Symmetric and asymmetric crypto | T50 |
| `x16` | Hash, MAC and signature | T50 |
| `x17` | TLS and key exchange | T50 |
| `x18` | DoS and sandboxing | T51 |

**Concepts with no task (and why).** `g1`, `g7`, `g8`, `g9`, `g12`, `k18`, `f3`, `f17`, `x1`, `x4`, `x12` are definitional or architectural: you learn them by reading and by the written exercises in [Exercises.md](<Exercises.md>), not by writing a program. `x12` (ROP) is the one borderline case - if you want a task for it, write a tiny stack-overflow exploit against a `-no-pie -z execstack` binary and then recompile with NX and ASLR and watch it fail.
