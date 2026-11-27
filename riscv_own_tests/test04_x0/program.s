.text
.option norvc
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
