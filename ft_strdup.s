section .text
    global ft_strdup ; declare function name
    extern malloc, ft_strlen, __errno_location ; external function declaration

ft_strdup:
    ; rdi char *s
    call ft_strlen ; call ft strlen
    push rdi ; keep string in stack
    add rax, 1 ; add 1 to length for null terminator
    mov rdi, rax ; move malloc value to rdi
    call malloc wrt ..plt ; call malloc
    cmp rax, 0 ; check if malloc return null
    pop rdi ; pop string back into rdi
    je done ; if malloc return null call done
    xor r11, r11 ; r11 as counter
loop:
    cmp Byte[rdi + r11], 0 ; check if string has reach \0
    je terminate ; terminate string if reac \0
    mov r10b, Byte[rdi + r11] ; copy current char to r10
    mov Byte[rax + r11], r10b ; copy r10 char to rax (return value)
    inc r11 ; increment counter
    jmp loop ; loop

terminate:
    mov Byte[rax + r11], 0 ; null terminate

done:
    ret