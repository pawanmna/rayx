#ifndef HITTABLE_H
#define HITTABLE_H

#include "ray.h"

class material;

// class to store the information regarding the point where the ray intersects with the object.
class hit_record {
  public:
    point3 p;
    vec3 normal;
    shared_ptr<material> mat;
    double t;
    bool front_face;

   void set_face_normal(const ray& r, const vec3& outward_normal) {
     front_face = dot(r.direction(), outward_normal) < 0;
     normal = front_face ? outward_normal : -outward_normal;
    }
 };

// Base class providing a virtual function to be overridden by derived classes for their own hit logic.
class hittable {
  public:
    virtual ~hittable() = default;

    virtual bool hit(const ray& r, interval ray_t, hit_record& rec) const = 0;
};

#endif // !HITTABLE_H
#define HITTABLE_H

