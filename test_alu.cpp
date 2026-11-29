#include "simulator.h"
#include <iostream>
#include <stdexcept>
#include <algorithm>

// ALU와 실제 decode.cpp의 연결까지 검증한다.
// 기대값은 실행 결과를 사용하지 않고 별도로 지정한다.
int main() {
    struct Case {
        const char* name;
        uint32_t raw;
        Operation op;
        uint32_t a, b, expected;
        uint32_t rd;
        int32_t imm;
    };
    // 기계어의 일반 목적지는 x4, 피연산자는 x2/x3이다.
    const Case cases[] = {
        {"ADD", 0x00310233u, Operation::ADD, 7, 5, 12, 4, 0},
        {"ADD wrap", 0x00310233u, Operation::ADD, 0xffffffffu, 1, 0, 4, 0},
        {"ADD signed boundary", 0x00310233u, Operation::ADD, 0x7fffffffu, 1, 0x80000000u, 4, 0},
        {"ADD high bits", 0x00310233u, Operation::ADD, 0x80000000u, 0x80000000u, 0, 4, 0},
        {"SUB", 0x40310233u, Operation::SUB, 7, 5, 2, 4, 0},
        {"SUB wrap", 0x40310233u, Operation::SUB, 0, 1, 0xffffffffu, 4, 0},
        {"SUB signed boundary", 0x40310233u, Operation::SUB, 0x80000000u, 1, 0x7fffffffu, 4, 0},
        {"ADDI positive", 0x00710213u, Operation::ADDI, 5, 0, 12, 4, 7},
        {"ADDI negative", 0xfff10213u, Operation::ADDI, 0, 0, 0xffffffffu, 4, -1},
        {"ADDI max", 0x7ff10213u, Operation::ADDI, 1, 0, 2048, 4, 2047},
        {"ADDI min", 0x80010213u, Operation::ADDI, 0, 0, 0xfffff800u, 4, -2048},
        {"ADDI wrap", 0x00110213u, Operation::ADDI, 0xffffffffu, 0, 0, 4, 1},
        {"AND", 0x00317233u, Operation::AND, 0x12345678u, 0x00ff00ffu, 0x00340078u, 4, 0},
        {"OR", 0x00316233u, Operation::OR, 0x12345678u, 0x00ff00ffu, 0x12ff56ffu, 4, 0},
        {"ANDI positive", 0x0ff17213u, Operation::ANDI, 0x12345678u, 0, 0x78, 4, 255},
        {"ANDI negative", 0xf0017213u, Operation::ANDI, 0x12345678u, 0, 0x12345600u, 4, -256},
        {"ANDI all ones", 0xfff17213u, Operation::ANDI, 0x80000001u, 0, 0x80000001u, 4, -1},
        {"ORI positive", 0x0ff16213u, Operation::ORI, 0x12345678u, 0, 0x123456ffu, 4, 255},
        {"ORI negative", 0x80016213u, Operation::ORI, 0x12345678u, 0, 0xfffffe78u, 4, -2048},
        {"ORI all ones", 0xfff16213u, Operation::ORI, 0, 0, 0xffffffffu, 4, -1},
        {"LUI data base", 0x10000237u, Operation::LUI, 0, 0, 0x10000000u, 4, 268435456},
        {"LUI sign bit", 0x80000237u, Operation::LUI, 0, 0, 0x80000000u, 4, -2147483647 - 1},
        {"LUI all ones", 0xfffff237u, Operation::LUI, 0, 0, 0xfffff000u, 4, -4096},
        {"LUI zero", 0x00000237u, Operation::LUI, 0, 0, 0, 4, 0},
        {"LUI positive max", 0x7ffff237u, Operation::LUI, 0, 0, 0x7ffff000u, 4, 2147479552},
        {"rd equals rs1", 0x00310133u, Operation::ADD, 7, 5, 12, 2, 0},
        {"rd equals rs2", 0x003101b3u, Operation::ADD, 7, 5, 12, 3, 0},
        {"rd x31", 0x00310fb3u, Operation::ADD, 7, 5, 12, 31, 0},
    };
    unsigned checked = 0;
    for (const auto& c : cases) {
        CPU cpu;
        cpu.reg[2] = c.a;
        cpu.reg[3] = c.b;
        cpu.reg[4] = 0xdeadbeefu;
        cpu.data[0] = 0x5a;
        cpu.text = {0x13, 0, 0, 0};
        cpu.textSize = cpu.text.size();
        const CPU before = cpu;
        Instruction inst = decode(c.raw);
        if (inst.op != c.op || inst.rd != c.rd || inst.imm != c.imm) {
            std::cerr << "Decode failed: " << c.name << '\n';
            return 1;
        }
        executeALU(cpu, inst);
        for (uint32_t r = 0; r < 32; ++r) {
            const uint32_t expected = r == c.rd ? c.expected : before.reg[r];
            if (cpu.reg[r] != expected) {
                std::cerr << "ALU failed: " << c.name << ", register x" << r << '\n';
                return 1;
            }
        }
        if (cpu.pc != before.pc || cpu.textSize != before.textSize ||
            !std::equal(cpu.data, cpu.data + MEMORY_SIZE, before.data) ||
            cpu.text != before.text) {
            std::cerr << "Unexpected CPU state change: " << c.name << '\n';
            return 1;
        }
        ++checked;
    }

    // 모든 ALU 명령어의 목적지 필드를 x0으로 바꾸어 테스트한다.
    const uint32_t x0Words[] = {0x00310233u, 0x40310233u, 0x00710213u,
        0x00317233u, 0x00316233u, 0x0ff17213u, 0x0ff16213u, 0x10000237u};
    for (uint32_t raw : x0Words) {
        CPU cpu;
        cpu.reg[2] = 7;
        cpu.reg[3] = 3;
        const CPU before = cpu;
        const Instruction inst = decode(raw & ~(0x1fu << 7));
        if (inst.op == Operation::INVALID || inst.rd != 0) return 1;
        executeALU(cpu, inst);
        if (!std::equal(cpu.reg, cpu.reg + 32, before.reg) || cpu.pc != before.pc) {
            std::cerr << "x0 protection failed\n";
            return 1;
        }
        ++checked;
    }

    CPU cpu;
    writeRegister(cpu, 0, 0xffffffffu);
    writeRegister(cpu, 31, 0x12345678u);
    if (cpu.reg[0] != 0 || cpu.reg[31] != 0x12345678u) return 1;
    ++checked;

    // 지원 범위 밖의 명령어를 ALU에 잘못 전달하는 경우의 방어 동작.
    bool rejected = false;
    try {
        executeALU(cpu, Instruction{});
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    if (!rejected) return 1;
    ++checked;
    std::cout << checked << " ALU checks passed\n";
}
