#include "simulator.h"
#include <iostream>

int main() {
    struct Case { uint32_t a, b; bool expected[4]; };
    const Case cases[] = {
        {0, 0, {true, false, false, true}},
        {1, 2, {false, true, true, false}},
        {2, 1, {false, true, false, true}},
        {0xffffffffu, 1, {false, true, true, false}},
        {1, 0xffffffffu, {false, true, false, true}},
        {0x80000000u, 0x7fffffffu, {false, true, true, false}},
        {0x7fffffffu, 0x80000000u, {false, true, false, true}},
        {0xffffffffu, 0xffffffffu, {true, false, false, true}}
    };
    const Operation ops[] = {Operation::BEQ, Operation::BNE,
                             Operation::BLT, Operation::BGE};
    int checked = 0;
    for (const auto& c : cases) {
        for (int i = 0; i < 4; ++i) {
            CPU cpu;
            cpu.reg[2] = c.a;
            cpu.reg[3] = c.b;
            const CPU before = cpu;
            Instruction inst;
            inst.op = ops[i];
            inst.rs1 = 2;
            inst.rs2 = 3;
            inst.imm = -8;
            if (evaluateBranch(cpu, inst) != c.expected[i]) {
                std::cerr << "Comparison failed: case " << checked << '\n';
                return 1;
            }
            if (cpu.pc != before.pc) return 1;
            for (int r = 0; r < 32; ++r)
                if (cpu.reg[r] != before.reg[r]) return 1;
            ++checked;
        }
    }
    std::cout << checked << " branch checks passed\n";
}
