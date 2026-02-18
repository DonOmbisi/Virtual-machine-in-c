; naive fib recursion: fib(6) = 8 (careful: grows fast)
PUSH 6
CALL fib 1
HALT

fib:
STORE 0
LOAD 0
PUSH 1
SUB
JZ base1
LOAD 0
JZ base0

; fib(n-1)
LOAD 0
PUSH 1
SUB
CALL fib 1

; fib(n-2)
LOAD 0
PUSH 2
SUB
CALL fib 1

ADD
RET

base0:
PUSH 0
RET

base1:
PUSH 1
RET
