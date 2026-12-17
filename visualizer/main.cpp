#include "lib/flight.hpp"
#include "lib/math.hpp"

#include <iostream>

#include "raylib.h"
#include "raymath.h"

Vector3 to_raylib_pos(const Vec3& p) {
  return Vector3{
    static_cast<float>(p.x),
    static_cast<float>(p.z),
    static_cast<float>(-p.y)
  };
}

Quaternion to_raylib_quat(const Quat& q) {
  return Quaternion{
    static_cast<float>(q.x),
    static_cast<float>(q.z),
    static_cast<float>(-q.y),
    static_cast<float>(q.w)
  };
}

void draw_drone(Vector3 pos, Quaternion rot, f32 arm_length, f32 rotor_radius) {
  const f32 half_arm = arm_length * 0.5f;
  const f32 diag = half_arm * 0.70710678f;

  const Vector3 local_tips[4] = {
    { diag, 0.0f, -diag}, // Avant-Droit
    {-diag, 0.0f, -diag}, // Avant-Gauche
    {-diag, 0.0f,  diag}, // Arrière-Gauche
    { diag, 0.0f,  diag}  // Arrière-Droit
  };

  Vector3 world_tips[4];
  for (int i = 0; i < 4; ++i) {
    world_tips[i] = Vector3Add(pos, Vector3RotateByQuaternion(local_tips[i], rot));
  }

  // Croix du châssis
  DrawCylinderEx(world_tips[0], world_tips[2], 0.02f, 0.02f, 8, DARKGRAY);
  DrawCylinderEx(world_tips[1], world_tips[3], 0.02f, 0.02f, 8, DARKGRAY);
  DrawSphere(pos, 0.05f, BLACK);

  // Disques des rotors aux 4 extrémités
  const Vector3 local_up = Vector3RotateByQuaternion(Vector3{0.0f, 1.0f, 0.0f}, rot);
  const Vector3 disc_offset = Vector3Scale(local_up, 0.015f);

  for (int i = 0; i < 4; ++i) {
    const Color rotor_color = (i < 2) ? RED : BLUE;
    const Vector3 p_bottom = Vector3Subtract(world_tips[i], disc_offset);
    const Vector3 p_top    = Vector3Add(world_tips[i], disc_offset);

    DrawCylinderEx(p_bottom, p_top, rotor_radius, rotor_radius, 16, Fade(rotor_color, 0.75f));
    DrawCylinderWiresEx(p_bottom, p_top, rotor_radius, rotor_radius, 16, rotor_color);
  }
}

struct ViewerConfig {
  int window_width  = 1280;
  int window_height = 720;
  f32 arm_length    = 0.6f;
  f32 rotor_radius  = 0.14f;
  bool loop         = true;
};

void visualize(const flight::Flight& flight, const ViewerConfig& config = ViewerConfig{}) {
  if (flight.sample.empty()) {
    panic("Impossible d'afficher un vol vide (0 échantillons).");
  }
  assert(flight.sample_rate > 0.0);

  SetTraceLogLevel(LOG_ERROR); 
  InitWindow(config.window_width, config.window_height, "Visualisation Trajectoire Drone");
  SetTargetFPS(60);

  Camera3D camera{};
  camera.position   = Vector3{6.0f, 6.0f, 6.0f};
  camera.target     = to_raylib_pos(flight.sample[0].p);
  camera.up         = Vector3{0.0f, 1.0f, 0.0f};
  camera.fovy       = 45.0f;
  camera.projection = CAMERA_PERSPECTIVE;

  f64 elapsed_time = 0.0;
  bool paused = false;
  bool follow_drone = false;

  const size_t num_samples = flight.sample.size();
  const f64 total_duration = (num_samples > 1)
      ? static_cast<f64>(num_samples - 1) / flight.sample_rate
      : 0.0;

  while (!WindowShouldClose()) {
    if (IsKeyPressed(KEY_SPACE)) paused = !paused;
    if (IsKeyPressed(KEY_F))     follow_drone = !follow_drone;
    if (IsKeyPressed(KEY_R))     elapsed_time = 0.0;

    if (!paused && total_duration > 0.0) {
      elapsed_time += static_cast<f64>(GetFrameTime());
      if (elapsed_time > total_duration) {
        elapsed_time = config.loop ? std::fmod(elapsed_time, total_duration) : total_duration;
      }
    }

    // Calcul de l'index exact (virgule flottante) pour l'interpolation
    const f64 exact_idx = elapsed_time * flight.sample_rate;
    size_t idx0 = static_cast<size_t>(exact_idx);
    if (idx0 >= num_samples) idx0 = num_samples - 1;
    const size_t idx1 = (idx0 + 1 < num_samples) ? idx0 + 1 : idx0;
    const float alpha = static_cast<float>(exact_idx - static_cast<f64>(idx0));

    // Interpolation fluide entre idx0 et idx1
    const Vector3 p0 = to_raylib_pos(flight.sample[idx0].p);
    const Vector3 p1 = to_raylib_pos(flight.sample[idx1].p);
    const Vector3 interp_pos = Vector3Lerp(p0, p1, alpha);

    const Quaternion q0 = QuaternionNormalize(to_raylib_quat(flight.sample[idx0].q));
    const Quaternion q1 = QuaternionNormalize(to_raylib_quat(flight.sample[idx1].q));
    const Quaternion interp_rot = QuaternionSlerp(q0, q1, alpha);

    if (follow_drone) {
      camera.target = interp_pos;
    }

    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
      UpdateCamera(&camera, CAMERA_THIRD_PERSON);
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode3D(camera);
      DrawGrid(20, 1.0f);

      // Axes d'origine
      DrawLine3D(Vector3{0, 0, 0}, Vector3{1, 0, 0}, RED);
      DrawLine3D(Vector3{0, 0, 0}, Vector3{0, 1, 0}, GREEN);
      DrawLine3D(Vector3{0, 0, 0}, Vector3{0, 0, -1}, BLUE);

      // Trajectoire complète
      for (size_t i = 1; i < num_samples; ++i) {
        const Vector3 a = to_raylib_pos(flight.sample[i - 1].p);
        const Vector3 b = to_raylib_pos(flight.sample[i].p);
        DrawLine3D(a, b, (i <= idx0) ? ORANGE : LIGHTGRAY);
      }

      // Drone interpolé
      draw_drone(interp_pos, interp_rot, config.arm_length, config.rotor_radius);
    EndMode3D();

    char hud[256];
    std::snprintf(hud, sizeof(hud),
                  "Temps: %.2f / %.2f s | Sample: %zu / %zu\n"
                  "[ESPACE] Pause | [R] Recommencer | [F] Suivre | [Clic Droit] Caméra",
                  elapsed_time, total_duration, idx0 + 1, num_samples);
    DrawRectangle(10, 10, 560, 55, Fade(WHITE, 0.85f));
    DrawText(hud, 20, 18, 16, DARKGRAY);

    EndDrawing();
  }

  CloseWindow();
}

int main(void) {
  bool success;
  flight::Flight flight = flight::load_stream(std::cin, success);
  if (!success) {
    std::cerr << "Impossible to load flight data from standard input" << std::endl;
    return 1;
  }

  visualize(flight);
  return 0;
}
