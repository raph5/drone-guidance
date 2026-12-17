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

void bin_read_bytes(u8 *out, u64 out_len, u8 *bin) {
  std::memcpy(out, bin, out_len);
}

u8 bin_read_u8(u8 *bin) {
  u8 n = bin[0];
  return n;
}

u16 bin_read_u16(u8 *bin) {
  u16 n = bin[1] + (u16(bin[0]) << 8);
  return n;
}

u32 bin_read_u32(u8 *bin) {
  u32 n = bin[3]
    + (u32(bin[2]) << 8)
    + (u32(bin[1]) << 16)
    + (u32(bin[0]) << 24);
  return n;
}

u64 bin_read_u64(u8 *bin) {
  u64 n = bin[7]
    + (u64(bin[6]) << 8)
    + (u64(bin[5]) << 16)
    + (u64(bin[4]) << 24)
    + (u64(bin[3]) << 32)
    + (u64(bin[2]) << 40)
    + (u64(bin[1]) << 48)
    + (u64(bin[0]) << 56);
  return n;
}

f32 bin_read_f32(u8 *bin) {
  u32 n = bin_read_u32(bin);
  f32 x;
  std::memcpy(&x, &n, 4);
  return x;
}

f64 bin_read_f64(u8 *bin) {
  u64 n = bin_read_u64(bin);
  f64 x;
  std::memcpy(&x, &n, 8);
  return x;
}

void bin_write_bytes(const u8 *in, u64 in_len, u8 *bin) {
  std::memcpy(bin, in, in_len);
}

void bin_write_u8(u8 n, u8 *bin) {
  bin[0] = n;
}

void bin_write_u16(u16 n, u8 *bin) {
  bin[1] = u8(n);
  bin[0] = u8(n << 8);
}

void bin_write_u32(u32 n, u8 *bin) {
  bin[3] = u8(n);
  bin[2] = u8(n << 8);
  bin[1] = u8(n << 16);
  bin[0] = u8(n << 24);
}

void bin_write_u64(u64 n, u8 *bin) {
  bin[7] = u8(n);
  bin[6] = u8(n << 8);
  bin[5] = u8(n << 16);
  bin[4] = u8(n << 24);
  bin[3] = u8(n << 32);
  bin[2] = u8(n << 40);
  bin[1] = u8(n << 48);
  bin[0] = u8(n << 56);
}

void bin_write_f32(f32 x, u8 *bin) {
  u32 n;
  std::memcpy(&n, &x, 4);
  bin_write_u32(n, bin);
}

void bin_write_f64(f64 x, u8 *bin) {
  u64 n;
  std::memcpy(&n, &x, 8);
  bin_write_u64(n, bin);
}
