#pragma once

#include <istream>
#include <vector>

#include "lib/math.hpp"

namespace flight {

struct State {
  Vec3 p, v;
  Quat q, w;
};

struct Flight {
  // Vector of samples
  std::vector<State> sample;
  // Simulation sample rate
  f64 sample_rate;
};

// Load serialized flight from istream
Flight load_stream(std::istream &i, std::error_code &ec);
// Load serialized flight from file path
Flight load(const std::string &path, std::error_code &ec);

// Store serialized flight to ostream
std::error_code store_stream(std::ostream &o, const Flight &flight);
// Store serialized flight to file path
std::error_code store(const std::string &path, const Flight &flight);

}  // namespace flight
