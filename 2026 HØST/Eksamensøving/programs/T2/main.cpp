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
    // TODO: print "exception <code> in <user|kernel> mode" and set cpu.halted = true.
    (void)cpu; (void)code;
}

// * Privileged instructions
// These are legal only in kernel mode.
bool privileged(CPU &cpu, int opcode) {
    // TODO: if cpu.mode == Mode::User, call raise(cpu, 13) and return false.
    //       Otherwise return true.
    (void)cpu; (void)opcode;
    return false;
}

// * Mode transfer
// * Trap
// * System call
void syscall(CPU &cpu, int n) {
    // TODO: push cpu.pc and cpu.mode onto cpu.stack, set cpu.mode = Mode::Kernel,
    //       print "user -> kernel (trap <n>)", then call trap_table[n](cpu) if set.
    (void)cpu; (void)n;
}

// * Dual-mode operation
// * Mode transfer
// kernel -> user
void iret(CPU &cpu) {
    // TODO: if (!privileged(cpu, 0x1F)) return;
    //       Pop the saved mode and pc off cpu.stack, restore them, and print
    //       "kernel -> user (iret)".
    (void)cpu;
}

enum class Op { Movi, Add, Hlt, In, Out, Syscall, Iret };

struct Insn { Op op; int a = 0, b = 0; };

// * ISA and privileged instructions
// One instruction, executed in the current mode.
void step(CPU &cpu, const Insn &in) {
    // TODO: switch on in.op:
    //   Movi:    cpu.r[in.a] = in.b
    //   Add:     cpu.r[in.a] += cpu.r[in.b]
    //   Hlt:     if (!privileged(cpu, 0xF4)) return; cpu.halted = true;
    //   In:      if (!privileged(cpu, 0xE4)) return; cpu.r[in.a] = 0;
    //   Out:     if (!privileged(cpu, 0xE6)) return;
    //   Syscall: syscall(cpu, in.a)
    //   Iret:    iret(cpu)
    (void)cpu; (void)in;
}

void run(CPU &cpu, const std::vector<Insn> &prog) {
    while (!cpu.halted && cpu.pc < prog.size())
        step(cpu, prog[cpu.pc++]);
}

// A trap handler: the kernel's implementation of system call 0.
// It ends with IRET, which returns to the instruction after SYSCALL.
void sys_write(CPU &cpu) {
    std::printf("kernel: sys_write(%llu)\n",
                static_cast<unsigned long long>(cpu.r[0]));
    iret(cpu);
}

int main() {
    trap_table[0] = sys_write;

    // * System call
    // User code asks the kernel to write, then returns to user mode.
    std::vector<Insn> prog = {
        { Op::Movi, 0, 42 },      // r0 = 42
        { Op::Syscall, 0 },       // trap 0 -> kernel; the handler IRETs
        { Op::Hlt },              // privileged: must fault in user mode
    };

    CPU cpu;
    cpu.mode = Mode::User;
    run(cpu, prog);
    return 0;
}

// #include <array>
// #include <cstdint>
// #include <cstdio>
// #include <vector>

// enum class Mode { Kernel, User };

// struct CPU {
//     std::uint64_t r[8]{};
//     std::uint64_t pc = 0;
//     Mode mode = Mode::User;
//     bool halted = false;
//     std::vector<std::uint64_t> stack;   // saved (pc, mode) pairs
// };

// using Handler = void (*)(CPU &);

// // * The trap table
// // One handler per trap number. Only the kernel can change it.
// std::array<Handler, 256> trap_table{};

// // * Exception
// // Raised synchronously by the instruction itself.
// void raise(CPU &cpu, int code) {
//     std::printf("exception %d in %s mode\n", code,
//                 cpu.mode == Mode::Kernel ? "kernel" : "user");
//     cpu.halted = true;
// }

// // * Privileged instructions
// // These are legal only in kernel mode.
// bool privileged(CPU &cpu, int opcode) {
//     if (cpu.mode == Mode::User) { raise(cpu, 13); return false; }
//     return true;
// }

// // * Mode transfer
// // * Trap
// // * System call
// void syscall(CPU &cpu, int n) {
//     cpu.stack.push_back(cpu.pc);
//     cpu.stack.push_back(static_cast<std::uint64_t>(cpu.mode));
//     cpu.mode = Mode::Kernel;
//     std::printf("user -> kernel (trap %d)\n", n);
//     if (trap_table[n]) trap_table[n](cpu);
// }

// // * Dual-mode operation
// // * Mode transfer
// // kernel -> user
// void iret(CPU &cpu) {
//     if (!privileged(cpu, 0x1F)) return;
//     auto m = static_cast<Mode>(cpu.stack.back()); cpu.stack.pop_back();
//     cpu.pc = cpu.stack.back(); cpu.stack.pop_back();
//     cpu.mode = m;
//     std::printf("kernel -> user (iret)\n");
// }

// enum class Op { Movi, Add, Hlt, In, Out, Syscall, Iret };

// struct Insn { Op op; int a = 0, b = 0; };

// // * ISA and privileged instructions
// // One instruction, executed in the current mode.
// void step(CPU &cpu, const Insn &in) {
//     switch (in.op) {
//         case Op::Movi: cpu.r[in.a] = static_cast<std::uint64_t>(in.b); break;
//         case Op::Add:  cpu.r[in.a] += cpu.r[in.b]; break;
//         case Op::Hlt:
//             if (!privileged(cpu, 0xF4)) return;
//             cpu.halted = true;
//             break;
//         case Op::In:
//             if (!privileged(cpu, 0xE4)) return;
//             cpu.r[in.a] = 0;                 // pretend the port returned 0
//             break;
//         case Op::Out:
//             if (!privileged(cpu, 0xE6)) return;
//             break;
//         case Op::Syscall: syscall(cpu, in.a); break;
//         case Op::Iret:    iret(cpu); break;
//     }
// }

// void run(CPU &cpu, const std::vector<Insn> &prog) {
//     while (!cpu.halted && cpu.pc < prog.size())
//         step(cpu, prog[cpu.pc++]);
// }

// // A trap handler: the kernel's implementation of system call 0.
// // It ends with IRET, which returns to the instruction after SYSCALL.
// void sys_write(CPU &cpu) {
//     std::printf("kernel: sys_write(%llu)\n",
//                 static_cast<unsigned long long>(cpu.r[0]));
//     iret(cpu);
// }

// int main() {
//     trap_table[0] = sys_write;

//     // * System call
//     // User code asks the kernel to write, then returns to user mode.
//     std::vector<Insn> prog = {
//         { Op::Movi, 0, 42 },      // r0 = 42
//         { Op::Syscall, 0 },       // trap 0 -> kernel; the handler IRETs
//         { Op::Hlt },              // privileged: must fault in user mode
//     };

//     CPU cpu;
//     cpu.mode = Mode::User;
//     run(cpu, prog);
//     return 0;
// }
