.section ".text.boot"

.global _start

// on real hardware, rpi2b drops us into HYP mode, cps #0x13 does not work
_start:
    mrs     r0, cpsr
    and     r0, r0, #0x1f
    cmp     r0, #0x1a           // are we in hyp mode?
    bne     not_hyp
    mov     r0, #0xd3           // svc mode, IRQ+FIQ masked
    msr     spsr_cxsf, r0
    adr     r1, not_hyp
    msr     ELR_hyp, r1         // ELR_hyp = not_hyp
    eret
not_hyp:
    // stop 3 out of 4 cores (single core os)
    mrc p15, #0, r1, c0, c0, #5
    and r1, r1, #3
    cmp r1, #0
    bne halt

    // our C stack should start here and grow down
    // 0x8000 is the address the kernel is read from
    mov sp, #0x8000

    // give each mode its own stack
    // TODO: stackguard / ABT on write to protected page
    cps #0x1b               // UND mode
    mov sp, #0x400
    cps #0x17               // ABT mode
    mov sp, #0x800
    cps #0x12               // IRQ mode
    mov sp, #0xc00
    cps #0x11               // FIQ mode
    mov sp, #0x1000
    cps #0x13               // back to SVC (kernel) mode

    // we nede to define these later when we work with linker (c runtime stuff)
    // C global variables live here, so we need to 0 them out
    ldr r4, =__bss_start
    ldr r9, =__bss_end


    // zero out the bss section
    mov r5, #0
    mov r6, #0
    mov r7, #0
    mov r8, #0
    b       2f

1:
    // store whats in registers r5-r8 into r4 (16 bytes of 0)
    stmia r4!, {r5-r8}

2:
    // looping while r4 < r9
    cmp r4, r9
    blo 1b

    // load address of kernel_main (c function) into r3, then jump to that location
    ldr r3, =kernel_main
    blx r3

halt:
    // we jump here when kernel_main returns and we just do nothing
    wfe
    b halt

