/* GCC/newlib only. Keil continues to use its own C library and fputc. */
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/stat.h>
#include "stm32f4xx.h"
extern char _heap_start, _heap_end;
void *_sbrk(ptrdiff_t increment) {
    static char *end;
    if (!end) end = &_heap_start;
    if (increment < 0 || (uintptr_t)increment > (uintptr_t)&_heap_end - (uintptr_t)end) {
        errno = ENOMEM;
        return (void *)-1;
    }
    char *previous = end;
    end += increment;
    return previous;
}
int _write(int fd, const char *data, int length) {
    if (fd != 1 && fd != 2) { errno = EBADF; return -1; }
    /* Do not block forever if the application has not initialized USART6. */
    if (!(RCC->APB2ENR & RCC_APB2ENR_USART6EN) ||
        !(USART6->CR1 & USART_CR1_UE) || !(USART6->CR1 & USART_CR1_TE)) {
        errno = EIO; return -1;
    }
    for (int i = 0; i < length; ++i) fputc(data[i], stdout);
    return length;
}
int _read(int fd, char *data, int length) { (void)fd; (void)data; (void)length; errno = ENOSYS; return -1; }
int _close(int fd) { (void)fd; errno = EBADF; return -1; }
int _fstat(int fd, struct stat *st) { if (fd < 0 || fd > 2) { errno = EBADF; return -1; } st->st_mode = S_IFCHR; return 0; }
int _isatty(int fd) { return fd >= 0 && fd <= 2; }
int _lseek(int fd, int offset, int whence) { (void)fd; (void)offset; (void)whence; errno = ESPIPE; return -1; }
int _getpid(void) { return 1; }
int _kill(int pid, int sig) { (void)pid; (void)sig; errno = EINVAL; return -1; }
void _exit(int status) { (void)status; for (;;) __asm volatile ("wfi"); }
void _init(void) {}
void _fini(void) {}
