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

        // mailbox_init();

	uint32_t arm_clock_rate = mailbox_clock_rate(RPI_FIRMWARE_CLOCK_ARM);
	uint32_t emmc_clock_rate = mailbox_clock_rate(RPI_FIRMWARE_CLOCK_EMMC);
	uint32_t core_clock_rate = mailbox_clock_rate(RPI_FIRMWARE_CLOCK_CORE);
	uint32_t uart_clock_rate = mailbox_clock_rate(RPI_FIRMWARE_CLOCK_UART);

	LOG("Clock Rates:\n"
	    "  ARM:  %d MHz\n"
	    "  EMMC: %d MHz\n"
	    "  CORE: %d MHz\n"
	    "  UART: %d MHz",
	    (int)(arm_clock_rate / 1000000), (int)(emmc_clock_rate / 1000000),
	    (int)(core_clock_rate / 1000000), (int)(uart_clock_rate / 1000000));

        // LOG("mailbox ready");

	LOG("Kernel initialization complete");

	while (1) {
		uart_putc(uart_getc());
		uart_putc('\n');
	}
}
