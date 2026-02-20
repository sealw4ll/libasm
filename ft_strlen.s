section .text
    global ft_strlen ; declare function name

ft_strlen:
    ; rdi char *s (first arg) 
    xor rax, rax ; clear rax to use as counter

loop:
    cmp Byte[rdi + rax], 0 ; compare current byte with null
    je final ; jump to final IF byte equal null
    inc rax ;  inc rax (return var / counter)
    jmp loop ; loop again

final:
    ret ; return (return value stored in rax)