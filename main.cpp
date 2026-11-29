#include "simulator.h"
#include <iostream>
#include <stdexcept>
#include <iomanip>

// 명령어 인출 (Fetch)
uint32_t fetch(const CPU& cpu) {
    // PC를 배열 인덱스로 변환
    if (cpu.pc < TEXT_BASE) {
        throw std::out_of_range("Invalid PC");
    }

    uint32_t index = cpu.pc - TEXT_BASE;

    // 메모리 범위 및 주소 정렬 확인
    if (index % 4 != 0 ||
        index >= cpu.text.size() ||
        cpu.text.size() - index < 4) {
        throw std::out_of_range("Invalid fetch address");
    }

    // Little-endian 방식으로 4바이트 결합
    uint32_t raw =
        static_cast<uint32_t>(cpu.text[index]) |
        (static_cast<uint32_t>(cpu.text[index + 1]) << 8) |
        (static_cast<uint32_t>(cpu.text[index + 2]) << 16) |
        (static_cast<uint32_t>(cpu.text[index + 3]) << 24);

    return raw;
}

// PC 갱신
void updatePC(CPU& cpu, bool branchTaken, int32_t imm) {
    if (branchTaken) {
        cpu.pc = cpu.pc + static_cast<uint32_t>(imm);
    } else {
        cpu.pc = cpu.pc + 4;
    }
}


// Invalid instruction 종료 메시지 출력
void printInvalid(uint32_t pc, uint32_t raw) {
    std::cout << "PC 0x"
              << std::hex
              << std::nouppercase
              << std::setfill('0')
              << std::setw(8) << pc
              << " invalid instruction 0x"
              << std::setw(8) << raw
              << std::endl;
}

// 전체 시뮬레이터 실행
int run(CPU& cpu) {
    uint32_t executed = 0;

    while (true) {

        // 1. Fetch
        uint32_t raw = fetch(cpu);

        // 2. Decode
        Instruction inst = decode(raw);

        // 3. Invalid instruction 종료 처리
        if (inst.op == Operation::INVALID) {
            if (!saveData(cpu)) {
                std::cerr << "Failed to save data.out\n";
                return 1;
            }

            printInvalid(cpu.pc, raw);
            return 0;
        }

        // 4. 최대 실행 횟수 확인
        if (executed >= MAX_INSTRUCTIONS) {
            std::cerr << "Instruction limit exceeded\n";
            return 1;
        }

        bool branchTaken = false;

        // 5. 명령어 종류에 따른 실행
        switch (inst.op) {

            // 산술 및 논리 연산
            case Operation::ADD:
            case Operation::SUB:
            case Operation::ADDI:
            case Operation::AND:
            case Operation::OR:
            case Operation::ANDI:
            case Operation::ORI:
            case Operation::LUI:
                executeALU(cpu, inst);
                break;

            // 메모리 접근
            case Operation::LW:
            case Operation::SW:
                executeMemory(cpu, inst);
                break;

            // 조건 분기
            case Operation::BEQ:
            case Operation::BNE:
            case Operation::BLT:
            case Operation::BGE:
                branchTaken = evaluateBranch(cpu, inst);
                break;

            default:
                return 1;
        }

        // 6. x0은 항상 0 유지
        cpu.reg[0] = 0;

        // 7. PC 갱신
        updatePC(cpu, branchTaken, inst.imm);

        // 8. 실행 횟수 증가
        executed++;
    }
}

// 프로그램 시작
int main(int argc, char* argv[]) {

    // 1. 입력 인수 개수 확인
    if (argc != 3) {
        std::cerr << "Usage: simulator text.bin data.bin\n";
        return 1;
    }

    // 2. CPU 초기화
    CPU cpu;

    try {
        // 3. 입력 파일 불러오기
        if (!loadFiles(cpu, argv[1], argv[2])) {
            std::cerr << "Failed to load input files\n";
            return 1;
        }

        // 4. 시뮬레이터 실행
        return run(cpu);

    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
