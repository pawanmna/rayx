#ifndef TRIANGLE_H
#define TRIANGLE_H
  
// small tolerance used to detect rays parallel to the triangle plane.
#include "hittable.h"

const auto kEpsilon = 1e-8;

class triangle : public hittable {
  public:
    triangle(const point3& v0, const point3& v1, const point3& v2) : v0(v0), v1(v1), v2(v2) {}

    // Ray-Triangle intersection using Möller–Trumbore algorithm.
    bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
      // Triangle Edges
      vec3 v0v1 = v1 - v0;
      vec3 v0v2 = v2 - v0;

      // begin calculating determinant and barycentric coordinates.
      vec3 pvec = cross(r.direction(), v0v2);
      auto det = dot(pvec, v0v1);

      // if determinant is near zero, the ray is parallel to the triangle/
      if (fabs(det) < kEpsilon) return false;
      
      // Reject back-facing triangles if you only want front-face hits.
      // If you want double-sided triangles, remove this check.
      if (det < kEpsilon) return false;

      auto invDET = 1 / det;

      // Compute barycentric coordinate u and test bounds.
      vec3 tvec = r.origin() - v0;
      auto u = dot(tvec, pvec) * invDET;
      if (u < 0 || u > 1) return false;

      // Compute barycentric coordinate v and test bounds.
      vec3 qvec = cross(tvec, v0v1);
      auto v = dot(r.direction(), qvec) * invDET;
      if (v < 0 || u + v > 1) return false;

      // Compute ray parameter t for the intersection point.
      auto t = dot(v0v2, qvec) * invDET;
      if (!ray_t.surrounds(t)) return false;

      // Store intersection details.
      rec.t = t;
      rec.p = r.at(rec.t);

      // Compute and assign the triangle's normal.
      vec3 normal = unit_vector(cross(v0v1, v0v2));
      rec.set_face_normal(r, normal);

      return true;
    }
  
  private:
    point3 v0, v1, v2;
};
#endif // !TRIANGLE_H
#define TRIANGLE_HTRIANGLE_H
#define TRIANGLE_H
