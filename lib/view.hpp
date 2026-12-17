#pragma once

#include "lib/flight.hpp"

namespace flight {

struct ViewerConfig {
  int window_width  = 1280;
  int window_height = 720;
  f32 arm_length    = 0.6f;
  f32 rotor_radius  = 0.14f;
  bool loop         = true;
};

void visualize(const Flight& flight, const ViewerConfig& config = ViewerConfig{});

}  // namespace flight
