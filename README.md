# RISC-V-Simulator
2026-2 컴퓨터구조 2조 RISC-V 시뮬레이터 구현 프로젝트
# RISC-V Simulator

2026학년도 2학기 컴퓨터구조 2조 프로젝트

## 1. 프로젝트 개요

C++을 이용하여 RISC-V 32비트 명령어를 해독하고 실행하는 시뮬레이터를 구현한다.

## 2. 역할 분담 및 파일 구성

| 담당자 | 파일명 | 담당 기능 |
|---|---|---|
| 지현서 | main.cpp, simulator.h | 전체 구조, Fetch, PC 갱신, 종료 처리, 코드 통합 |
| 문다인 | decode.cpp | 명령어 해독, Immediate 추출, 부호 확장 |
| 김지수 | alu.cpp | 산술·논리 연산, 레지스터 처리, Overflow 처리, 자체 데이터 제작, 보고서 작성 |
| 배인환 | memory.cpp | 메모리 접근, LW/SW, 바이너리 입출력 |
| 신형은 | branch.cpp | 조건 분기, 테스트 자동화 및 검증 |

## 3. 공통 구현 규칙

- 모든 cpp 파일에 `#include "simulator.h"` 추가
- simulator.h에 정의된 구조체, 변수명, 함수명, 매개변수 및 반환 자료형 사용
- PC 갱신은 main.cpp에서만 수행
- x0 레지스터는 항상 0 유지
- 지원하지 않는 명령어는 Operation::INVALID로 반환
- 조건 분기 함수는 분기 여부만 true 또는 false로 반환
- B-type Immediate는 부호 확장이 완료된 바이트 단위 변위로 전달
- LUI Immediate는 시프트 전 상위 20비트 값을 전달하고 ALU에서 12비트 시프트 수행 (합의 필요)
- 메모리 읽기 및 쓰기는 Little-endian 방식 사용
- loadFiles()에서 실제 명령어 파일 크기를 cpu.textSize에 저장
- data.out은 정확히 1,024바이트로 출력
- 명세서에서 지정한 종료 메시지 외 불필요한 표준 출력 금지

## 4. 전체 실행 순서

1. CPU 초기화
2. 입력 바이너리 파일 적재
3. Fetch
4. Decode
5. Invalid instruction 및 실행 횟수 확인
6. Execute
7. PC 갱신
8. 명령어 실행 반복
9. 종료 메시지 출력 및 data.out 생성

## 5. 개발 환경

- Language: C++17
- IDE: Visual Studio Code
- Compiler: g++

## 6. 컴파일 및 실행 방법

전체 소스 코드 작성 및 통합 후 실행

컴파일:

`g++ -std=c++17 main.cpp decode.cpp alu.cpp memory.cpp branch.cpp -o simulator.exe`

실행:

`.\simulator.exe text.bin data.bin`

## 7. 공동 작업 안내

- 각자 담당하는 cpp 파일을 생성하여 업로드
- simulator.h 수정이 필요한 경우 팀원들과 사전 협의
- 다른 팀원의 담당 파일을 임의로 수정하지 않기
- exe, o 등의 컴파일 결과물은 업로드하지 않기

## 8. 공동 보고서

Google Docs 링크: https://docs.google.com/document/d/18a_0Pxx-uGekInwT37Dc9vvtOmtuTG038lUDj-BXrbo/edit?tab=t.0#heading=h.ru8wktotl46t
