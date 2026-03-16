# Test case 1: basic arithmetic and control
start:
    addi x1, x0, 10
    addi x2, x0, 20
    add  x3, x1, x2
    sub  x4, x2, x1
    and  x5, x1, x2
    or   x6, x1, x2
    xor  x7, x1, x2
    sll  x8, x1, x2
    srl  x9, x3, x1
    slt  x10, x1, x2
    sltu x11, x1, x2
    addi x12, x0, 5
    slli x13, x12, x0
    srli x14, x3, x0
    srai x15, x4, x0
    sw   x3, 0(x0)
    lw   x16, 0(x0)
    beq  x1, x16, done
    addi x1, x1, 1
    jal  x0, start
done:
    add  x0, x0, x0
