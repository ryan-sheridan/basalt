#ifndef KERIO_H

void kprintf(const char *fmt, ...);

#define LOG(fmt, ...) \
	kprintf("[%s:%d] " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)

#endif // !KERIO_H
