#include "simulator.h"
#include <cstdint>
#include <stdexcept>

namespace {
// Interpret the 32-bit register bits as a signed value without relying on
// implementation-defined uint32_t -> int32_t conversion in C++17.
std::int64_t signedValue(std::uint32_t value) {
    return (value & 0x80000000u)
        ? static_cast<std::int64_t>(value) - 0x100000000LL
        : static_cast<std::int64_t>(value);
}
}

bool evaluateBranch(const CPU& cpu, const Instruction& inst) {
    const std::uint32_t lhs = cpu.reg[inst.rs1];
    const std::uint32_t rhs = cpu.reg[inst.rs2];

    switch (inst.op) {
        case Operation::BEQ: return lhs == rhs;
        case Operation::BNE: return lhs != rhs;
        case Operation::BLT: return signedValue(lhs) < signedValue(rhs);
        case Operation::BGE: return signedValue(lhs) >= signedValue(rhs);
        default:
            // Internal misuse only: decode/run handle invalid instructions.
            throw std::invalid_argument("evaluateBranch: not a branch");
    }
}
