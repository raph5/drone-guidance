#include "lib/base.hpp"
#include "lib/flight.hpp"
#include "lib/view.hpp"

#include <cmath>

int main(void) {
  flight::Flight test_flight;
  test_flight.sample_rate = 10.0; // 10 Hz volontairement bas pour tester le lissage

  const int duration_sec = 8;
  const int total_samples = static_cast<int>(test_flight.sample_rate * duration_sec);

  for (int i = 0; i <= total_samples; ++i) {
    const f64 t = static_cast<f64>(i) / test_flight.sample_rate;
    const f64 angle = t * 1.5;

    flight::State s{};
    // Trajectoire en hélice
    s.p = Vec3{
      2.5 * std::cos(angle),
      2.5 * std::sin(angle),
      0.5 + 0.4 * t
    };

    // Orientation : le drone regarde vers l'avant et s'incline dans le virage
    const f64 yaw = angle + 1.5707963;
    const f64 roll = -0.35;

    const Quat q_yaw{std::cos(yaw * 0.5), 0.0, 0.0, std::sin(yaw * 0.5)};
    const Quat q_roll{std::cos(roll * 0.5), std::sin(roll * 0.5), 0.0, 0.0};
    s.q = q_yaw * q_roll;

    test_flight.sample.push_back(s);
  }

  flight::visualize(test_flight);
  return 0;
}
