"""독립 기대값을 가진 RV32I 프로젝트 자체 테스트 생성기 (Python 3, 표준 라이브러리만 사용).
실행: python generate_tests.py. 기대값은 시뮬레이터 실행 결과로 생성하지 않는다.
"""
from pathlib import Path
import struct
import json

ROOT = Path(__file__).resolve().parent
BASE = 0x40000
SIZE = 1024
MASK = 0xffffffff


def word(value):
    return struct.pack('<I', value & MASK)


def encode(line):
    """제한된 테스트용 어셈블리 표기를 32비트 명령어로 변환한다."""
    op, *args = line.replace(',', ' ').replace('(', ' ').replace(')', ' ').split()
    reg = lambda s: int(s[1:])
    num = lambda s: int(s, 0)
    r_ops = {'add': (0, 0), 'sub': (0, 0x20), 'and': (7, 0), 'or': (6, 0)}
    i_ops = {'addi': 0, 'andi': 7, 'ori': 6}
    b_ops = {'beq': 0, 'bne': 1, 'blt': 4, 'bge': 5}
    if op == '.word':
        return num(args[0])
    if op in r_ops:
        rd, rs1, rs2 = map(reg, args)
        f3, f7 = r_ops[op]
        return f7 << 25 | rs2 << 20 | rs1 << 15 | f3 << 12 | rd << 7 | 0x33
    if op == 'lui':
        rd, imm = reg(args[0]), num(args[1])
        assert 0 <= imm < 2**20
        return imm << 12 | rd << 7 | 0x37
    if op in i_ops or op == 'lw':
        if op == 'lw':
            rd, imm, rs1 = reg(args[0]), num(args[1]), reg(args[2])
            f3, opcode = 2, 0x03
        else:
            rd, rs1, imm = reg(args[0]), reg(args[1]), num(args[2])
            f3, opcode = i_ops[op], 0x13
        assert -2048 <= imm <= 2047
        return (imm & 0xfff) << 20 | rs1 << 15 | f3 << 12 | rd << 7 | opcode
    if op == 'sw':
        rs2, imm, rs1 = reg(args[0]), num(args[1]), reg(args[2])
        assert -2048 <= imm <= 2047
        imm &= 0xfff
        return (imm >> 5) << 25 | rs2 << 20 | rs1 << 15 | 2 << 12 | (imm & 31) << 7 | 0x23
    if op in b_ops:
        rs1, rs2, imm = reg(args[0]), reg(args[1]), num(args[2])
        assert -4096 <= imm <= 4094 and imm % 4 == 0
        imm &= 0x1fff
        return ((imm >> 12) & 1) << 31 | ((imm >> 5) & 63) << 25 | rs2 << 20 | rs1 << 15 | b_ops[op] << 12 | ((imm >> 1) & 15) << 8 | ((imm >> 11) & 1) << 7 | 0x63
    raise ValueError(line)


def program(s):
    return [line.strip() for line in s.strip().splitlines() if line.strip()]


manifest = []


def case(name, title, lines, initial, changes, explanation, stop=None, error=False):
    """changes는 직접 도출한 (바이트 오프셋: 최종 32비트 값)이다."""
    folder = ROOT / name
    folder.mkdir(exist_ok=True)
    words = [encode(line) for line in lines]
    assert 0 < len(words) * 4 <= SIZE and words[-1] == 0
    assert len(initial) <= SIZE
    (folder / 'text.bin').write_bytes(b''.join(map(word, words)))
    (folder / 'data.bin').write_bytes(initial)
    (folder / 'program.s').write_text('.text\n.option norvc\n' + '\n'.join(lines) + '\n', encoding='utf-8')
    listing = ['| 주소 | 기계어 | 명령어 |', '|---|---|---|']
    listing += [f'| 0x{BASE+4*i:08x} | 0x{w:08x} | `{line}` |' for i,(w,line) in enumerate(zip(words,lines))]
    if error:
        stdout = ''
        output = '비정상 종료(종료 코드 != 0), 표준 출력 없음. 오류 문구·data.out 생성 여부는 명세에서 정하지 않으므로 비교하지 않음.'
        (folder / 'expected_exit.txt').write_text('nonzero\n', encoding='ascii')
        (folder / 'expected_stdout.txt').write_bytes(b'')
        expected_pc = None
    else:
        stop = len(words)-1 if stop is None else stop
        assert 0 <= stop < len(words)
        expected_pc = f'0x{BASE+4*stop:08x}'
        stdout = f'PC {expected_pc} invalid instruction 0x{words[stop]:08x}\n'
        (folder / 'expected_stdout.txt').write_bytes(stdout.encode('ascii'))
        expected = bytearray(initial.ljust(SIZE, b'\x00'))
        for offset,value in changes.items():
            assert offset % 4 == 0 and 0 <= offset <= SIZE-4
            expected[offset:offset+4] = word(value)
        (folder / 'expected_data.out').write_bytes(expected)
        output = f'종료 코드 0, 표준 출력: `{stdout.strip()}`\n\n`expected_data.out`은 1,024바이트. 초기 data.bin을 0으로 패딩한 뒤 다음 워드만 지정한 값으로 저장한다. 나머지 바이트는 그대로 유지한다.\n\n'
        output += '| 데이터 주소 | 최종 워드 | 파일 내 4바이트 (little-endian) |\n|---|---|---|\n'
        output += '\n'.join(f'| 0x{0x10000000+offset:08x} | 0x{value&MASK:08x} | `{word(value).hex(" ")}` |' for offset,value in sorted(changes.items())) if changes else '| 변경 없음 | — | — |'
    note = f'# {title}\n\n## 테스트 목적 및 기대 결과 도출\n\n{explanation}\n\n## 입력\n\n- text.bin: {len(words)*4}바이트\n- data.bin: {len(initial)}바이트\n\n## 기대 출력\n\n{output}\n\n## 기계어 목록\n\n' + '\n'.join(listing) + '\n'
    (folder / 'explanation.md').write_text(note, encoding='utf-8')
    manifest.append(dict(name=name,title=title,text_bytes=len(words)*4,data_bytes=len(initial),expected_pc=expected_pc,expected_stdout=stdout.strip(),expected_exit='nonzero' if error else 0))


def generate():
    manifest.clear()
    case('test01_arithmetic', 'ADD / SUB / ADDI 및 레지스터 덮어쓰기', program('''
        lui x1, 0x10000
        addi x2, x0, 37
        addi x3, x0, -12
        add x4, x2, x3
        sub x5, x3, x2
        addi x2, x2, -5
        sw x4, 0(x1)
        sw x5, 4(x1)
        sw x2, 8(x1)
        sw x31, 12(x1)
        .word 0x00000000
    '''), b'', {0:25,4:-49,8:32,12:0}, '37 + (-12) = 25, -12 - 37 = -49(0xffffffcf), 37 - 5 = 32. x31은 건드리지 않았으므로 초기값 0이다.')
    case('test02_bitwise', 'AND / OR / ANDI / ORI 및 음수 즉시값', program('''
        lui x1, 0x10000
        lw x2, 0(x1)
        lw x3, 4(x1)
        and x4, x2, x3
        or x5, x2, x3
        andi x6, x2, -256
        ori x7, x2, -2048
        sw x4, 8(x1)
        sw x5, 12(x1)
        sw x6, 16(x1)
        sw x7, 20(x1)
        .word 0x00000000
    '''), word(0x12345678)+word(0x00ff00ff), {8:0x00340078,12:0x12ff56ff,16:0x12345600,20:0xfffffe78}, 'x2=0x12345678, x3=0x00ff00ff. AND=0x00340078, OR=0x12ff56ff. -256은 32비트 0xffffff00, -2048은 0xfffff800으로 부호 확장한다. ANDI=0x12345600, ORI=0xfffffe78. 초기 8바이트는 유지된다.')
    case('test03_overflow_lui', 'LUI, 32비트 Overflow / Underflow 및 즉시값 경계', program('''
        lui x1, 0x10000
        lui x31, 0x80000
        lui x30, 0xfffff
        addi x30, x30, -1
        addi x2, x0, -1
        addi x3, x2, 1
        sub x4, x0, x2
        sub x5, x0, x4
        add x6, x31, x31
        addi x7, x0, 2047
        addi x8, x0, -2048
        sw x31, 0(x1)
        sw x30, 4(x1)
        sw x3, 8(x1)
        sw x4, 12(x1)
        sw x5, 16(x1)
        sw x6, 20(x1)
        sw x7, 24(x1)
        sw x8, 28(x1)
        .word 0x00000000
    '''), b'\xaa'*32, {0:0x80000000,4:0xffffefff,8:0,12:1,16:0xffffffff,20:0,24:2047,28:-2048}, 'LUI 0x80000→0x80000000, 0xfffff→0xfffff000; 이후 -1→0xffffefff. 0xffffffff+1→0, 0-0xffffffff→1, 0-1→0xffffffff, 0x80000000+0x80000000→0. 12비트 signed 즉시값 범위의 양끝 2047/-2048도 저장한다. 초기 0xaa는 결과가 실제로 기록되었는지 확인하기 위해 사용한다.')
    case('test04_x0', 'x0 고정: 모든 레지스터 쓰기 명령어', program('''
        lui x1, 0x10000
        addi x2, x0, 7
        addi x3, x0, 3
        add x0, x2, x3
        sw x0, 4(x1)
        sub x0, x2, x3
        sw x0, 8(x1)
        addi x0, x2, 8
        sw x0, 12(x1)
        and x0, x2, x3
        sw x0, 16(x1)
        or x0, x2, x3
        sw x0, 20(x1)
        andi x0, x2, 3
        sw x0, 24(x1)
        ori x0, x2, 8
        sw x0, 28(x1)
        lui x0, 0xabcde
        sw x0, 32(x1)
        lw x0, 0(x1)
        sw x0, 36(x1)
        addi x4, x0, 19
        sw x4, 40(x1)
        .word 0x00000000
    '''), word(0xdeadbeef)+b'\xff'*40, {**{i:0 for i in range(4,40,4)},40:19}, 'ADD, SUB, ADDI, AND, OR, ANDI, ORI, LUI, LW의 목적지로 x0를 지정한다. 각 명령어 직후 x0를 메모리에 저장해 9번 모두 0인지 확인한다. 마지막 x4=0+19=19. 초기 0xdeadbeef는 그대로 유지.')
    case('test05_memory', 'LW / SW, little-endian, 음수 Offset, 부분 입력 및 최종 주소', program('''
        lui x1, 0x10000
        addi x2, x1, 12
        lw x3, -12(x2)
        lw x4, -8(x2)
        lw x5, -4(x2)
        sw x3, -4(x2)
        sw x4, 1020(x1)
        lw x6, 1020(x1)
        sw x6, 16(x1)
        sw x5, 20(x1)
        .word 0x00000000
    '''), bytes.fromhex('78 56 34 12 ab cd ef'), {8:0x12345678,16:0x00efcdab,20:0,1020:0x00efcdab}, 'data.bin은 7바이트이므로 주소 +4의 워드는 ab cd ef 00→0x00efcdab, +8 워드는 0이다. x2=base+12. 음수 LW 변위 -12/-8/-4와 SW -4를 검사한다. 마지막 워드 주소는 base+1020=0x100003fc이고, +1020에 저장 후 읽어 +16에 복사한다.')
    lines=program('''
        lui x1, 0x10000
        addi x2, x0, -1
        addi x3, x0, 1
        lui x4, 0x80000
        addi x5, x0, 0
    ''')
    # 조건이 거짓일 때만 후속 ADDI가 실행된다. 각 비트는 고유한 분기 검증 지표이다.
    branches=[('beq x2, x2, 8',1),('beq x2, x3, 8',2),('bne x2, x3, 8',4),('bne x2, x2, 8',8),('blt x2, x3, 8',16),('blt x3, x2, 8',32),('bge x2, x3, 8',64),('bge x3, x2, 8',128),('blt x4, x5, 8',256),('bge x4, x4, 8',512)]
    for branch,bit in branches:
        lines += [branch, f'addi x10, x10, {bit}']
    case('test06_branches', 'BEQ / BNE / BLT / BGE의 참·거짓 및 signed 경계', lines+['sw x10, 0(x1)','.word 0x00000000'], b'\xff'*4, {0:106}, '각 분기는 +8이면 바로 다음 ADDI를 건너뛴다. x2=-1, x3=1, x4=-2147483648, x5=0. 순서대로 분기 여부는 참/거짓/참/거짓/참/거짓/거짓/참/참/참이다. 거짓인 2·4·6·7번째 분기의 ADDI만 실행되어 x10=2+8+32+64=106(0x6a).')
    case('test07_backward_loop','역방향 분기와 반복 횟수',program('''
        lui x1, 0x10000
        addi x2, x0, 5
        add x3, x3, x2
        addi x2, x2, -1
        bne x2, x0, -8
        sw x3, 0(x1)
        sw x2, 4(x1)
        .word 0x00000000
    '''), b'\xff'*8,{0:15,4:0},'BNE의 PC는 0x00040010이고 -8을 더하면 0x00040008(ADD)이다. x3=5+4+3+2+1=15, x2=0이면 분기가 거짓이 되어 다음 SW로 이동한다. 정상 명령어는 2+5×3+2=19개 실행한다.')
    lines=['lui x1, 0x10000','lw x2, 0(x1)','sw x2, 1020(x1)','beq x0, x0, 1004','sw x0, 4(x1)']
    lines+=['addi x0, x0, 0']*(255-len(lines)) + ['.word 0x00000000']
    case('test08_full_segments','text / data 1KB 및 큰 양의 분기 변위',lines, bytes(range(256))*4, {1020:0x03020100},'text와 data 모두 정확히 1024바이트. 첫 워드 00 01 02 03을 마지막 워드에 복사한다. BEQ는 PC=0x0004000c에서 +1004(0x3ec)로 0x000403f8에 도달하고, ADDI x0,x0,0 한 개를 실행한 뒤 마지막 0x000403fc의 invalid에서 종료한다. 중간의 SW x0,4(x1)은 건너뛰므로 초기 워드 0x07060504를 유지한다. 나머지 초기 바이트도 모두 유지.')
    invalids=[
        ('test09_invalid_r_funct7','지원하지 않는 R-type funct7',0x022081b3,'MUL x3,x1,x2의 인코딩. opcode=0x33, funct3=0이지만 funct7=1로 ADD/SUB가 아니다.'),
        ('test10_invalid_i_funct3','지원하지 않는 I-type funct3',0x00111193,'SLLI x3,x2,1의 인코딩. opcode=0x13, funct3=1이므로 지원하지 않는다.'),
        ('test11_invalid_load_funct3','지원하지 않는 Load funct3',0x00008183,'LB x3,0(x1)의 인코딩. opcode=0x03, funct3=0으로 LW의 funct3=2와 다르다.'),
        ('test12_invalid_store_funct3','지원하지 않는 Store funct3',0x00008023,'SB x0,0(x1)의 인코딩. opcode=0x23, funct3=0으로 SW가 아니다. 메모리에 한 바이트라도 쓰면 안 된다.'),
        ('test13_invalid_branch_funct3','지원하지 않는 Branch funct3',0x0020e463,'BLTU x1,x2,+8의 인코딩. opcode=0x63, funct3=6으로 지원 범위 밖이다.'),
        ('test14_invalid_opcode','지원하지 않는 opcode (ECALL)',0x00000073,'ECALL은 opcode=0x73으로 지원 범위 밖이다. 시스템 호출도 수행하지 않는다.'),
    ]
    for name,title,raw,why in invalids:
        case(name,title,['lui x1, 0x10000','addi x2, x0, 91','sw x2, 0(x1)',f'.word 0x{raw:08x}','sw x2, 4(x1)','.word 0x00000000'],word(0x12345678)+word(0x89abcdef),{0:91},why+' 3개 정상 명령어를 실행한 후 0x0004000c에서 종료한다. 첫 워드는 91, 두 번째 워드는 0x89abcdef 유지. invalid 뒤의 SW는 실행되지 않는다.',stop=3)
    # 초기 3개 + 499998회 x 2개 루프 + 마지막 SW = 정확히 1000000개.
    for name,n,error in [('test15_exact_limit',499998,False),('test16_over_limit_optional',499999,True)]:
        lines=['lui x1, 0x10000','lui x2, 0x7a',f'addi x2, x2, {n-0x7a000}','addi x2, x2, -1','bne x2, x0, -4','sw x2, 0(x1)','.word 0x00000000']
        explanation=f'x2=0x7a000+{n-0x7a000}={n}. ADDI/BNE 루프를 {n}회 수행하면 초기 3개 + 2×{n} + 마지막 SW 1개 = {4+2*n:,}개 정상 명령어가 필요하다. '
        explanation+=('100만 개 실행 후 다음 fetch는 지원 명령어이므로 더 실행하지 않고 비정상 종료해야 한다. 정상 기능 채점 범위 밖의 추가 진단용이다.' if error else '정확히 100만 개 실행하고 다음 fetch가 invalid이므로 정상 종료해야 한다. 마지막 SW는 0을 저장한다.')
        case(name,'실행 제한 초과(선택 진단)' if error else '정확히 100만 개 실행 후 정상 종료',lines,word(0xdeadbeef),{} if error else {0:0},explanation,error=error)
    (ROOT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')


if __name__ == '__main__':
    generate()
    print(f'Generated {len(manifest)} test cases.')
