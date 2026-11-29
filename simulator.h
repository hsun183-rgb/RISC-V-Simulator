#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <vector>
#include <cstdint>
#include <cstddef>
#include <string>

// 1. 공통 상수
constexpr uint32_t TEXT_BASE = 0x00040000;
constexpr uint32_t DATA_BASE = 0x10000000;
constexpr std::size_t MEMORY_SIZE = 1024;
constexpr uint32_t MAX_INSTRUCTIONS = 1000000;

// 2. CPU 상태 구조체
struct CPU {
    uint32_t pc = TEXT_BASE;
    uint32_t reg[32] = {};
    std::vector<uint8_t> text;
    uint8_t data[MEMORY_SIZE] = {};
    std::size_t textSize = 0;
};

// 3. 지원 명령어 종류
enum class Operation {
    ADD, SUB, ADDI,
    AND, OR, ANDI, ORI,
    LUI,
    LW, SW,
    BEQ, BNE, BLT, BGE,
    INVALID
};

// 4. 해독된 명령어 구조체
struct Instruction {
    Operation op = Operation::INVALID;

    uint32_t opcode = 0;
    uint32_t rd = 0;
    uint32_t rs1 = 0;
    uint32_t rs2 = 0;
    uint32_t funct3 = 0;
    uint32_t funct7 = 0;

    int32_t imm = 0;
};

// 5. 전체 실행 및 Fetch - 지현서
uint32_t fetch(const CPU& cpu);
int run(CPU& cpu);
void printInvalid(uint32_t pc, uint32_t raw);

// 6. Decode - 문다인
Instruction decode(uint32_t raw);
int32_t signExtend(uint32_t value, int bits);

// 7. 산술 및 논리 연산 - 김지수
void executeALU(CPU& cpu, const Instruction& inst);
void writeRegister(CPU& cpu, uint32_t rd, uint32_t value);

// 8. 메모리 및 파일 입출력 - 배인환
void executeMemory(CPU& cpu, const Instruction& inst);
uint32_t readWord(const uint8_t* memory, std::size_t index);
void writeWord(uint8_t* memory, std::size_t index, uint32_t value);

bool loadFiles(CPU& cpu,
               const std::string& textPath,
               const std::string& dataPath);

bool saveData(const CPU& cpu);

// 9. 조건 분기 - 신형은
bool evaluateBranch(const CPU& cpu,
                    const Instruction& inst);

#endif
