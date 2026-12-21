#include <kernel/kerio.h>
#include <kernel/framebuffer.h>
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

	uint32_t uart_clock_rate = mailbox_clock_rate(RPI_FIRMWARE_CLOCK_UART);
	uart_init(uart_clock_rate);

	uart_puts("Hello, kernel World!\r\n");

	pmm_init();

	interrupts_init();
	timer_init();

	init_framebuffer(SCREEN_WIDTH, SCREEN_HEIGHT, BPP);
        video_demo();

	LOG("Kernel initialization complete");

	while (1) {
		uart_putc(uart_getc());
		uart_putc('\n');
	}
}
