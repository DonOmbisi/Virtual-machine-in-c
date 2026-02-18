; factorial(5) recursion demo
PUSH 5
CALL fact 1
HALT

fact:
STORE 0
LOAD 0
JZ base
LOAD 0
LOAD 0
PUSH 1
SUB
CALL fact 1
MUL
RET

base:
PUSH 1
RET
