section .text
    global ft_strcpy ; declare function name

ft_strcpy:
    ; rdi char *dest
    ; rsi char *src
    mov rax, rdi ; copy dest pointer to rax (return value register)

loop:
    cmp Byte[rsi], 0 ; check if src reach \0
    mov r11, [rsi] ; copy src value to temp var
    mov [rdi], r11 ; copy value into dest
    je final ; if reach \0 return
    inc rsi ; increment src
    inc rdi ; increment dest
    jmp loop ; loop

final:
    ret