#include "lib/base.hpp"

#include <cstdlib>
#include <iostream>

void panic(const std::string& msg, const char* file, int line, const char* func) {
  std::cerr << "PANIC: file " << file << ", line " << line << ", func " << func
            << std::endl
            << msg << std::endl;
  BREAKPOINT();
  std::abort();
}

void assert(bool test, const char* file, int line, const char* func) {
  if (!test) {
    std::cerr << "ASSERTION FAILED: file " << file << ", line " << line
              << ", func " << func << std::endl;
    BREAKPOINT();
    std::abort();
  }
}
