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
| 김지수 | alu.cpp | 산술·논리 연산, 레지스터 처리, Overflow 처리, 자체 데이터 제작, 보고서 작성 |
| 배인환 | memory.cpp | 메모리 접근, LW/SW, 바이너리 입출력 |
| 신형은 | branch.cpp | 조건 분기, 테스트 자동화 및 검증 |

### 추가 테스트 파일 및 폴더

| 파일명 | 설명 |
|---|---|
| test_alu.cpp | ALU 단위 테스트 |
| test_branch.cpp | 조건 분기 단위 테스트 |
| run_tests.py | 자동화 테스트 실행 및 검증 |
| riscv_own_tests/ | 자체 테스트 입력 및 기대 출력 |
| riscv_own_tests/generate_tests.py | 자체 테스트 데이터 생성 코드 |
| test_decode.cpp | 디코더 단위 테스트 |

## 3. 공통 구현 규칙

- 모든 cpp 파일에 `#include "simulator.h"` 추가
- simulator.h에 정의된 구조체, 변수명, 함수명, 매개변수 및 반환 자료형 사용
- PC 갱신은 main.cpp에서만 수행
- x0 레지스터는 항상 0 유지
- 지원하지 않는 명령어는 Operation::INVALID로 반환
- 조건 분기 함수는 분기 여부만 true 또는 false로 반환
- B-type Immediate는 부호 확장이 완료된 바이트 단위 변위로 전달
- LUI Immediate는 Decode 단계에서 12비트 시프트가 완료된 값으로 전달하며, ALU에서는 추가 시프트 없이 해당 값을 레지스터에 저장
- 메모리 읽기 및 쓰기는 Little-endian 방식 사용
- loadFiles()에서 실제 명령어 파일 크기를 cpu.textSize에 저장
- data.out은 정확히 1,024바이트로 출력
- 명세서에서 지정한 종료 메시지 외 불필요한 표준 출력 금지
- 명령어 메모리 시작 주소: `0x00040000`
- 데이터 메모리 시작 주소: `0x10000000`
- 명령어 메모리는 std::vector<uint8_t>를 사용하여 입력 파일 크기에 따라 동적으로 할당
- 명령어 메모리는 1,024바이트로 제한하지 않음
- 명령어 인출 시 실제 적재된 명령어 메모리의 크기 및 4바이트 주소 정렬 검사
- 데이터 메모리 크기: 1,024바이트 고정
- 최대 정상 명령어 실행 횟수: 1,000,000회
- 실행 한도 도달 후 다음 명령어가 Invalid이면 정상 종료하고, 지원 명령어이면 실행하지 않고 비정상 종료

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

## 5. 개발 환경

- OS: Windows
- Language: C++17
- IDE: Visual Studio Code
- Compiler: g++
- Test Environment: Python 3.15.2

### 의존성

- C++17을 지원하는 컴파일러
- Python 3 (자동화 테스트 실행 시 필요)
- 자동화 테스트는 Python 표준 라이브러리를 사용하므로 별도의 외부 패키지 설치가 필요하지 않음

## 6. 컴파일 및 실행 방법

### 컴파일

프로젝트 루트 디렉터리에서 다음 명령어를 실행합니다.

```bash
g++ -std=c++17 -Wall -Wextra main.cpp decode.cpp alu.cpp memory.cpp branch.cpp -o simulator.exe
```

test_alu.cpp, test_branch.cpp, test_decode.cpp는 별도의 main() 함수를 포함하는 단위 테스트 파일이므로 전체 시뮬레이터 빌드에 포함하지 않습니다.

### 실행

Windows PowerShell 기준:

```powershell
.\simulator.exe text.bin data.bin
```

### 입출력 파일

- text.bin: RISC-V 명령어 바이너리 파일
- data.bin: 초기 데이터 메모리 바이너리 파일
- data.out: 정상 종료 시 현재 작업 디렉터리에 생성되는 1,024바이트 바이너리 파일

입력 파일이 다른 디렉터리에 위치한 경우 해당 파일의 경로를 지정합니다.

## 7. 공동 작업 안내

- 각자 담당하는 cpp 파일을 생성하여 업로드
- simulator.h 수정이 필요한 경우 팀원들과 사전 협의
- 다른 팀원의 담당 파일을 임의로 수정하지 않기
- exe, o 등의 컴파일 결과물은 업로드하지 않기

## 8. 공동 보고서

Google Docs 링크: https://docs.google.com/document/d/18a_0Pxx-uGekInwT37Dc9vvtOmtuTG038lUDj-BXrbo/edit?tab=t.0#heading=h.ru8wktotl46t


## 9. 조건 분기 구현 및 테스트 안내 (신형은)

- `branch.cpp`: BEQ/BNE/BLT/BGE의 조건을 판정하며 `evaluateBranch()`는 분기 여부만 반환합니다. BLT/BGE는 부호 있는 32비트 값으로 비교합니다.
- PC와 레지스터는 변경하지 않습니다. PC 갱신은 `main.cpp`, 즉시값 추출과 부호 확장은 `decode.cpp`에서 수행합니다.
- 2026-11-28 MSYS2 UCRT64에서 분기 단독 검사 32개 통과: `32 branch checks passed`. 같은 값, 다른 값, 음수 및 signed 경계값을 검사했습니다.
- 전체 시뮬레이터 통합 검증은 나머지 소스 통합 후 진행 예정입니다.

### 분기 단독 테스트

저장소 루트에서 실행합니다. MSYS2 UCRT64 / Bash 기준:

```bash
g++ -std=c++17 branch.cpp test_branch.cpp -o test_branch.exe
./test_branch.exe
```

PowerShell에서는 실행 명령을 `.\test_branch.exe`로 사용합니다.

### 전체 빌드 시 주의

`test_branch.cpp`에는 별도의 `main()`이 있으므로 전체 시뮬레이터 빌드에 포함하지 않습니다. `g++ *.cpp` 대신 아래처럼 파일을 지정합니다.

```bash
g++ -std=c++17 main.cpp decode.cpp alu.cpp memory.cpp branch.cpp -o simulator.exe
```

### 통합 후 자동 검증

`run_tests.py`는 Python 3 표준 라이브러리와 기존 `riscv_own_tests`의 입력/기대 결과를 사용합니다. 테스트별 임시 작업 폴더에서 실행하므로 기존 기대 결과를 덮어쓰지 않습니다.

```bash
python run_tests.py --exe ./simulator.exe --tests ./riscv_own_tests
python run_tests.py --exe ./simulator.exe --tests ./riscv_own_tests --optional
```

- 기본: 정상 종료 테스트 15개. `--optional`: 실행 한도 초과 진단 포함.
- 종료 코드, 표준 출력, `data.out`의 바이트 내용과 크기를 비교합니다.
- 기본적으로 CRLF/LF는 동일하게 취급합니다. 줄바꿈까지 정확히 비교하려면 `--strict-newlines`를 추가합니다.
- 현재 자동 검증 도구의 팀 통합본 대상 실행은 미실시입니다.
- `.exe`, `.o` 등 컴파일 결과물은 업로드하지 않습니다.



## 10. 메모리 및 바이너리 입출력 구현 안내 (배인환)

- `memory.cpp`: `readWord()`, `writeWord()`, `executeMemory()`, `loadFiles()`, `saveData()`를 구현했습니다.
- `readWord()` / `writeWord()`: 4바이트 단위의 메모리 읽기·쓰기를 Little-endian 방식으로 처리하며, 포인터 및 인덱스 범위(`0 ~ 1020`)를 검사합니다.
- `executeMemory()`: `LW`/`SW`의 유효 주소를 32비트 모듈러 덧셈(`cpu.reg[rs1] + static_cast<uint32_t>(imm)`)으로 계산해 음수 offset을 처리합니다. 데이터 세그먼트 범위(`0x10000000 ~ 0x100003FF`)와 4바이트 정렬을 검증하며, `LW` 실행 시 `x0` 레지스터는 항상 0을 유지합니다. PC는 변경하지 않습니다.
- `loadFiles()`: 적재 전 `cpu.text`를 비우고 `cpu.data`를 0으로 초기화합니다. `text.bin`(4바이트의 양의 정수배,std::vector<uint8_t> 동적 크기 지원)을 적재해 실제 크기를 `cpu.textSize`에 저장하고, `data.bin`(`0~1,024`바이트)을 적재합니다(빈 파일 허용, 나머지 영역 0 유지).
- `saveData()`: `cpu.data` 전체를 현재 작업 디렉터리의 `data.out`에 1,024바이트 바이너리로 저장(기존 파일 덮어쓰기)하며, 별도의 표준 출력을 하지 않습니다.
- 2026-11-28 `g++ -std=c++17 -Wall -Wextra` 기준 경고 없이 컴파일 및 단독 검증을 통과했습니다(Little-endian 읽기/쓰기, 음수 offset, `0x100003FC` 경계 접근, `x0` 보호, 정렬·범위 초과 예외,1,028B text.bin 동적 적재,`riscv_own_tests`의 0B·7B·1024B `data.bin` 적재 및 `data.out` 1,024바이트 출력 확인).

## 11. 명령어 해독 및 즉시값 처리 구현 안내 (문다인)

- `decode.cpp`: `decode()`와 `signExtend()`를 구현했습니다.
- `decode()`: Fetch에서 전달받은 32비트 기계어에서 `opcode`, `funct3`, `funct7`과 레지스터 번호를 추출하여 지원 명령어 14종을 판별합니다. 미지원 인코딩은 `Operation::INVALID`로 반환하며, PC·레지스터·메모리는 변경하지 않습니다.
- 즉시값 처리: I형은 연속된 12비트를 추출하고, S형과 B형은 흩어진 비트를 재조합합니다. I형과 S형은 12비트, B형은 13비트로 부호를 확장합니다. B형 즉시값은 현재 PC에 바로 더할 수 있는 바이트 단위 변위이며, `LUI` 즉시값은 하위 12비트를 0으로 채워 전달하므로 ALU에서 다시 시프트하지 않습니다.
- `signExtend()`: 지정된 비트 폭의 값을 2의 보수로 해석하여 `int32_t`로 반환합니다. 예를 들어 12비트 값 `0xfff`는 `-1`로 해석합니다.
- `test_decode.cpp`: 정상 해독 17개, 미지원 인코딩 판별 7개, 부호 확장 6개 등 총 30개 사례를 검사합니다. 테스트용 헤더를 사용한 단독 검증에서 `30 Decode checks passed`를 확인했습니다. 별도의 `main()`이 있으므로 전체 시뮬레이터 빌드에는 포함하지 않습니다.
- 단위 테스트 빌드: 저장소 루트에서 `g++ -std=c++17 -Wall -Wextra -Wpedantic decode.cpp test_decode.cpp -o test_decode.exe`를 실행합니다. Bash에서는 `./test_decode.exe`, PowerShell에서는 `.\test_decode.exe`로 테스트를 실행합니다.
