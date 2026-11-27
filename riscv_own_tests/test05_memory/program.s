.text
.option norvc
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
