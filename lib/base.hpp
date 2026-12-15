#pragma once

#include <cstdint>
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
void panic(const std::string& msg,
           const char* file = __builtin_FILE(),
           int line         = __builtin_LINE(),
           const char* func = __builtin_FUNCTION());

// Isn't signal safe
void assert(bool test,
            const char* file = __builtin_FILE(),
            int line         = __builtin_LINE(),
            const char* func = __builtin_FUNCTION());
