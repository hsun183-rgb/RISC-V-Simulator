.text
.option norvc
lui x1, 0x10000
addi x2, x0, 91
sw x2, 0(x1)
.word 0x0020e463
sw x2, 4(x1)
.word 0x00000000
