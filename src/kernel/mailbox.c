#include <stdint.h>
#include <kernel/kerio.h>
#include <kernel/peripheral.h>

typedef struct {
	uint32_t read;
	uint32_t res[5];
	uint32_t status;
	uint32_t config;
	uint32_t write;
} mailbox_regs;

mailbox_regs *mbx()
{
	return (mailbox_regs *)(PERIPHERAL_BASE + MAILBOX_OFFSET);
}

void mailbox_init(void)
{
	mailbox_regs *regs = mbx();
	kprintf("read: %x, res[0]: %x, res[1]: %x, res[2]: %x, res[3]: %x, res[4]: %x, status: %x, config: %x, write: %x\n",
		regs->read, regs->res[0], regs->res[1], regs->res[2],
		regs->res[3], regs->res[4], regs->status, regs->config,
		regs->write);
}
