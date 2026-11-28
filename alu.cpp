#include "simulator.h"
#include <stdexcept>

// x0은 항상 0이므로 쓰기 대상에서 제외한다.
void writeRegister(CPU& cpu, uint32_t rd, uint32_t value) {
    if (rd != 0) {
        cpu.reg[rd] = value;
    }
}

// 해독된 명령어를 받아 산술·논리 연산을 수행한다.
void executeALU(CPU& cpu, const Instruction& inst) {
    const uint32_t a = cpu.reg[inst.rs1];
    const uint32_t b = cpu.reg[inst.rs2];
    // 부호 확장된 즉시값의 하위 32비트 패턴을 사용한다.
    const uint32_t imm = static_cast<uint32_t>(inst.imm);
    uint32_t result = 0;

    switch (inst.op) {
        case Operation::ADD:  result = a + b; break;
        case Operation::SUB:  result = a - b; break;
        case Operation::ADDI: result = a + imm; break;
        case Operation::AND:  result = a & b; break;
        case Operation::OR:   result = a | b; break;
        case Operation::ANDI: result = a & imm; break;
        case Operation::ORI:  result = a | imm; break;
        // decode.cpp에서 이미 상위 20비트를 배치한 값이 전달된다.
        case Operation::LUI:  result = imm; break;
        default:
            throw std::invalid_argument("executeALU: not an ALU instruction");
    }

    // uint32_t 연산 및 저장으로 결과의 하위 32비트를 유지한다.
    writeRegister(cpu, inst.rd, result);
}
