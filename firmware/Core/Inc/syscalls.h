/**
 ******************************************************************************
 * @file    Core/Inc/syscalls.h
 * @brief   Freestanding runtime helpers (no libc is linked).
 ******************************************************************************
 */

#ifndef SYSCALLS_H
#define SYSCALLS_H

#ifdef __cplusplus
extern "C" {
#endif

/* optional newlib syscalls (only used with a GCC/newlib toolchain) */
void  *_sbrk(ptrdiff_t incr);
int    _write(int file, char *ptr, int len);
int    _read(int file, char *ptr, int len);
int    _close(int file);
int    _fstat(int file, void *st);
int    _isatty(int file);
int    _lseek(int file, int ptr, int dir);
void   _exit(int status);
void   _kill(int pid, int sig);
int    _getpid(void);

#ifdef __cplusplus
}
#endif

#endif /* SYSCALLS_H */
