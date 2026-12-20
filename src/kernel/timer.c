#include <kernel/timer.h>
#include <kernel/interrupts.h>
#include <kernel/kerio.h>

static timer_registers_t *timer_regs;

// runs on the kernel stack, via irq_handler dispatch, IRQs re-enabled
static void timer_irq_handler(void)
{
	LOG("Timer interrupt recieved");
}

static void timer_irq_clearer(void)
{
	// writing 1 to a *_matched bit clears the match flag, without this
	// the IRQ would re-fire instantly, forever
	timer_regs->control.timer1_matched = 1;
}

void timer_init(void)
{
	LOG("Initializing system timer");
	timer_regs = (timer_registers_t *)SYSTEM_TIMER_BASE;
	register_irq_handler(SYSTEM_TIMER_1, timer_irq_handler,
			     timer_irq_clearer);
	LOG("Timer IRQ handler registered");
}

// timer1 fires when counter_low reaches timer1 (1 tick = 1 usec)
void timer_set(uint32_t usecs)
{
	timer_regs->timer1 = timer_regs->counter_low + usecs;
}

__attribute__((optimize(0))) void udelay(uint32_t usecs)
{
	volatile uint32_t curr = timer_regs->counter_low;
	volatile uint32_t x = timer_regs->counter_low - curr;
	while (x < usecs) {
		x = timer_regs->counter_low - curr;
	}
}
