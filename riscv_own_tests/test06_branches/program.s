.text
.option norvc
lui x1, 0x10000
addi x2, x0, -1
addi x3, x0, 1
lui x4, 0x80000
addi x5, x0, 0
beq x2, x2, 8
addi x10, x10, 1
beq x2, x3, 8
addi x10, x10, 2
bne x2, x3, 8
addi x10, x10, 4
bne x2, x2, 8
addi x10, x10, 8
blt x2, x3, 8
addi x10, x10, 16
blt x3, x2, 8
addi x10, x10, 32
bge x2, x3, 8
addi x10, x10, 64
bge x3, x2, 8
addi x10, x10, 128
blt x4, x5, 8
addi x10, x10, 256
bge x4, x4, 8
addi x10, x10, 512
sw x10, 0(x1)
.word 0x00000000
