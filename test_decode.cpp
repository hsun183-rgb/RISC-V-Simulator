#include "simulator.h"
#include <iostream>
#include <iomanip>
#include <limits>

struct DecodeCase {
    uint32_t raw;
    Operation op;
    uint32_t rd, rs1, rs2;
    int32_t imm;
};

int main() {
    using O = Operation;
    const DecodeCase cases[] = {
        {0x00310233, O::ADD, 4, 2, 3, 0},
        {0x40310233, O::SUB, 4, 2, 3, 0},
        {0x00317233, O::AND, 4, 2, 3, 0},
        {0x00316233, O::OR, 4, 2, 3, 0},
        {0x00700113, O::ADDI, 2, 0, 0, 7},
        {0xfff17213, O::ANDI, 4, 2, 0, -1},
        {0x7ff16213, O::ORI, 4, 2, 0, 2047},
        {0x100000b7, O::LUI, 1, 0, 0, 0x10000000},
        {0xffc0a203, O::LW, 4, 1, 0, -4},
        {0x0040a023, O::SW, 0, 1, 4, 0},
        {0xfe40ae23, O::SW, 0, 1, 4, -4},
        {0x00208463, O::BEQ, 0, 1, 2, 8},
        {0xfe209ee3, O::BNE, 0, 1, 2, -4},
        {0x0020c0e3, O::BLT, 0, 1, 2, 2048},
        {0x8020d063, O::BGE, 0, 1, 2, -4096},
        {0x800f8f93, O::ADDI, 31, 31, 0, -2048},
        {0x80000237, O::LUI, 4, 0, 0, std::numeric_limits<int32_t>::min()},
        {0x00000000, O::INVALID, 0, 0, 0, 0},
        {0x02310233, O::INVALID, 0, 0, 0, 0},
        {0x00101093, O::INVALID, 0, 0, 0, 0},
        {0x00008083, O::INVALID, 0, 0, 0, 0},
        {0x00408023, O::INVALID, 0, 0, 0, 0},
        {0x0020e463, O::INVALID, 0, 0, 0, 0},
        {0x0000006f, O::INVALID, 0, 0, 0, 0}
    };
    int passed = 0;
    int failed = 0;
    for (const auto& expected : cases) {
        const auto actual = decode(expected.raw);
        if (actual.op == expected.op &&
            (expected.op == O::INVALID ||
             (actual.rd == expected.rd && actual.rs1 == expected.rs1 &&
              actual.rs2 == expected.rs2 && actual.imm == expected.imm))) {
            ++passed;
        } else {
            ++failed;
            std::cerr << "Decode mismatch for 0x" << std::hex
                      << std::setw(8) << std::setfill('0') << expected.raw
                      << std::dec << ": actual op/rd/rs1/rs2/imm = "
                      << static_cast<int>(actual.op) << '/' << actual.rd << '/'
                      << actual.rs1 << '/' << actual.rs2 << '/' << actual.imm << '\n';
        }
    }
    struct SignCase { uint32_t value; int bits; int32_t expected; };
    const SignCase signs[] = {
        {0x000, 12, 0}, {0x7ff, 12, 2047}, {0x800, 12, -2048},
        {0xfff, 12, -1}, {0x1000, 13, -4096}, {0x0ffe, 13, 4094}
    };
    for (const auto& expected : signs) {
        const auto actual = signExtend(expected.value, expected.bits);
        if (actual == expected.expected) {
            ++passed;
        } else {
            ++failed;
            std::cerr << "Sign extension mismatch: value=" << expected.value
                      << ", bits=" << expected.bits << ", expected="
                      << expected.expected << ", actual=" << actual << '\n';
        }
    }
    if (failed != 0) {
        std::cerr << failed << " checks failed\n";
        return 1;
    }
    std::cout << passed << " Decode checks passed\n";
}
