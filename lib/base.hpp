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

void bin_read_bytes(u8 *out, u64 out_len, u8 *&bin, u64 &bin_len, bool &success);

// Little endian
u8 bin_read_little_u8(u8 *&bin, u64 &bin_len, bool &success);
u16 bin_read_little_u16(u8 *&bin, u64 &bin_len, bool &success);
u32 bin_read_little_u32(u8 *&bin, u64 &bin_len, bool &success);
u64 bin_read_little_u64(u8 *&bin, u64 &bin_len, bool &success);

// Big endian
u8 bin_read_big_u8(u8 *&bin, u64 &bin_len, bool &success);
u16 bin_read_big_u16(u8 *&bin, u64 &bin_len, bool &success);
u32 bin_read_big_u32(u8 *&bin, u64 &bin_len, bool &success);
u64 bin_read_big_u64(u8 *&bin, u64 &bin_len, bool &success);

bool bin_write_bytes(const u8 *in, u64 in_len, u8 *&bin, u64 &bin_len);

// Little endian
bool bin_write_little_u8(u8 *&bin, u64 &bin_len, u8 n);
bool bin_write_little_u16(u8 *&bin, u64 &bin_len, u16 n);
bool bin_write_little_u32(u8 *&bin, u64 &bin_len, u32 n);
bool bin_write_little_u64(u8 *&bin, u64 &bin_len, u64 n);

// Big endian
bool bin_write_big_u8(u8 *&bin, u64 &bin_len, u8 n);
bool bin_write_big_u16(u8 *&bin, u64 &bin_len, u16 n);
bool bin_write_big_u32(u8 *&bin, u64 &bin_len, u32 n);
bool bin_write_big_u64(u8 *&bin, u64 &bin_len, u64 n);
