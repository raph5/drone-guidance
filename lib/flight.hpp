#pragma once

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

}  // namespace flight
