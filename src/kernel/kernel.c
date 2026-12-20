#include "kerio.h"
#include <kernel/uart.h>
#include <kernel/pmm.h>
#include <kernel/interrupts.h>
#include <kernel/timer.h>
#include <kernel/mailbox.h>

void kernel_main(uint32_t r0, uint32_t r1, uint32_t atags)
{
	(void)r0;
	(void)r1;
	(void)atags;

	uart_init();
	uart_puts("Hello, kernel World!\r\n");

	pmm_init();

	interrupts_init();
	timer_init();

	LOG("Kernel initialization complete");

	while (1) {
		uart_putc(uart_getc());
		uart_putc('\n');
	}
}
