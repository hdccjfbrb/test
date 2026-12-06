/**
 ******************************************************************************
 * @file    Core/Inc/libc_shim.h
 * @brief   Minimal freestanding C library.
 *
 * The firmware is linked with -nostdlib / freestanding: no newlib, no libm.
 * LVGL needs a handful of <string.h>, <stdlib.h> and <math.h> functions, this
 * header and libc_shim.c provide them.
 ******************************************************************************
 */

#ifndef LIBC_SHIM_H
#define LIBC_SHIM_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>

/* ---------------- string.h --------------------------------------------- */
void  *memset(void *s, int c, size_t n);
void  *memcpy(void *dst, const void *src, size_t n);
void  *memmove(void *dst, const void *src, size_t n);
int    memcmp(const void *a, const void *b, size_t n);
size_t strlen(const char *s);
char  *strcpy(char *dst, const char *src);
char  *strncpy(char *dst, const char *src, size_t n);
int    strcmp(const char *a, const char *b);
int    strncmp(const char *a, const char *b, size_t n);
char  *strchr(const char *s, int c);
char  *strrchr(const char *s, int c);

/* ---------------- stdlib.h --------------------------------------------- */
#ifndef HEAP_DISABLED
void  *malloc(size_t size);
void   free(void *ptr);
void  *calloc(size_t num, size_t size);
void  *realloc(void *ptr, size_t size);
#endif
int    abs(int v);
long   labs(long v);

/* ---------------- stdio.h (minimal) ------------------------------------ */
/* Everything prints into one shared RAM ring buffer (see console.c); the
 * DemoMonitor screen shows this buffer as the "console". */
void   shim_putchar(char c);
void   shim_puts(const char *s);
int    snprintf(char *dst, size_t n, const char *fmt, ...);
int    sprintf(char *dst, const char *fmt, ...);
int    vsnprintf(char *dst, size_t n, const char *fmt, va_list ap);

/* ---------------- math.h ----------------------------------------------- */
double sqrt(double x);
float  sqrtf(float x);
float  fabsf(float x);
double fabs(double x);
int    abs(int v);

#ifdef __cplusplus
}
#endif

#endif /* LIBC_SHIM_H */
