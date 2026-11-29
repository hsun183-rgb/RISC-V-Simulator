# RISC-V Simulator 자체 테스트 데이터 (컴퓨터구조 2조)

## 1. 목적 및 범위

교수님 제공 5개 샘플과 별개의 자체 테스트다. 명세서 2~6절의 14개 명령어, 32비트 및 부호 처리, 메모리/파일 입출력, 분기, invalid 종료, 실행 제한을 검증한다. 총 16개: 정상 종료 기대 15개, 실행 제한 초과 선택 진단 1개. 모든 입력은 text/data 1KB 이하이며 text의 마지막 4바이트는 0이다. test16만 정상 기능 채점용 실행 횟수 범위를 벗어난다.

기대 출력은 명령어의 의미를 바탕으로 계산한 값으로 작성했다. 생성기는 기대값을 시뮬레이터에서 가져오지 않는다. 현재 팀 C++ 코드의 내부 LUI 전달 방식에 의존하지 않고 바이너리 입력/출력 인터페이스만 사용한다.

## 2. 파일 구조

각 테스트 폴더에 다음 파일이 포함된다.

- `text.bin`: 실제 little-endian 기계어 바이너리 (텍스트 아님)
- `data.bin`: 실제 초기 데이터 바이너리 (빈 파일일 수 있음)
- `expected_stdout.txt`: 정확한 기대 표준 출력, 마지막 LF 포함(선택 진단은 빈 파일)
- `expected_data.out`: 정확히 1024바이트의 기대 데이터 바이너리 (정상 종료 케이스만)
- `program.s`: 사람이 읽는 어셈블리 입력; `.word`는 원시 명령어 값
- `explanation.md`: 테스트 목적, 수식 및 기대값 도출, 전체 주소/기계어 목록
- `expected_exit.txt`: 선택 진단의 비정상 종료 요구사항(test16만)

루트의 `generate_tests.py`는 입력과 기대값 재생성용이다. Python 3 표준 라이브러리만 사용하며 C++ 시뮬레이터 실행에는 필요하지 않다. `manifest.json`은 케이스 목록 및 기대 종료 출력으로, 테스트 자동화 담당자가 활용할 수 있다.

## 3. 테스트 목록

| 폴더 | 목적 | text 크기 | data 크기 | 기대 종료 PC |
|---|---|---:|---:|---|
| `test01_arithmetic` | ADD / SUB / ADDI 및 레지스터 덮어쓰기 | 44 B | 0 B | 0x00040028 |
| `test02_bitwise` | AND / OR / ANDI / ORI 및 음수 즉시값 | 48 B | 8 B | 0x0004002c |
| `test03_overflow_lui` | LUI, 32비트 Overflow / Underflow 및 즉시값 경계 | 80 B | 32 B | 0x0004004c |
| `test04_x0` | x0 고정: 모든 레지스터 쓰기 명령어 | 96 B | 44 B | 0x0004005c |
| `test05_memory` | LW / SW, little-endian, 음수 Offset, 부분 입력 및 최종 주소 | 44 B | 7 B | 0x00040028 |
| `test06_branches` | BEQ / BNE / BLT / BGE의 참·거짓 및 signed 경계 | 108 B | 4 B | 0x00040068 |
| `test07_backward_loop` | 역방향 분기와 반복 횟수 | 32 B | 8 B | 0x0004001c |
| `test08_full_segments` | text / data 1KB 및 큰 양의 분기 변위 | 1024 B | 1024 B | 0x000403fc |
| `test09_invalid_r_funct7` | 지원하지 않는 R-type funct7 | 24 B | 8 B | 0x0004000c |
| `test10_invalid_i_funct3` | 지원하지 않는 I-type funct3 | 24 B | 8 B | 0x0004000c |
| `test11_invalid_load_funct3` | 지원하지 않는 Load funct3 | 24 B | 8 B | 0x0004000c |
| `test12_invalid_store_funct3` | 지원하지 않는 Store funct3 | 24 B | 8 B | 0x0004000c |
| `test13_invalid_branch_funct3` | 지원하지 않는 Branch funct3 | 24 B | 8 B | 0x0004000c |
| `test14_invalid_opcode` | 지원하지 않는 opcode (ECALL) | 24 B | 8 B | 0x0004000c |
| `test15_exact_limit` | 정확히 100만 개 실행 후 정상 종료 | 28 B | 4 B | 0x00040018 |
| `test16_over_limit_optional` | 실행 제한 초과(선택 진단) | 28 B | 4 B | 비정상 종료 |

## 4. C++ 팀 프로젝트에서 실행 (Windows PowerShell)

이 폴더를 팀 소스 폴더 안에 두고, 모든 `.cpp` 작성 및 통합 후 해당 소스 폴더에서 실행한다.

```powershell
g++ -std=c++17 main.cpp decode.cpp alu.cpp memory.cpp branch.cpp -o simulator.exe
.\simulator.exe .\riscv_own_tests\test01_arithmetic\text.bin .\riscv_own_tests\test01_arithmetic\data.bin
```

기대 표준 출력:

```
PC 0x00040028 invalid instruction 0x00000000
```

`data.out`은 현재 작업 디렉터리에 생긴다. 기대 출력 파일과 바이너리 단위로 비교한다.

```powershell
fc.exe /b data.out .\riscv_own_tests\test01_arithmetic\expected_data.out
(Get-Item data.out).Length
```

`fc.exe`가 차이가 없다고 표시하고 파일 크기가 1024이면 데이터 출력이 일치한 것이다. 표준 출력은 `expected_stdout.txt`와 비교한다. 정확한 바이트 비교(줄바꿈 포함)는 자동 검증 프로그램에서 stdout을 바이너리로 캡처해 수행하는 것이 좋다. 각 정상 테스트 실행 전 기존 data.out을 삭제하거나 별도의 작업 디렉터리에서 실행하여 이전 결과를 오인하지 않도록 한다. 기대 결과 파일을 실제 출력 경로로 사용하지 않는다.

test16은 정상 기능 채점 범위 밖의 선택 진단이다. 종료 코드가 0이 아니어야 한다. 제공한 기대 stdout은 빈 파일이며 이는 불필요한 표준 출력이 없는 팀 구현을 가정한 것이다. 오류 문구/데이터 파일 생성 여부는 명세에서 구체적으로 정하지 않으므로 비교 대상에서 제외한다.


## 5. 검증 현황 및 AI 활용 기록 참고

- 명령어 인코딩: Clang RISC-V 어셈블러 및 llvm-objcopy로 16개 text.bin의 교차검증을 완료하였다. Invalid instruction은 .word 원시값이 보존되는지 확인하였다.
- 기대 출력: 수동으로 지정한 기대값과 이전 AI 작성 Python 시뮬레이터의 표준 출력, 데이터 바이트 및 선택 진단 종료 코드를 비교하여 16개 모두 일치함을 확인하였다. 해당 Python 시뮬레이터는 독립 구현으로 간주하지 않는다.
- 최종 팀 C++ 시뮬레이터: 최종 통합본을 대상으로 추가 검증을 수행하여 자체 테스트 16/16 통과를 확인하였다.
- 정상 종료 테스트 15개에서는 종료 코드, 표준 출력 및 data.out의 1,024바이트 내용이 기대 결과와 일치하였다.
- 실행 한도 초과 진단 1개에서는 예상대로 비정상 종료하는 것을 확인하였다.
- 추가 AI 보조 검증 환경: Linux, g++ 14.2.0, Python 3.13.5.
- AI 활용: OpenAI ChatGPT를 사용하였으며 세부 모델 및 버전은 확인 불가하다. 2026년 11월 웹 대화형 서비스를 통해 자체 테스트 설계, 생성 코드, 설명 초안 및 교차검증에 활용하였다.
- 김지수의 테스트 영역 AI 활용 등급은 3(주요 생성)이며, 구체적인 채택·수정 범위 및 검증 근거는 최종 보고서 9장을 참조한다.
- 자동 검증 프로그램 run_tests.py는 팀 저장소 루트에 위치하며 신형은이 담당하였다. 자체 테스트 입력 및 기대 결과 제작과 자동 실행·비교 도구 제작은 구분한다.

### 전체 자동 검증 실행

프로젝트 루트에서 다음 명령을 실행한다.

```powershell
python run_tests.py --exe ./simulator.exe --tests ./riscv_own_tests --optional
```

기본 실행은 정상 종료 테스트 15개이며, --optional 옵션을 지정하면 실행 한도 초과 진단 1개를 추가한다.


## 6. 재생성

```powershell
python .\riscv_own_tests\generate_tests.py
```

생성기는 자기 폴더에 테스트를 다시 쓴다. 기존 테스트 파일을 수정했다면 먼저 백업한다.
