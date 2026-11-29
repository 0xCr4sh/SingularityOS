[bits 64]
[default rel]

section .text

global gdt_load

; ---------------------------------------------------------
; void gdt_load(const struct gdtr *descriptor);
;
; RDI = Pointer to the GDTR structure.
; ---------------------------------------------------------
gdt_load:
    ; Load the new Global Descriptor Table.
    lgdt [rdi]

    ; Reload CS using a far return.
    ;
    ; A normal MOV instruction cannot modify CS.
    ; A far return loads both RIP and CS.
    push qword 0x08

    lea rax, [rel .reload_cs]
    push rax

    retfq

.reload_cs:
    ; Reload the data segment registers.
    mov ax, 0x10

    mov ds, ax
    mov es, ax
    mov ss, ax

    ret