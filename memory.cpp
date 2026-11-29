#include "simulator.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>

// Little-endian 방식으로 4바이트 읽기
uint32_t readWord(const uint8_t* memory, std::size_t index) {
    if (memory == nullptr) {
        throw std::invalid_argument("readWord: null memory pointer");
    }
    if (index > MEMORY_SIZE - 4) {
        throw std::out_of_range("readWord: memory index out of range");
    }

    return static_cast<uint32_t>(memory[index]) |
           (static_cast<uint32_t>(memory[index + 1]) << 8) |
           (static_cast<uint32_t>(memory[index + 2]) << 16) |
           (static_cast<uint32_t>(memory[index + 3]) << 24);
}

// Little-endian 방식으로 4바이트 쓰기
void writeWord(uint8_t* memory, std::size_t index, uint32_t value) {
    if (memory == nullptr) {
        throw std::invalid_argument("writeWord: null memory pointer");
    }
    if (index > MEMORY_SIZE - 4) {
        throw std::out_of_range("writeWord: memory index out of range");
    }

    memory[index]     = static_cast<uint8_t>(value & 0xFFu);
    memory[index + 1] = static_cast<uint8_t>((value >> 8) & 0xFFu);
    memory[index + 2] = static_cast<uint8_t>((value >> 16) & 0xFFu);
    memory[index + 3] = static_cast<uint8_t>((value >> 24) & 0xFFu);
}

// LW/SW 메모리 접근 명령어 실행
void executeMemory(CPU& cpu, const Instruction& inst) {
    if (inst.rs1 >= 32 || inst.rs2 >= 32 || inst.rd >= 32) {
        throw std::out_of_range("executeMemory: register index out of range");
    }

    // 32비트 부호 없는 모듈러 덧셈으로 유효 주소 계산 (음수 즉시값 포함)
    const uint32_t addr = cpu.reg[inst.rs1] + static_cast<uint32_t>(inst.imm);

    // 데이터 영역 범위 확인 (0x10000000 ~ 0x100003FF)
    if (addr < DATA_BASE) {
        throw std::out_of_range("executeMemory: address below data segment");
    }

    const std::size_t index = static_cast<std::size_t>(addr - DATA_BASE);

    // 4바이트 정렬 및 4바이트 전체가 데이터 영역 내에 있는지 확인
    if (index % 4 != 0 || index > MEMORY_SIZE - 4) {
        throw std::out_of_range("executeMemory: unaligned or out-of-range data access");
    }

    switch (inst.op) {
        case Operation::LW: {
            const uint32_t value = readWord(cpu.data, index);
            if (inst.rd != 0) {
                cpu.reg[inst.rd] = value;
            }
            break;
        }

        case Operation::SW:
            writeWord(cpu.data, index, cpu.reg[inst.rs2]);
            break;

        default:
            throw std::invalid_argument("executeMemory: unsupported memory operation");
    }
}

// text.bin, data.bin 바이너리 파일 적재
bool loadFiles(CPU& cpu,const std::string& textPath,const std::string& dataPath) {
    // 적재 전 메모리 및 크기 초기화
    cpu.text.clear();
    std::fill(std::begin(cpu.data), std::end(cpu.data), static_cast<uint8_t>(0));
    cpu.textSize = 0;

    // 1. text.bin 읽기 (4바이트의 양의 정수배, 동적 크기 지원)
    std::ifstream textFile(textPath, std::ios::binary);
    if (!textFile.is_open()) {
        return false;
    }

    textFile.seekg(0, std::ios::end);
    const std::streamoff textLen = textFile.tellg();
    if (textLen <= 0 || textLen % 4 != 0) {
        return false;
    }

    cpu.text.resize(static_cast<std::size_t>(textLen));
    textFile.seekg(0, std::ios::beg);
    textFile.read(reinterpret_cast<char*>(cpu.text.data()),
                  static_cast<std::streamsize>(textLen));
    if (!textFile || textFile.gcount() != static_cast<std::streamsize>(textLen)) {
        cpu.text.clear();
        return false;
    }
    cpu.textSize = static_cast<std::size_t>(textLen);

    // 2. data.bin 읽기 (0 ~ 1,024바이트 허용, 나머지는 0으로 유지)
    std::ifstream dataFile(dataPath, std::ios::binary);
    if (!dataFile.is_open()) {
        cpu.text.clear();
        cpu.textSize = 0;
        return false;
    }

    dataFile.seekg(0, std::ios::end);
    const std::streamoff dataLen = dataFile.tellg();
    if (dataLen < 0 || dataLen > static_cast<std::streamoff>(MEMORY_SIZE)) {
        cpu.text.clear();
        cpu.textSize = 0;
        return false;
    }

    if (dataLen > 0) {
        dataFile.seekg(0, std::ios::beg);
        dataFile.read(reinterpret_cast<char*>(cpu.data),
                      static_cast<std::streamsize>(dataLen));
        if (!dataFile || dataFile.gcount() != static_cast<std::streamsize>(dataLen)) {
            cpu.text.clear();
            cpu.textSize = 0;
            return false;
        }
    }

    return true;
}

// 데이터 메모리 전체(1,024바이트)를 현재 작업 디렉터리의 data.out에 저장
bool saveData(const CPU& cpu) {
    std::ofstream outFile("data.out", std::ios::binary | std::ios::trunc);
    if (!outFile.is_open()) {
        return false;
    }

    outFile.write(reinterpret_cast<const char*>(cpu.data),
                  static_cast<std::streamsize>(MEMORY_SIZE));
    outFile.flush();

    return static_cast<bool>(outFile);
}
