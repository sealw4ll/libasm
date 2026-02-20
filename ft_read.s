section .text
    global ft_read ; declare function name
    extern __errno_location ; ; external function declaration

ft_read:
    mov rax, 0 ; syscall 0 for read
    syscall ; call read
    cmp rax, 0 ; cmp syscall return value
    jge done ; if ret value is negative jump fail
    neg eax ; change errno value from negative to positive
    push rax ; save errno to stack

    ; wrt is with respects to, plt is procedure linkage table
    call __errno_location wrt ..plt
    ; plt is a stub that handles redirection to dynamically linked functions like errno_location

    pop r11 ; pop errno into r11
    mov dword[rax], r11d ; set errno
    mov rax, -1 ; set return value
    ret

done:
    ret