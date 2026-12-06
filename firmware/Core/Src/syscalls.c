/**
 ******************************************************************************
 * @file    Core/Src/syscalls.c
 * @brief   Freestanding runtime: no libc, no OS.
 *
 *  - the heap of this project is the LVGL built-in allocator plus the tiny
 *    allocator in libc_shim.c, so the newlib syscalls below are only present
 *    to satisfy the linker if the project is built with a full GCC/newlib
 *    toolchain (TOOLCHAIN=arm).
 ******************************************************************************
 */

#include <stddef.h>
#include "main.h"

/* provided by the startup file / linker script */
extern uint8_t g_heap_start;
extern uint8_t g_heap_end;

/* newlib _sbrk (weak users only) */
void *_sbrk(ptrdiff_t incr)
{
  static uint8_t *heap_ptr = NULL;
  uint8_t *prev;

  if (heap_ptr == NULL) {
    heap_ptr = &g_heap_start;
  }
  prev = heap_ptr;
  if (heap_ptr + incr > &g_heap_end) {
    return (void *)-1;
  }
  heap_ptr += incr;
  return prev;
}

void _exit(int status)
{
  (void)status;
  for (;;) {
    __NOP();
  }
}

int _write(int file, char *ptr, int len)
{
  (void)file;
  (void)ptr;
  return len; /* no console; the UART is not wired on this board */
}

int _read(int file, char *ptr, int len)
{
  (void)file;
  (void)ptr;
  (void)len;
  return 0;
}

int _close(int file)
{
  (void)file;
  return -1;
}

int _fstat(int file, void *st)
{
  (void)file;
  (void)st;
  return 0;
}

int _isatty(int file)
{
  (void)file;
  return 1;
}

int _lseek(int file, int ptr, int dir)
{
  (void)file;
  (void)ptr;
  (void)dir;
  return 0;
}

void _kill(int pid, int sig)
{
  (void)pid;
  (void)sig;
}

int _getpid(void)
{
  return 1;
}
