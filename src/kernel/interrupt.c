#include <kernel/kerio.h>

void irq_handler(void) {
    kprintf("IRQ HANDLER\n");
    while(1);
}

void __attribute__((interrupt ("ABORT"))) reset_handler(void) {
    kprintf("RESET HANDLER\n");
    while(1);
}

void __attribute__ ((interrupt ("ABORT"))) prefetch_abort_handler(void) {
    kprintf("PREFETCH ABORT HANDLER\n");
    while(1);
}
void __attribute__ ((interrupt ("ABORT"))) data_abort_handler(void) {
    kprintf("DATA ABORT HANDLER\n");
    while(1);
}
void __attribute__ ((interrupt ("UNDEF"))) undefined_instruction_handler(void) {
    kprintf("UNDEFINED INSTRUCTION HANDLER\n");
    while(1);
}
void __attribute__ ((interrupt ("SWI"))) software_interrupt_handler(void) {
    kprintf("SWI HANDLER\n");
    while(1);
}
void __attribute__ ((interrupt ("FIQ"))) fast_irq_handler(void) {
    kprintf("FIQ HANDLER\n");
    while(1);
}
