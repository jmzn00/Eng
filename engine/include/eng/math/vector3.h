#ifndef VECTOR3_H
#define VECTOR3_H

#include <cmath>
namespace jm {
struct Vector3 {
  float x, y, z;

  static const Vector3 Up;
  static const Vector3 Right;

  Vector3() = default;

  Vector3(float a, float b, float c) {
    x = a;
    y = b;
    z = c;
  }
  float &operator[](int i) { return ((&x)[i]); }
  const float &operator[](int i) const { return ((&x)[i]); }

  Vector3 &operator*=(float s) {
    x *= s;
    y *= s;
    z *= s;
    return (*this);
  }
  Vector3 &operator/=(float s) {
    s = 1.0f / s;
    x *= s;
    y *= s;
    z *= s;
    return (*this);
  }
  Vector3 &operator+=(const Vector3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return (*this);
  }
  Vector3 &operator-=(const Vector3 &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return (*this);
  }
};
inline const Vector3 Vector3::Up{0.0f, 1.0f, 0.0f};
inline const Vector3 Vector3::Right{1.0f, 0.0f, 0.0f};

inline Vector3 operator*(const Vector3 &v, float s) {
  return (Vector3(v.x * s, v.y * s, v.z * s));
}
inline Vector3 operator/(const Vector3 &v, float s) {
  s = 1.0f / s;
  return (Vector3(v.x * s, v.y * s, v.z * s));
}
inline Vector3 operator-(const Vector3 &v) {
  return (Vector3(-v.x, -v.y, -v.z));
}
inline Vector3 operator-(const Vector3 a, const Vector3 b) {
  return (Vector3(a.x - b.x, a.y - b.y, a.z - b.z));
}

inline float Magnitude(const Vector3 &v) {
  return (std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z));
}
inline Vector3 Normalize(const Vector3 &v) { return (v / Magnitude(v)); }
inline Vector3 operator+(const Vector3 &a, const Vector3 &b) {
  return (Vector3(a.x + b.x, a.y + b.y, a.z + b.z));
}
inline float Dot(const Vector3 &a, const Vector3 &b) {
  return (a.x * b.x + a.y * b.y * a.z * b.z);
}
inline Vector3 Cross(const Vector3 &a, const Vector3 &b) {
  return Vector3(a.y * b.z - a.z * b.y,
                 a.z * b.x - a.x * b.z,
                 a.x * b.y - a.y * b.x);
}
inline Vector3 TripleProduct(const Vector3 &a, const Vector3 &b,
                             const Vector3 &c) {
  return Cross(a, Cross(b, c));

  // alternative:
  // return b * Dot(a , c) - c * Dot(a, b);
}
} // namespace jm
#endif
