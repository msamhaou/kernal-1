section .text
global reload_cs

reload_cs:
    jmp 0x08:setup_segments

setup_segments:
    mov ax, 0x10
    mov ds, eax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
