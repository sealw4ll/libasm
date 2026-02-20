section .text
    global ft_strcmp ; declare function name

ft_strcmp:
    ; rdi char *s1
    ; rsi char *s2
    xor rax, rax ; reset rax
    xor r11, r11 ; reset r11

loop:
    mov r11b, Byte[rsi] ; cp 1st char from s2
    cmp Byte[rdi], r11b ; cmp s1 and s2 first byte
    jne final ; if not equal jump final
    cmp Byte[rdi], 0 ; compare s1 to \0
    je final ; if \0 jump to final
    inc rdi ; increment
    inc rsi ; increment
    jmp loop ; loop

final:
    xor r11, r11 ; reset r11
    mov al, Byte[rdi] ; cp s1 value to rax (return value)
    mov r11b, Byte[rsi] ; cp s1 value to r11b (temp value)
    sub rax,  r11 ; subtract s2 value from s1
    ret
