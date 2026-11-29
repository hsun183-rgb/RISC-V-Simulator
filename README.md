
# RISC-V-Simulator
2026-2 컴퓨터구조 2조 RISC-V 시뮬레이터 구현 프로젝트

## 1. 프로젝트 개요

C++을 이용하여 RV32I 명령어 중 지정된 14개의 명령어를 지원하는 RISC-V 기능 시뮬레이터를 구현하였다.
바이너리 파일을 입력받아 명령어 인출(Fetch), 해독(Decode), 실행(Execute) 및 PC 갱신을 수행한다.

| 명령어 형식 | 지원 명령어 |
|---|---|
| R-type | add, sub, and, or |
| I-type | addi, andi, ori, lw |
| S-type | sw |
| B-type | beq, bne, blt, bge |
| U-type | lui |

## 2. 역할 분담 및 파일 구성

| 담당자 | 파일명 | 담당 기능 |
|---|---|---|
| 지현서 | main.cpp, simulator.h | 전체 구조, Fetch, PC 갱신, 종료 처리, 코드 통합 |
| 문다인 | decode.cpp | 명령어 해독, Immediate 추출, 부호 확장 |
| 김지수 | alu.cpp | 산술·논리 연산, 레지스터 처리, Overflow 처리, 자체 테스트 데이터 제작, 보고서 취합 |
| 배인환 | memory.cpp | 메모리 접근, LW/SW, 바이너리 입출력 |
| 신형은 | branch.cpp | 조건 분기, 테스트 자동화 및 검증 |

### 추가 테스트 파일 및 폴더

| 파일명 | 설명 |
|---|---|
| test_alu.cpp | ALU 단위 테스트 |
| test_decode.cpp | 명령어 해독 단위 테스트 |
| test_branch.cpp | 조건 분기 단위 테스트 |
| run_tests.py | 자동화 테스트 실행 및 검증 |
| riscv_own_tests/ | 자체 테스트 입력 및 기대 출력 |
| riscv_own_tests/generate_tests.py | 자체 테스트 데이터 생성 코드 |
| riscv_own_tests/README.md | 자체 테스트 구성 및 실행 방법 |
| riscv_own_tests/verification_reference.txt | 테스트 교차검증 기록 |

## 3. 공통 구현 규칙

- 모든 C++ 소스 파일은 simulator.h의 공통 인터페이스를 사용한다.
- PC 갱신은 main.cpp에서만 수행한다.
- x0 레지스터는 항상 0을 유지한다.
- 모든 레지스터의 초기값은 0으로 설정한다.
- 산술 연산 결과는 하위 32비트를 유지한다.
- 지원하지 않는 명령어는 Operation::INVALID로 반환한다.
- 조건 분기 함수는 분기 여부만 true 또는 false로 반환한다.
- B-type Immediate는 부호 확장이 완료된 바이트 단위 변위로 전달한다.
- LUI Immediate는 Decode 단계에서 상위 20비트 배치를 완료하며, ALU에서는 추가 시프트 없이 결과를 저장한다.
- 명령어 및 데이터의 읽기·쓰기는 Little-endian 방식을 사용한다.
- loadFiles()에서 실제 명령어 파일 크기를 cpu.textSize에 저장한다.
- 명령어 메모리 시작 주소는 0x00040000이다.
- 데이터 메모리 시작 주소는 0x10000000이다.
- 명령어 메모리는 std::vector<uint8_t>를 사용하여 입력 파일 크기에 따라 동적으로 할당한다.
- 명령어 인출 시 실제 명령어 메모리 크기 및 4바이트 주소 정렬을 검사한다.
- 데이터 메모리는 1,024바이트로 고정한다.
- 데이터 메모리 접근은 4바이트 단위로 수행하며 주소 범위와 정렬을 검사한다.
- data.out은 정확히 1,024바이트의 바이너리 파일로 출력한다.
- 명세서에서 지정한 종료 메시지 외에 불필요한 표준 출력을 하지 않는다.
- 최대 정상 명령어 실행 횟수는 1,000,000회이다.
- 실행 한도 도달 후 다음 명령어가 Invalid이면 정상 종료하고, 지원 명령어이면 실행하지 않고 비정상 종료한다.

## 4. 전체 실행 순서

1. CPU 초기화
2. 입력 바이너리 파일 적재
3. 명령어 인출(Fetch)
4. 명령어 해독(Decode)
5. Invalid instruction 판별 및 정상 종료 처리
6. 최대 명령어 실행 횟수 검사
7. 명령어 실행(Execute)
8. x0 레지스터 유지
9. PC 갱신 및 실행 횟수 증가
10. 명령어 실행 반복

Invalid instruction이 인출되면 해당 명령어를 실행하지 않고 data.out을 저장한 후 종료 메시지를 출력한다.

## 5. 개발 환경 및 의존성

### 개발 환경

- OS: Windows
- Language: C++17
- IDE: Visual Studio Code
- Compiler: g++
- Test Environment: Python 3

추가 재검증 환경은 Linux, g++ 14.2.0, Python 3.13.5이며, AI 보조 검증 환경으로 팀원이 직접 사용한 Windows 환경과 구분한다.

### 의존성

- C++17을 지원하는 컴파일러
- Python 3 (자동화 테스트 및 테스트 데이터 생성 시 필요)
- C++ 및 Python 표준 라이브러리

별도의 외부 패키지 설치는 필요하지 않다.
시뮬레이터 본체는 실행 중 외부 RISC-V 실행기, AI 서비스, 네트워크 또는 대화형 입력에 의존하지 않는다.

## 6. 컴파일 및 실행 방법

### 컴파일

프로젝트 루트 디렉터리에서 다음 명령어를 실행한다.

```bash
g++ -std=c++17 -Wall -Wextra main.cpp decode.cpp alu.cpp memory.cpp branch.cpp -o simulator.exe
```

test_alu.cpp, test_branch.cpp, test_decode.cpp는 별도의 main() 함수를 포함하므로 전체 시뮬레이터 빌드에 포함하지 않는다.

### 실행

Windows PowerShell 기준:

```powershell
.\simulator.exe text.bin data.bin
```

Linux에서는 다음과 같이 빌드 및 실행할 수 있다.

```bash
g++ -std=c++17 -Wall -Wextra main.cpp decode.cpp alu.cpp memory.cpp branch.cpp -o simulator
./simulator text.bin data.bin
```

### 입출력 파일

- text.bin: RISC-V 명령어 바이너리 파일
- data.bin: 초기 데이터 메모리 바이너리 파일
- data.out: 정상 종료 시 현재 작업 디렉터리에 생성되는 1,024바이트 바이너리 파일

text.bin은 양의 4바이트 정수배 크기를 사용하며, data.bin은 0~1,024바이트의 입력을 허용한다. 데이터 파일의 미사용 영역은 0으로 초기화한다.

입력 파일이 다른 디렉터리에 위치한 경우 해당 파일의 경로를 지정한다.

### 종료 메시지 예시

```
PC 0x00040014 invalid instruction 0x00000000
```

종료 메시지에는 Invalid instruction을 Fetch한 당시의 PC와 32비트 명령어 값을 출력한다. 두 값은 0x 접두사와 선행 0을 포함한 소문자 8자리 16진수로 표시한다.

## 7. 공동 작업 안내

- 각자 담당하는 C++ 소스 파일을 작성하여 업로드한다.
- simulator.h 수정이 필요한 경우 팀원들과 사전에 협의한다.
- 다른 팀원의 담당 파일을 임의로 수정하지 않는다.
- exe, o 등의 컴파일 결과물은 업로드하지 않는다.

## 8. 공동 보고서

최종 제출물에는 프로젝트 보고서 PDF와 프로젝트 실행 중 팀원 전원이 함께 찍은 사진을 포함한다.

공동 보고서 작성 링크:
https://docs.google.com/document/d/18a_0Pxx-uGekInwT37Dc9vvtOmtuTG038lUDj-BXrbo/edit

AI 도구 정보, 영역별 활용 등급, 채택·수정 범위 및 검증 근거는 최종 보고서 9장을 참조한다.

## 9. 조건 분기 구현 및 테스트 안내 (신형은)

- branch.cpp에서 BEQ, BNE, BLT, BGE의 조건을 판정한다.
- evaluateBranch()는 분기 여부만 반환하며 PC와 레지스터를 변경하지 않는다.
- BLT와 BGE는 부호 있는 32비트 값으로 비교한다.
- PC 갱신은 main.cpp, 즉시값 추출 및 부호 확장은 decode.cpp에서 수행한다.
- 2026-11-28 MSYS2 UCRT64 환경에서 분기 단독 검사 32개가 모두 통과하였다.
- 동일한 값, 서로 다른 값, 음수 및 signed 경계값을 검사하였다.
- 최종 통합본을 대상으로 자동 검증을 수행하여 자체 테스트 16개가 모두 통과하였다.

### 분기 단독 테스트

```bash
g++ -std=c++17 branch.cpp test_branch.cpp -o test_branch.exe
./test_branch.exe
```

PowerShell에서는 다음 명령으로 실행한다.

```powershell
.\test_branch.exe
```

실행 결과:

```
32 branch checks passed
```

### 통합 테스트 자동 검증

run_tests.py는 기존 riscv_own_tests의 입력 및 기대 결과를 사용한다.

각 테스트를 별도의 임시 작업 디렉터리에서 실행하고 종료 코드, 표준 출력, data.out의 크기 및 바이트 내용을 비교한다.

```powershell
python run_tests.py --exe ./simulator.exe --tests ./riscv_own_tests
```

실행 한도 초과 진단을 포함한 전체 테스트는 다음과 같이 실행한다.

```powershell
python run_tests.py --exe ./simulator.exe --tests ./riscv_own_tests --optional
```

- 기본 실행: 정상 종료 테스트 15개
- --optional: 실행 한도 초과 진단 1개 추가
- --strict-newlines: 표준 출력의 줄바꿈까지 원시 바이트로 비교

최종 통합본에서 16/16 passed를 확인하였다.

## 10. 메모리 및 바이너리 입출력 구현 안내 (배인환)

- memory.cpp에서 readWord(), writeWord(), executeMemory(), loadFiles(), saveData()를 구현하였다.
- readWord()와 writeWord()는 4바이트 단위의 Little-endian 메모리 읽기·쓰기를 처리하고 포인터 및 인덱스 범위를 검사한다.
- executeMemory()는 LW/SW의 유효 주소를 32비트 모듈러 덧셈으로 계산하여 음수 Offset을 처리한다.
- 데이터 세그먼트 범위와 4바이트 정렬을 검증하며 LW 실행 시 x0를 보호한다.
- loadFiles()는 cpu.text.clear()를 통해 명령어 메모리를 비우고 데이터 메모리를 0으로 초기화한다.
- text.bin은 입력 크기에 따라 cpu.text.resize()로 동적으로 할당하고 cpu.text.data()를 통해 적재한다.
- 실제 명령어 파일 크기는 cpu.textSize에 저장한다.
- data.bin은 0~1,024바이트 범위에서 적재하며 빈 파일도 허용한다.
- saveData()는 현재 작업 디렉터리에 정확히 1,024바이트의 data.out을 생성한다. 기존 파일이 있으면 덮어쓴다.

단독 검증에서는 Little-endian 처리, 음수 Offset, 0x100003FC 경계 접근, x0 보호, 정렬·범위 초과 예외, 명령어 메모리 동적 적재 및 데이터 파일 입출력을 확인하였다.

## 11. 명령어 해독 및 즉시값 처리 구현 안내 (문다인)

- decode.cpp에서 decode()와 signExtend()를 구현하였다.
- decode()는 32비트 명령어에서 opcode, funct3, funct7 및 레지스터 번호를 추출하여 지원 명령어 14종을 판별한다.
- 지원하지 않는 명령어 및 인코딩은 Operation::INVALID로 반환한다.
- I형 및 S형 즉시값은 12비트, B형 즉시값은 13비트 부호 확장을 수행한다.
- B형 즉시값은 현재 PC에 바로 더할 수 있는 바이트 단위 변위로 전달한다.
- LUI 즉시값은 Decode 단계에서 상위 20비트 배치를 완료한다.
- signExtend()는 지정된 비트 폭의 값을 2의 보수로 해석하여 int32_t로 반환한다.
- 해독 과정에서는 PC, 레지스터 및 메모리를 변경하지 않는다.

### Decode 단위 테스트

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic decode.cpp test_decode.cpp -o test_decode.exe
.\test_decode.exe
```

정상 해독 17개, 미지원 인코딩 판별 7개, 부호 확장 6개로 총 30개 사례를 검증하였다.

실행 결과:

```
30 Decode checks passed
```

## 12. 산술·논리 연산 및 자체 테스트 구현 안내 (김지수)

- alu.cpp에서 executeALU()와 writeRegister()를 구현하였다.
- ADD, SUB, ADDI, AND, OR, ANDI, ORI, LUI의 총 8개 명령어를 처리한다.
- uint32_t 연산을 사용하여 결과의 하위 32비트를 유지한다.
- 부호 확장된 즉시값을 uint32_t로 변환하여 음수 즉시값을 처리한다.
- LUI는 Decode에서 전달받은 값을 추가 시프트 없이 저장한다.
- writeRegister()에서 목적지 레지스터가 x0인 경우 쓰기 동작을 생략한다.
- ALU에서는 PC와 메모리를 변경하지 않는다.
- Text 메모리의 vector 변경에 맞추어 test_alu.cpp의 초기화 및 비교 방식을 수정하였다.

### ALU 단위 테스트

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic alu.cpp decode.cpp test_alu.cpp -o test_alu.exe
.\test_alu.exe
```

실행 결과:

```
38 ALU checks passed
```

### 자체 테스트 데이터

riscv_own_tests 폴더에 총 16개의 자체 테스트를 구성하였다.

- 정상 종료 테스트 15개
- 실행 한도 초과 선택 진단 1개
- 입력 바이너리 및 기대 출력
- 어셈블리 명령어 목록
- 테스트 목적 및 기대 결과 도출 근거
- 테스트 데이터 생성 코드

기대 출력은 시뮬레이터의 실제 출력 결과를 복사하지 않고 명령어의 의미와 초기 메모리 상태를 기준으로 별도로 지정하였다.

자세한 테스트 구성은 riscv_own_tests/README.md를 참조한다.

## 13. 최종 통합 테스트 및 검증 결과

최종 통합 소스를 대상으로 컴파일 및 검증을 수행하였다.

| 검증 항목 | 결과 |
|---|---|
| 전체 시뮬레이터 컴파일 | 성공 |
| 교수님 제공 샘플 | 5/5 통과 |
| 자체 통합 테스트 | 16/16 통과 |
| ALU 단위 테스트 | 38/38 통과 |
| Decode 단위 테스트 | 30/30 통과 |
| Branch 단위 테스트 | 32/32 통과 |

추가 AI 보조 재검증 환경:

- OS: Linux
- Compiler: g++ 14.2.0
- Python: 3.13.5
- Compile Options: -std=c++17 -Wall -Wextra -Wpedantic

정상 종료 테스트에서는 종료 코드, 표준 출력 및 data.out의 1,024바이트 내용을 기대 결과와 비교하였다.

자체 테스트는 --strict-newlines 옵션을 적용하여 표준 출력의 줄바꿈까지 비교하였다.

전체 자체 테스트 16개 중 마지막 1개는 실행 한도 초과 시 예상대로 비정상 종료하는지를 확인하는 선택 진단이다.

비공개 채점 입력에 대한 통과 여부는 확인할 수 없으며, 현재 검증은 제공 샘플 및 자체 테스트를 대상으로 한다.

## 14. 알려진 제한사항

- 지정된 RV32I 명령어 14개만 지원한다.
- 그 외 명령어는 Invalid instruction으로 처리한다.
- 데이터 메모리는 1,024바이트로 제한한다.
- 메모리 접근은 4바이트 정렬된 LW/SW만 지원한다.
- 압축 명령어, 시스템 호출, 예외·인터럽트, 자기 수정 코드 및 운영체제 기능은 지원하지 않는다.
- 파이프라인, 캐시 및 사이클 단위 타이밍 모델은 구현 범위에 포함하지 않는다.
- 최대 정상 명령어 실행 횟수는 1,000,000회이다.
- 단위 테스트와 자체 테스트는 주요 동작 및 경계 조건에 대한 검증이며 모든 가능한 입력의 완전 탐색은 아니다.

## 15. 참고자료

- RISC-V Instruction Set Manual, Volume I: Unprivileged Architecture, Version 20240411
- https://docs.riscv.org/reference/isa/v20240411/_attachments/riscv-unprivileged.pdf
