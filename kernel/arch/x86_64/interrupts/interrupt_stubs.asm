[bits 64]
[default rel]

section .text

extern interrupt_dispatcher


;; Macro for exceptions that DO NOT push an error code
%macro ISR_NOERRCODE 1
global isr%1
isr%1:
    push qword 0         ; Push a dummy error code to keep stack uniform
    push qword %1        ; Push the interrupt number
    jmp isr_common_stub
%endmacro

; Macro for exceptions that DO push an error code
%macro ISR_ERRCODE 1
global isr%1
isr%1:
    push qword %1        ; Push the interrupt number (error code is already pushed)
    jmp isr_common_stub
%endmacro



; ---------------------------------------------------------
; Interrupts
; ---------------------------------------------------------

; ---------------------------------------------------------
; CPU Exceptions
; ---------------------------------------------------------

ISR_NOERRCODE   0
ISR_NOERRCODE   1
ISR_NOERRCODE   2
ISR_NOERRCODE   3
ISR_NOERRCODE   4
ISR_NOERRCODE   5
ISR_NOERRCODE   6
ISR_NOERRCODE   7
ISR_ERRCODE     8
ISR_NOERRCODE   9
ISR_ERRCODE     10
ISR_ERRCODE     11
ISR_ERRCODE     12
ISR_ERRCODE     13
ISR_ERRCODE     14
ISR_NOERRCODE   15
ISR_NOERRCODE   16
ISR_ERRCODE     17
ISR_NOERRCODE   18
ISR_NOERRCODE   19
ISR_NOERRCODE   20
ISR_ERRCODE     21
ISR_NOERRCODE   22
ISR_NOERRCODE   23
ISR_NOERRCODE   24
ISR_NOERRCODE   25
ISR_NOERRCODE   26
ISR_NOERRCODE   27
ISR_NOERRCODE   28
ISR_ERRCODE     29
ISR_ERRCODE     30
ISR_NOERRCODE   31

; ---------------------------------------------------------
; Hardware IRQs (Legacy PIC)
; ---------------------------------------------------------
ISR_NOERRCODE 32
ISR_NOERRCODE 33
ISR_NOERRCODE 34
ISR_NOERRCODE 35
ISR_NOERRCODE 36
ISR_NOERRCODE 37
ISR_NOERRCODE 38
ISR_NOERRCODE 39

ISR_NOERRCODE 40
ISR_NOERRCODE 41
ISR_NOERRCODE 42
ISR_NOERRCODE 43
ISR_NOERRCODE 44
ISR_NOERRCODE 45
ISR_NOERRCODE 46
ISR_NOERRCODE 47

; ---------------------------------------------------------
; Common interrupt handler
; ---------------------------------------------------------
isr_common_stub:
    ; Save all general-purpose registers.
    push rax
    push rbx
    push rcx
    push rdx
    push rbp
    push rdi
    push rsi
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15


    ; Clear the direction flag before entering C.
    cld

    ; Preserve the address of our saved register frame.
    mov r12, rsp

    ; First argument: pointer to the interrupt frame.
    mov rdi, rsp

    ; Align the stack to 16 bytes before calling C.
    and rsp, -16

    call interrupt_dispatcher

    ; Restore the original interrupt stack.
    mov rsp, r12

    ; Restore general-purpose registers.
    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rsi
    pop rdi
    pop rbp
    pop rdx
    pop rcx
    pop rbx
    pop rax

    ; Discard vector number and error code.
    add rsp, 16

    ; Restore CPU state and resume interrupted execution.
    iretq