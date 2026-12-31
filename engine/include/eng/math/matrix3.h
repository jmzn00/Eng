#ifndef MATRIX3_H
#define MATRIX3_H

#include "eng/math/vector3.h"
namespace jm {

struct Matrix3 {
public:
  Matrix3() = default;
  Matrix3(float n00, float n01, float n02, float n10, float n11, float n12,
          float n20, float n21, float n22) {
    n[0][0] = n00;
    n[0][1] = n01;
    n[0][2] = n02;
    n[1][0] = n10;
    n[1][1] = n11;
    n[1][2] = n12;
    n[2][0] = n20;
    n[2][1] = n21;
    n[2][2] = n22;
  }
  Matrix3(const Vector3 &a, const Vector3 &b, const Vector3 &c) {
    n[0][0] = a.x;
    n[0][1] = a.y;
    n[0][2] = a.z;
    n[1][0] = b.x;
    n[1][1] = b.y;
    n[1][2] = b.z;
    n[2][0] = c.x;
    n[2][1] = c.y;
    n[2][2] = c.z;
  }
  float &operator()(int i, int j) { return (n[j][i]); }
  const float &operator()(int i, int j) const { return (n[j][i]); }
  Vector3 &operator[](int j) { return (*reinterpret_cast<Vector3 *>(n[j])); }
  const Vector3 &operator[](int j) const {
    return (*reinterpret_cast<const Vector3 *>(n[j]));
  }

private:
  float n[3][3];
};

inline Matrix3 operator*(const Matrix3 &A, const Matrix3 &B) {
  return Matrix3(A(0, 0) * B(0, 0) + A(0, 1) * B(1, 0) + A(0, 2) * B(2, 0),
                 A(1, 0) * B(0, 0) + A(1, 1) * B(1, 0) + A(1, 2) * B(2, 0),
                 A(2, 0) * B(0, 0) + A(2, 1) * B(1, 0) + A(2, 2) * B(2, 0),
                 A(0, 0) * B(0, 1) + A(0, 1) * B(1, 1) + A(0, 2) * B(2, 1),
                 A(1, 0) * B(0, 1) + A(1, 1) * B(1, 1) + A(1, 2) * B(2, 1),
                 A(2, 0) * B(0, 1) + A(2, 1) * B(1, 1) + A(2, 2) * B(2, 1),
                 A(0, 0) * B(0, 2) + A(0, 1) * B(1, 2) + A(0, 2) * B(2, 2),
                 A(1, 0) * B(0, 2) + A(1, 1) * B(1, 2) + A(1, 2) * B(2, 2),
                 A(2, 0) * B(0, 2) + A(2, 1) * B(1, 2) + A(2, 2) * B(2, 2));
}
inline Vector3 operator*(const Matrix3 &M, const Vector3 &v) {
  return Vector3(M(0, 0) * v.x + M(0, 1) * v.y + M(0, 2) * v.z,
                 M(1, 0) * v.x + M(1, 1) * v.y + M(1, 2) * v.z,
                 M(2, 0) * v.x + M(2, 1) * v.y + M(2, 2) * v.z);
}
} // namespace jm
#endif
