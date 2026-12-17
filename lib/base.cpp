#include "lib/base.hpp"

#include <cstdlib>
#include <iostream>

/******************************************************************************/
/* Panic and assert                                                           */
/******************************************************************************/

void panic(const std::string &msg, const char *file, int line, const char *func) {
  std::cerr << "PANIC: file " << file << ", line " << line << ", func " << func
            << std::endl
            << msg << std::endl;
  BREAKPOINT();
  std::abort();
}

void assert(bool test, const char *file, int line, const char *func) {
  if (!test) {
    std::cerr << "ASSERTION FAILED: file " << file << ", line " << line
              << ", func " << func << std::endl;
    BREAKPOINT();
    std::abort();
  }
}

/******************************************************************************/
/* Binary store and load                                                      */
/******************************************************************************/

void bin_read_bytes(u8 *out, u64 out_len, u8 *&bin, u64 &bin_len, bool &success) {
  if (bin_len < out_len) { success = false; return; }
  std::memcpy(out, bin, out_len);
  bin += out_len;
  bin_len -= out_len;
  success = true;
}

// Little endian
u8 bin_read_little_u8(u8 *&bin, u64 &bin_len, bool &success) {
  if (bin_len < 1) { success = false; return 0; }
  u8 n = bin[0];
  bin += 1;
  bin_len -= 1;
  success = true;
  return n;
}
u16 bin_read_little_u16(u8 *&bin, u64 &bin_len, bool &success) {
  if (bin_len < 2) { success = false; return 0; }
  u16 n = bin[0] + (u16(bin[1]) << 8);
  bin += 2;
  bin_len -= 2;
  success = true;
  return n;
}
u32 bin_read_little_u32(u8 *&bin, u64 &bin_len, bool &success) {
  if (bin_len < 4) { success = false; return 0; }
  u32 n = bin[0]
    + (u32(bin[1]) << 8)
    + (u32(bin[2]) << 16)
    + (u32(bin[3]) << 24);
  bin += 4;
  bin_len -= 4;
  success = true;
  return n;
}
u64 bin_read_little_u64(u8 *&bin, u64 &bin_len, bool &success) {
  if (bin_len < 8) { success = false; return 0; }
  u64 n = bin[0]
    + (u64(bin[1]) << 8)
    + (u64(bin[2]) << 16)
    + (u64(bin[3]) << 24)
    + (u64(bin[4]) << 32)
    + (u64(bin[5]) << 40)
    + (u64(bin[6]) << 48)
    + (u64(bin[7]) << 56);
  bin += 8;
  bin_len -= 8;
  success = true;
  return n;
}

// Big endian
u8 bin_read_big_u8(u8 *&bin, u64 &bin_len, bool &success) {
  if (bin_len < 1) { success = false; return 0; }
  u8 n = bin[0];
  bin += 1;
  bin_len -= 1;
  success = true;
  return n;
}
u16 bin_read_big_u16(u8 *&bin, u64 &bin_len, bool &success) {
  if (bin_len < 2) { success = false; return 0; }
  u16 n = bin[1] + (u16(bin[0]) << 8);
  bin += 2;
  bin_len -= 2;
  success = true;
  return n;
}
u32 bin_read_big_u32(u8 *&bin, u64 &bin_len, bool &success) {
  if (bin_len < 4) { success = false; return 0; }
  u32 n = bin[3]
    + (u32(bin[2]) << 8)
    + (u32(bin[1]) << 16)
    + (u32(bin[0]) << 24);
  bin += 4;
  bin_len -= 4;
  success = true;
  return n;
}
u64 bin_read_big_u64(u8 *&bin, u64 &bin_len, bool &success) {
  if (bin_len < 8) { success = false; return 0; }
  u64 n = bin[7]
    + (u64(bin[6]) << 8)
    + (u64(bin[5]) << 16)
    + (u64(bin[4]) << 24)
    + (u64(bin[3]) << 32)
    + (u64(bin[2]) << 40)
    + (u64(bin[1]) << 48)
    + (u64(bin[0]) << 56);
  bin += 8;
  bin_len -= 8;
  success = true;
  return n;
}

bool bin_write_bytes(const u8 *in, u64 in_len, u8 *&bin, u64 &bin_len) {
  if (bin_len < in_len) { return false; }
  std::memcpy(bin, in, in_len);
  bin += in_len;
  bin_len -= in_len;
  return true;
}

// Little endian
bool bin_write_little_u8(u8 *&bin, u64 &bin_len, u8 n) {
  if (bin_len < 1) { return false; }
  bin[0] = n;
  bin += 1;
  bin_len -= 1;
  return true;
}
bool bin_write_little_u16(u8 *&bin, u64 &bin_len, u16 n) {
  if (bin_len < 2) { return false; }
  bin[0] = u8(n);
  bin[1] = u8(n << 8);
  bin += 2;
  bin_len -= 2;
  return true;
}
bool bin_write_little_u32(u8 *&bin, u64 &bin_len, u32 n) {
  if (bin_len < 4) { return false; }
  bin[0] = u8(n);
  bin[1] = u8(n << 8);
  bin[2] = u8(n << 16);
  bin[3] = u8(n << 24);
  bin += 4;
  bin_len -= 4;
  return true;
}
bool bin_write_little_u64(u8 *&bin, u64 &bin_len, u64 n) {
  if (bin_len < 8) { return false; }
  bin[0] = u8(n);
  bin[1] = u8(n << 8);
  bin[2] = u8(n << 16);
  bin[3] = u8(n << 24);
  bin[4] = u8(n << 32);
  bin[5] = u8(n << 40);
  bin[6] = u8(n << 48);
  bin[7] = u8(n << 56);
  bin += 8;
  bin_len -= 8;
  return true;
}

// Big endian
bool bin_write_big_u8(u8 *&bin, u64 &bin_len, u8 n) {
  if (bin_len < 1) { return false; }
  bin[0] = n;
  bin += 1;
  bin_len -= 1;
  return true;
}
bool bin_write_big_u16(u8 *&bin, u64 &bin_len, u16 n) {
  if (bin_len < 2) { return false; }
  bin[1] = u8(n);
  bin[0] = u8(n << 8);
  bin += 2;
  bin_len -= 2;
  return true;
}
bool bin_write_big_u32(u8 *&bin, u64 &bin_len, u32 n) {
  if (bin_len < 4) { return false; }
  bin[3] = u8(n);
  bin[2] = u8(n << 8);
  bin[1] = u8(n << 16);
  bin[0] = u8(n << 24);
  bin += 4;
  bin_len -= 4;
  return true;
}
bool bin_write_big_u64(u8 *&bin, u64 &bin_len, u64 n) {
  if (bin_len < 8) { return false; }
  bin[7] = u8(n);
  bin[6] = u8(n << 8);
  bin[5] = u8(n << 16);
  bin[4] = u8(n << 24);
  bin[3] = u8(n << 32);
  bin[2] = u8(n << 40);
  bin[1] = u8(n << 48);
  bin[0] = u8(n << 56);
  bin += 8;
  bin_len -= 8;
  return true;
}
