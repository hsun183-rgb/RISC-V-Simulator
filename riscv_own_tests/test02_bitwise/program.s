.text
.option norvc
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
