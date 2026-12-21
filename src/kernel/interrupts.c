#include <kernel/interrupts.h>
#include <kernel/kerio.h>
#include <stdint.h>

extern void move_exception_vector(void);

static interrupt_registers_t *interrupt_regs;
static interrupt_handler_f handlers[NUM_IRQS];
static interrupt_clearer_f clearers[NUM_IRQS];

static int reset_count;

void register_irq_handler(irq_number_t irq_num, interrupt_handler_f handler,
			  interrupt_clearer_f clearer)
{
	uint32_t irq_pos;
	if (IRQ_IS_BASIC(irq_num)) {
		irq_pos = irq_num - 64;
		handlers[irq_num] = handler;
		clearers[irq_num] = clearer;
		interrupt_regs->irq_basic_enable |= (1 << irq_pos);
	} else if (IRQ_IS_GPU2(irq_num)) {
		irq_pos = irq_num - 32;
		handlers[irq_num] = handler;
		clearers[irq_num] = clearer;
		interrupt_regs->irq_gpu_enable2 |= (1 << irq_pos);
	} else if (IRQ_IS_GPU1(irq_num)) {
		irq_pos = irq_num;
		handlers[irq_num] = handler;
		clearers[irq_num] = clearer;
		interrupt_regs->irq_gpu_enable1 |= (1 << irq_pos);
	}
}

void unregister_irq_handler(irq_number_t irq_num)
{
	if (IRQ_IS_BASIC(irq_num)) {
		handlers[irq_num] = 0;
		clearers[irq_num] = 0;
		interrupt_regs->irq_basic_disable |= (1 << (irq_num - 64));
	} else if (IRQ_IS_GPU2(irq_num)) {
		handlers[irq_num] = 0;
		clearers[irq_num] = 0;
		interrupt_regs->irq_gpu_disable2 |= (1 << (irq_num - 32));
	} else if (IRQ_IS_GPU1(irq_num)) {
		handlers[irq_num] = 0;
		clearers[irq_num] = 0;
		interrupt_regs->irq_gpu_disable1 |= (1 << irq_num);
	}
}

void interrupts_init(void)
{
	LOG("Initializing interrupt handling");
	// map the interrupt controller (0x3F00B200)
	interrupt_regs = (interrupt_registers_t *)INTERRUPTS_PENDING;

	// zero out handler registry
	for (int i = 0; i < NUM_IRQS; i++) {
		handlers[i] = 0;
		clearers[i] = 0;
	}

	// disable every IRQ source. we enable them one by one as handlers
	// get registered, so nothing we didn't register can interrupt us
	interrupt_regs->irq_basic_disable = 0xffffffff;
	interrupt_regs->irq_gpu_disable1 = 0xffffffff;
	interrupt_regs->irq_gpu_disable2 = 0xffffffff;

	// copy vector table to address 0x0
	move_exception_vector();
	LOG("Exception vector table registered");

	// unmask IRQs in the CPSR (the CPU boots with them masked!)
	ENABLE_INTERRUPTS();
	LOG("CPU interrupts enabled");
}

// called by irq_handler_asm_wrapper in interrupt_vector.S
void irq_handler(void)
{
	for (int j = 0; j < NUM_IRQS; j++) {
		// if the interrupt is pending and there is a handler, run it
		if (IRQ_IS_PENDING(interrupt_regs, j) && (handlers[j] != 0)) {
			// 2 lines removed because i have not implemented nesting in irq_handler_asm_wrapper, asm too confusing for now
			// https://support.arm.com/documentation/den0013/0400/Interrupt-Handling/Assigning-interrupts/Nested-interrupt-handling
			// ENABLE_INTERRUPTS();
			// DISABLE_INTERRUPTS();

			clearers[j](); // clear the source FIRST (or it stays pending)
			handlers[j]();
			return; // one IRQ per invocation; leftovers re-enter us
		}
	}
}

void __attribute__((interrupt("ABORT"))) reset_handler(void)
{
	reset_count++;

	LOG("RESET HANDLER\r");

	LOG("RESET ENTRY: %d\r\n", reset_count);

	uint32_t cpsr;
	uint32_t sctlr;
	uint32_t actlr;

	__asm__ volatile("MRS %0, CPSR" : "=r"(cpsr));
	__asm__ volatile("MRC p15, 0, %0, c1, c0, 0" : "=r"(sctlr));
	__asm__ volatile("MRC p15, 0, %0, c1, c0, 1" : "=r"(actlr));

	LOG("RESET HANDLER\r");
	LOG("CPSR:  %x\r\n", cpsr);
	LOG("SCTLR: %x\r\n", sctlr);
	LOG("ACTLR: %x\r\n", actlr);

	while (1)
		;
}

void __attribute__((interrupt("ABORT"))) prefetch_abort_handler(void)
{
	LOG("PREFETCH ABORT HANDLER\r");
	while (1)
		;
}
void __attribute__((interrupt("ABORT"))) data_abort_handler(void)
{
	uint32_t dfsr;
	char *abort_type;

	__asm__ volatile("MRC p15, 0, %0, c5, c0, 0" : "=r"(dfsr));

	uint32_t fs = ((dfsr >> 6) & 0x10) | (dfsr & 0x0F);

	switch (fs) {
	case DFSR_ALIGNMENT_FAULT:
		abort_type = "DFSR_ALIGNMENT_FAULT\0";
		break;
	default:
		abort_type = "UNKNOWN\0";
	}

	LOG("DATA ABORT HANDLER:\n"
	    "\tABORT TYPE: %s\n"
	    "\tDFSR: 0x%x\n"
	    "\tFS: 0x%x\r\n",
	    abort_type, dfsr, fs);
	while (1)
		;
}
void __attribute__((interrupt("UNDEF"))) undefined_instruction_handler(void)
{
	LOG("UNDEFINED INSTRUCTION HANDLER\r");
	while (1)
		;
}
void __attribute__((interrupt("SWI"))) software_interrupt_handler(void)
{
	LOG("SWI HANDLER\r");
	while (1)
		;
}
void __attribute__((interrupt("FIQ"))) fast_irq_handler(void)
{
	LOG("FIQ HANDLER\r");
	while (1)
		;
}
