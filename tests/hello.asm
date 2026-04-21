;
; hello.asm - Simple "Hello, Helios!" example
;
section .data
    msg: db "Hello, Helios!", 0x0a
    msg_len equ $ - msg

section .text
    global _start

_start:
    ; sys_write(1, msg, msg_len)
    mov rax, 1            ; syscall: write
    mov rdi, 1            ; fd: stdout
    mov rsi, msg          ; buffer
    mov rdx, msg_len      ; count
    syscall
    
    ; sys_exit(0)
    mov rax, 60           ; syscall: exit
    mov rdi, 0            ; exit code
    syscall
