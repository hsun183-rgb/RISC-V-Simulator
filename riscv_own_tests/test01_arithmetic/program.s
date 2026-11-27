.text
.option norvc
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
