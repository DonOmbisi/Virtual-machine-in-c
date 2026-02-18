PUSH 5
CALL entry 1
HALT

entry:
STORE 0

loop:
LOAD 0
JZ end
LOAD 0
PUSH 1
SUB
STORE 0
JMP loop

end:
PUSH 0
RET
