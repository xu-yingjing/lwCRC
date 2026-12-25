#ifndef LWCRC_H
#define LWCRC_H

#include <stdint.h>
#include <stddef.h>

uint32_t lwcrc_crc32_update(uint32_t crc, const void *data, size_t length);

#endif
