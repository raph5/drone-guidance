#pragma once

#include "lib/base.hpp"

/******************************************************************************/
/* Vec3                                                                       */
/******************************************************************************/

struct Vec3 {
  f64 x, y, z;

  Vec3& operator+=(const Vec3& o) { 
    x += o.x; y += o.y; z += o.z;
    return *this;
  }
  Vec3& operator*=(f64 s) {
    x *= s; y *= s; z *= s;
    return *this;
  }
};

inline Vec3 operator+(Vec3 a, const Vec3& b) {
  return a += b;
}
inline Vec3 operator*(Vec3 v, f64 s) {
  return v *= s;
}
inline Vec3 operator*(f64 s, Vec3 v) {
  return v *= s;
}

/******************************************************************************/
/* Mat3                                                                       */
/******************************************************************************/

// Row major matrix
struct Mat3 {
  f64 m[3][3];

  f64 &operator()(i32 i, i32 j)       { return m[i][j]; };
  f64  operator()(i32 i, i32 j) const { return m[i][j]; };


  Mat3& operator+=(const Mat3& o) {
    for (i32 i = 0; i < 3; ++i)
      for (i32 j = 0; j < 3; ++j) m[i][j] += o.m[i][j];
    return *this;
  }
  Mat3& operator*=(f64 s) {
    for (i32 i = 0; i < 3; ++i)
      for (i32 j = 0; j < 3; ++j) m[i][j] *= s;
    return *this;
  }

  static Mat3 diagonal(f64 a, f64 b, f64 c) {
    return Mat3{{{a, 0, 0}, {0, b, 0}, {0, 0, c}}};
  }
  static Mat3 identity() { return diagonal(1, 1, 1); }
};

inline Mat3 operator+(Mat3 a, const Mat3& b) { return a += b; }
inline Mat3 operator*(Mat3 a, f64 s)      { return a *= s; }
inline Mat3 operator*(f64 s, Mat3 a)      { return a *= s; }

inline Vec3 operator*(const Mat3& a, const Vec3& v) {
  return Vec3{
    a(0,0)*v.x + a(0,1)*v.y + a(0,2)*v.z,
    a(1,0)*v.x + a(1,1)*v.y + a(1,2)*v.z,
    a(2,0)*v.x + a(2,1)*v.y + a(2,2)*v.z
  };
}

inline Mat3 operator*(const Mat3& a, const Mat3& b) {
  Mat3 out{};
  for (i32 r = 0; r < 3; ++r)
    for (i32 k = 0; k < 3; ++k)
      for (i32 c = 0; c < 3; ++c)
        out(r,c) += a(r,k) * b(k,c);
  return out;
}

inline f64 det(const Mat3& a) {
  return a(0,0) * (a(1,1)*a(2,2) - a(1,2)*a(2,1))
       - a(0,1) * (a(1,0)*a(2,2) - a(1,2)*a(2,0))
       + a(0,2) * (a(1,0)*a(2,1) - a(1,1)*a(2,0));
}

// Parameter `a` should be invertible
inline Mat3 inverse(const Mat3& a) {
  const f64 s = 1.0 / det(a);
  return s * Mat3{{
    {a(1,1)*a(2,2) - a(1,2)*a(2,1), a(0,2)*a(2,1) - a(0,1)*a(2,2), a(0,1)*a(1,2) - a(0,2)*a(1,1)},
    {a(1,2)*a(2,0) - a(1,0)*a(2,2), a(0,0)*a(2,2) - a(0,2)*a(2,0), a(0,2)*a(1,0) - a(0,0)*a(1,2)},
    {a(1,0)*a(2,1) - a(1,1)*a(2,0), a(0,1)*a(2,0) - a(0,0)*a(2,1), a(0,0)*a(1,1) - a(0,1)*a(1,0)}
  }};
}

/******************************************************************************/
/* Quat                                                                       */
/******************************************************************************/

struct Quat {
  f64 w, x, y, z;
};

inline Quat operator*(const Quat& a, const Quat& b) {
  return Quat{
    a.w*b.w - a.x*b.x - a.y*b.y - a.z*b.z,
    a.w*b.x + a.x*b.w + a.y*b.z - a.z*b.y,
    a.w*b.y - a.x*b.z + a.y*b.w + a.z*b.x,
    a.w*b.z + a.x*b.y - a.y*b.x + a.z*b.w
  };
}
