/**
 ******************************************************************************
 * @file    Core/Src/libc_shim.c
 * @brief   Minimal freestanding C library (string, malloc, printf subset).
 *
 * Only what LVGL and the application need. The heap is a simple first-fit
 * allocator on top of a static pool in AXI SRAM (no cache maintenance: the
 * region is not cached).
 ******************************************************************************
 */

#include "libc_shim.h"

/* -------------------------------------------------------------------------- */
/* string.h                                                                   */
/* -------------------------------------------------------------------------- */

void *memset(void *s, int c, size_t n)
{
  uint8_t *p = (uint8_t *)s;
  while (n--) {
    *p++ = (uint8_t)c;
  }
  return s;
}

void *memcpy(void *dst, const void *src, size_t n)
{
  uint8_t *d = (uint8_t *)dst;
  const uint8_t *s = (const uint8_t *)src;
  while (n--) {
    *d++ = *s++;
  }
  return dst;
}

void *memmove(void *dst, const void *src, size_t n)
{
  uint8_t *d = (uint8_t *)dst;
  const uint8_t *s = (const uint8_t *)src;
  if (d < s) {
    while (n--) *d++ = *s++;
  } else {
    d += n;
    s += n;
    while (n--) *--d = *--s;
  }
  return dst;
}

int memcmp(const void *a, const void *b, size_t n)
{
  const uint8_t *pa = (const uint8_t *)a;
  const uint8_t *pb = (const uint8_t *)b;
  while (n--) {
    if (*pa != *pb) return (int)*pa - (int)*pb;
    pa++;
    pb++;
  }
  return 0;
}

size_t strlen(const char *s)
{
  const char *p = s;
  while (*p) p++;
  return (size_t)(p - s);
}

char *strcpy(char *dst, const char *src)
{
  char *d = dst;
  while ((*d++ = *src++) != '\0') {
  }
  return dst;
}

char *strncpy(char *dst, const char *src, size_t n)
{
  char *d = dst;
  while (n && *src) {
    *d++ = *src++;
    n--;
  }
  while (n--) *d++ = '\0';
  return dst;
}

int strcmp(const char *a, const char *b)
{
  while (*a && (*a == *b)) {
    a++;
    b++;
  }
  return (int)(uint8_t)*a - (int)(uint8_t)*b;
}

int strncmp(const char *a, const char *b, size_t n)
{
  while (n && *a && (*a == *b)) {
    a++;
    b++;
    n--;
  }
  if (n == 0) return 0;
  return (int)(uint8_t)*a - (int)(uint8_t)*b;
}

char *strchr(const char *s, int c)
{
  while (*s) {
    if (*s == (char)c) return (char *)s;
    s++;
  }
  return (c == 0) ? (char *)s : NULL;
}

char *strrchr(const char *s, int c)
{
  const char *last = NULL;
  do {
    if (*s == (char)c) last = s;
  } while (*s++);
  return (char *)last;
}

/* -------------------------------------------------------------------------- */
/* stdlib.h - tiny first-fit heap                                             */
/* -------------------------------------------------------------------------- */

#ifndef HEAP_DISABLED
#define HEAP_SIZE (32U * 1024U)
#define ALIGN_UP(x) (((x) + 7U) & ~7U)

typedef struct block {
  size_t         size;   /* payload size in bytes          */
  int            free;   /* 1 = free                      */
  struct block  *next;
} block_t;

static uint8_t  s_heap[HEAP_SIZE] __attribute__((aligned(8)));
static block_t *s_head;
static int      s_heap_ready;

static void heap_init(void)
{
  s_head = (block_t *)s_heap;
  s_head->size = HEAP_SIZE - sizeof(block_t);
  s_head->free = 1;
  s_head->next = NULL;
  s_heap_ready = 1;
}

void *malloc(size_t size)
{
  if (!s_heap_ready) heap_init();
  if (size == 0U) return NULL;

  size = ALIGN_UP(size);
  for (block_t *b = s_head; b; b = b->next) {
    if (b->free && b->size >= size) {
      if (b->size >= size + sizeof(block_t) + 8U) {
        block_t *nb = (block_t *)((uint8_t *)b + sizeof(block_t) + size);
        nb->size = b->size - size - sizeof(block_t);
        nb->free = 1;
        nb->next = b->next;
        b->next  = nb;
        b->size  = size;
      }
      b->free = 0;
      return (uint8_t *)b + sizeof(block_t);
    }
  }
  return NULL;
}

void free(void *ptr)
{
  if (ptr == NULL) return;
  block_t *b = (block_t *)((uint8_t *)ptr - sizeof(block_t));
  b->free = 1;

  /* merge with the next block */
  if (b->next && b->next->free) {
    b->size += sizeof(block_t) + b->next->size;
    b->next  = b->next->next;
  }
}

void *calloc(size_t num, size_t size)
{
  size_t total = num * size;
  void *p = malloc(total);
  if (p) memset(p, 0, total);
  return p;
}

void *realloc(void *ptr, size_t size)
{
  if (ptr == NULL) return malloc(size);
  block_t *b = (block_t *)((uint8_t *)ptr - sizeof(block_t));
  if (b->size >= size) return ptr;
  void *np = malloc(size);
  if (np) {
    memcpy(np, ptr, b->size);
    free(ptr);
  }
  return np;
}
#endif /* HEAP_DISABLED */

int abs(int v)
{
  return (v < 0) ? -v : v;
}

long labs(long v)
{
  return (v < 0) ? -v : v;
}

/* -------------------------------------------------------------------------- */
/* math.h - only what LVGL references                                         */
/* -------------------------------------------------------------------------- */

float fabsf(float x)
{
  union { float f; uint32_t u; } v;
  v.f = x;
  v.u &= 0x7FFFFFFFU;
  return v.f;
}

double fabs(double x)
{
  return (double)fabsf((float)x);
}

float sqrtf(float x)
{
  if (x <= 0.0f) return 0.0f;
  float r = x;
  for (int i = 0; i < 20; i++) {
    r = 0.5f * (r + x / r);
  }
  return r;
}

double sqrt(double x)
{
  return (double)sqrtf((float)x);
}
