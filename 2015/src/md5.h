// MD5 (RFC 1321), used by the puzzles that mine hashes.
#ifndef MD5_H
#define MD5_H

#include <stddef.h>
#include <stdint.h>

void md5(const void *data, size_t length, uint8_t digest[16]);

#endif
