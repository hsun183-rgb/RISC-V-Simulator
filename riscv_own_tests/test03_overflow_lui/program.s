.text
.option norvc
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
