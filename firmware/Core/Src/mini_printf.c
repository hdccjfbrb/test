/**
 ******************************************************************************
 * @file    Core/Src/mini_printf.c
 * @brief   Minimal vsnprintf used by LVGL (LV_USE_STDLIB_SPRINTF builtin
 *          fallback) and the application:  %d %i %u %x %X %o %c %s %p %%
 *          with the 'l' / 'll' / 'z' length modifiers, width and zero/space
 *          padding. No floating point.
 ******************************************************************************
 */

#include "libc_shim.h"

typedef struct {
  char  *dst;
  size_t cap;
  size_t len;
  int    overflow;
} out_t;

static void out_char(out_t *o, char c)
{
  if (o->dst && (o->len + 1U < o->cap)) {
    o->dst[o->len] = c;
  } else {
    o->overflow = 1;
  }
  o->len++;
}

static void out_uint(out_t *o, unsigned long long v, unsigned base, int upper)
{
  char buf[24];
  int  n = 0;
  const char *digits = upper ? "0123456789ABCDEF" : "0123456789abcdef";

  if (v == 0ULL) {
    buf[n++] = '0';
  }
  while (v > 0ULL) {
    buf[n++] = digits[v % base];
    v /= base;
  }
  while (n > 0) {
    out_char(o, buf[--n]);
  }
}

static void out_padded(out_t *o, const char *s, int width, int zero)
{
  int len = (int)strlen(s);
  if (!zero) {
    for (int i = len; i < width; i++) out_char(o, ' ');
  }
  for (int i = 0; i < len; i++) out_char(o, s[i]);
}

int vsnprintf(char *dst, size_t n, const char *fmt, va_list ap)
{
  out_t o = { dst, n, 0, 0 };

  while (*fmt) {
    if (*fmt != '%') {
      out_char(&o, *fmt++);
      continue;
    }
    fmt++;

    int zero = 0, width = 0, left = 0;
    if (*fmt == '0') {
      zero = 1;
      fmt++;
    }
    if (*fmt == '-') {
      left = 1;
      fmt++;
    }
    while (*fmt >= '0' && *fmt <= '9') {
      width = width * 10 + (*fmt - '0');
      fmt++;
    }
    (void)left;

    int is_long = 0;
    while (*fmt == 'l' || *fmt == 'z' || *fmt == 'h') {
      if (*fmt == 'l') is_long++;
      fmt++;
    }

    switch (*fmt) {
      case 'd':
      case 'i': {
        long long v = is_long ? va_arg(ap, long long) : (long long)va_arg(ap, int);
        char tmp[24];
        int  neg = 0, k = 0;
        unsigned long long u = (unsigned long long)v;
        if (v < 0) {
          neg = 1;
          u = (unsigned long long)(-v);
        }
        if (u == 0ULL) tmp[k++] = '0';
        while (u > 0ULL) {
          tmp[k++] = (char)('0' + (u % 10ULL));
          u /= 10ULL;
        }
        char s[26];
        int  si = 0;
        if (neg) s[si++] = '-';
        while (k > 0) s[si++] = tmp[--k];
        s[si] = '\0';
        out_padded(&o, s, width, zero);
        break;
      }
      case 'u':
      case 'x':
      case 'X':
      case 'o': {
        unsigned long long v = is_long ? va_arg(ap, unsigned long long)
                                       : (unsigned long long)va_arg(ap, unsigned int);
        char s[26];
        char *p = s;
        unsigned base = (*fmt == 'o') ? 8U : ((*fmt == 'u') ? 10U : 16U);
        int upper = (*fmt == 'X');

        /* render into a temporary via out_uint on an unbounded buffer */
        char rev[24];
        int  k = 0;
        const char *digits = upper ? "0123456789ABCDEF" : "0123456789abcdef";
        if (v == 0ULL) rev[k++] = '0';
        while (v > 0ULL) {
          rev[k++] = digits[v % base];
          v /= base;
        }
        while (k > 0) *p++ = rev[--k];
        *p = '\0';
        out_padded(&o, s, width, zero);
        break;
      }
      case 'c': {
        char c = (char)va_arg(ap, int);
        out_char(&o, c);
        break;
      }
      case 's': {
        const char *s = va_arg(ap, const char *);
        out_padded(&o, s ? s : "(null)", width, 0);
        break;
      }
      case 'p': {
        void *p = va_arg(ap, void *);
        out_char(&o, '0');
        out_char(&o, 'x');
        out_uint(&o, (unsigned long long)(uintptr_t)p, 16U, 0);
        break;
      }
      case '%':
        out_char(&o, '%');
        break;
      case '\0':
        goto done;
      default:
        out_char(&o, '%');
        out_char(&o, *fmt);
        break;
    }
    fmt++;
  }

done:
  if (dst && n > 0U) {
    size_t end = (o.len < n) ? o.len : (n - 1U);
    dst[end] = '\0';
  }
  return (int)o.len;
}

int snprintf(char *dst, size_t n, const char *fmt, ...)
{
  va_list ap;
  va_start(ap, fmt);
  int r = vsnprintf(dst, n, fmt, ap);
  va_end(ap);
  return r;
}

int sprintf(char *dst, const char *fmt, ...)
{
  va_list ap;
  va_start(ap, fmt);
  int r = vsnprintf(dst, (size_t)-1, fmt, ap);
  va_end(ap);
  return r;
}
