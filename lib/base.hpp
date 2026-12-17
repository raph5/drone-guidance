#pragma once

#include <cstdint>
#include <cstring>
#include <string>

/******************************************************************************/
/* Types                                                                      */
/******************************************************************************/

using u64 = std::uint64_t;
using u32 = std::uint32_t;
using u16 = std::uint16_t;
using u8  = std::uint8_t;

using i64 = std::int64_t;
using i32 = std::int32_t;
using i16 = std::int16_t;
using i8  = std::int8_t;

using f32 = float;
using f64 = double;

/******************************************************************************/
/* Debug                                                                      */
/******************************************************************************/

#define BREAKPOINT() __builtin_debugtrap()

/******************************************************************************/
/* Panic and assert                                                           */
/******************************************************************************/

// Isn't signal safe
[[noreturn]]
void panic(const std::string &msg,
           const char *file = __builtin_FILE(),
           int line         = __builtin_LINE(),
           const char *func = __builtin_FUNCTION());

// Isn't signal safe
void assert(bool test,
            const char *file = __builtin_FILE(),
            int line         = __builtin_LINE(),
            const char *func = __builtin_FUNCTION());

/******************************************************************************/
/* Binary store and load                                                      */
/******************************************************************************/

void bin_read_bytes(u8 *out, u64 out_len, u8 *bin);
u8 bin_read_u8(u8 *bin);    // Big endian
u16 bin_read_u16(u8 *bin);  // Big endian
u32 bin_read_u32(u8 *bin);  // Big endian
u64 bin_read_u64(u8 *bin);  // Big endian
f32 bin_read_f32(u8 *bin);  // Big endian
f64 bin_read_f64(u8 *bin);  // Big endian

void bin_write_bytes(const u8 *in, u64 in_len, u8 *bin, u64 &bin_len);
void bin_write_u8(u8 *bin, u8 n);    // Big endian
void bin_write_u16(u8 *bin, u16 n);  // Big endian
void bin_write_u32(u8 *bin, u32 n);  // Big endian
void bin_write_u64(u8 *bin, u64 n);  // Big endian
void bin_write_f32(u8 *bin, f32 x);  // Big endian
void bin_write_f64(u8 *bin, f64 x);  // Big endian
