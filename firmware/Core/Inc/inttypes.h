/* freestanding shim: <inttypes.h> is not provided by the toolchain.
 * uintptr_t / int32_t & co. come from <stdint.h>. */
#ifndef SHIM_INTTYPES_H
#define SHIM_INTTYPES_H

#include <stdint.h>

#ifndef PRIu32
#define PRIu32 "u"
#endif

#endif /* SHIM_INTTYPES_H */
