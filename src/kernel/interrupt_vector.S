.section ".text"

.global move_exception_vector

// expection_vector + N = our handler
exception_vector:
    ldr pc, reset_handler_abs_addr
    ldr pc, undefined_instruction_handler_abs_addr
    ldr pc, software_interrupt_handler_abs_addr
    ldr pc, prefetch_abort_handler_abs_addr
    ldr pc, data_abort_handler_abs_addr
    nop                                         // reserved
    ldr pc, irq_handler_abs_addr
    ldr pc, fast_irq_handler_abs_addr

reset_handler_abs_addr:                 .word reset_handler
undefined_instruction_handler_abs_addr: .word undefined_instruction_handler
software_interrupt_handler_abs_addr:    .word software_interrupt_handler
prefetch_abort_handler_abs_addr:        .word prefetch_abort_handler
data_abort_handler_abs_addr:            .word data_abort_handler
irq_handler_abs_addr:                   .word irq_handler_asm_wrapper
fast_irq_handler_abs_addr:              .word fast_irq_handler

// move our exception_vector into 0x0000
move_exception_vector:
    push    {r4, r5, r6, r7, r8, r9}             // save registers on the stack
    ldr     r0, =exception_vector                // load the source addr of exception_vector table into r0
    mov     r1, #0x0000                          // move destination address into r1
    ldmia   r0!,{r2, r3, r4, r5, r6, r7, r8, r9} // load first 8 words from src into registers
    stmia   r1!,{r2, r3, r4, r5, r6, r7, r8, r9} // store first 8 words at address 0x0
    ldmia   r0!,{r2, r3, r4, r5, r6, r7, r8}     // load remaining 7 words from the source address into registers
    stmia   r1!,{r2, r3, r4, r5, r6, r7, r8}     // store 7 remaining words into dest address
    pop     {r4, r5, r6, r7, r8, r9}             // restore the saved registers from the stack
    blx     lr                                   // branch to the addr stored in the link reg

irq_handler_asm_wrapper:
    push {r0-r3, r12, lr} // save context onto the stack
    bl irq_handler        // branch to our irq_handler
    pop {r0-r3, r12, lr}  // restore the stack
    subs pc, lr, #4       // weird arm thing i dont question, pc = lr -4
