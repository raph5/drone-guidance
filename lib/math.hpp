#pragma once

#include "lib/base.hpp"

/******************************************************************************/
/* Vec3                                                                       */
/******************************************************************************/

struct Vec3 {
  f64 x, y, z;

  Vec3 &operator+=(const Vec3 &o);
  Vec3 &operator*=(f64 s);
};

inline Vec3 operator+(Vec3 a, const Vec3 &b) { return a += b; }
inline Vec3 operator*(Vec3 v, f64 s)         { return v *= s; }
inline Vec3 operator*(f64 s, Vec3 v)         { return v *= s; }

/******************************************************************************/
/* Mat3                                                                       */
/******************************************************************************/

// Row major matrix
struct Mat3 {
  f64 m[3][3];

  f64 &operator()(i32 i, i32 j)       { return m[i][j]; };
  f64  operator()(i32 i, i32 j) const { return m[i][j]; };

  Mat3 &operator+=(const Mat3 &o);
  Mat3 &operator*=(f64 s);

  static Mat3 diagonal(f64 a, f64 b, f64 c) {
    return Mat3{{{a, 0, 0}, {0, b, 0}, {0, 0, c}}};
  }
  static Mat3 identity() { return diagonal(1, 1, 1); }
};

inline Mat3 operator+(Mat3 a, const Mat3 &b) { return a += b; }
inline Mat3 operator*(Mat3 a, f64 s)         { return a *= s; }
inline Mat3 operator*(f64 s, Mat3 a)         { return a *= s; }

Vec3 operator*(const Mat3 &a, const Vec3 &v);
Mat3 operator*(const Mat3 &a, const Mat3 &b);

f64 det(const Mat3 &a);
Mat3 inverse(const Mat3 &a);

/******************************************************************************/
/* Quat                                                                       */
/******************************************************************************/

struct Quat {
  f64 w, x, y, z;
};

Quat operator*(const Quat &a, const Quat &b);
