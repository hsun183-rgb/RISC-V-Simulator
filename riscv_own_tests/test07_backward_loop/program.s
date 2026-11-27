.text
.option norvc
lui x1, 0x10000
addi x2, x0, 5
add x3, x3, x2
addi x2, x2, -1
bne x2, x0, -8
sw x3, 0(x1)
sw x2, 4(x1)
.word 0x00000000
