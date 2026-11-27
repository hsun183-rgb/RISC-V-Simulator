.text
.option norvc
lui x1, 0x10000
lui x2, 0x7a
addi x2, x2, 286
addi x2, x2, -1
bne x2, x0, -4
sw x2, 0(x1)
.word 0x00000000
