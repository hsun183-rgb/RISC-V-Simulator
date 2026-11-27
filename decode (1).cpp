#include "simulator.h"
#include <cstdint>

std::int32_t signExtend(std::uint32_t value, int width) {
    if (width < 1 || width > 32) return 0;
    const std::uint32_t sign = std::uint32_t{1} << (width - 1);
    return static_cast<std::int32_t>(static_cast<std::int64_t>(value & (sign - 1))
                                   - static_cast<std::int64_t>(value & sign));
}

Instruction decode(std::uint32_t raw) {
    Instruction inst{};
    inst.op = Operation::INVALID;

    const auto opcode = raw & 0x7fu;
    const auto rd = (raw >> 7) & 0x1fu;
    const auto funct3 = (raw >> 12) & 0x7u;
    const auto rs1 = (raw >> 15) & 0x1fu;
    const auto rs2 = (raw >> 20) & 0x1fu;
    const auto funct7 = (raw >> 25) & 0x7fu;

    inst.opcode = opcode;
    inst.funct3 = funct3;
    inst.funct7 = funct7;

    switch (opcode) {
        case 0x33:
            if (funct3 == 0 && funct7 == 0x00) inst.op = Operation::ADD;
            else if (funct3 == 0 && funct7 == 0x20) inst.op = Operation::SUB;
            else if (funct3 == 7 && funct7 == 0x00) inst.op = Operation::AND;
            else if (funct3 == 6 && funct7 == 0x00) inst.op = Operation::OR;
            else return inst;
            inst.rd = rd;
            inst.rs1 = rs1;
            inst.rs2 = rs2;
            break;

        case 0x13:
            if (funct3 == 0) inst.op = Operation::ADDI;
            else if (funct3 == 7) inst.op = Operation::ANDI;
            else if (funct3 == 6) inst.op = Operation::ORI;
            else return inst;
            inst.rd = rd;
            inst.rs1 = rs1;
            inst.imm = signExtend(raw >> 20, 12);
            break;

        case 0x03:
            if (funct3 != 2) return inst;
            inst.op = Operation::LW;
            inst.rd = rd;
            inst.rs1 = rs1;
            inst.imm = signExtend(raw >> 20, 12);
            break;

        case 0x23:
            if (funct3 != 2) return inst;
            inst.op = Operation::SW;
            inst.rs1 = rs1;
            inst.rs2 = rs2;
            inst.imm = signExtend((funct7 << 5) | rd, 12);
            break;

        case 0x63: {
            if (funct3 == 0) inst.op = Operation::BEQ;
            else if (funct3 == 1) inst.op = Operation::BNE;
            else if (funct3 == 4) inst.op = Operation::BLT;
            else if (funct3 == 5) inst.op = Operation::BGE;
            else return inst;
            inst.rs1 = rs1;
            inst.rs2 = rs2;
            const auto offset = (((raw >> 31) & 0x1u) << 12)
                              | (((raw >> 7) & 0x1u) << 11)
                              | (((raw >> 25) & 0x3fu) << 5)
                              | (((raw >> 8) & 0xfu) << 1);
            inst.imm = signExtend(offset, 13);
            break;
        }

        case 0x37:
            inst.op = Operation::LUI;
            inst.rd = rd;
            inst.imm = signExtend(raw >> 12, 20) * 4096;
            break;

        default:
            break;
    }

    return inst;
}
