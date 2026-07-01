#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include "vec3.h"

class sphere : public hittable {
  public:
    sphere(const point3 centre, double radius, shared_ptr<material> mat) : centre(centre), radius(std::fmax(0, radius)), mat(mat) {}
  
    bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
      vec3 oc = centre - r.origin();
      auto a = dot(r.direction(), r.direction());
      auto b = -2.0 * dot(r.direction(), oc);
      auto c = dot(oc, oc) - radius*radius;
      auto discriminant = b*b - 4*a*c;
      if (discriminant < 0) 
        return false;

      auto sqrtd = std::sqrt(discriminant);

      auto root = (-b - sqrtd) / (2.0*a);
      // range t_min < t < t_max. 
      if (!ray_t.surrounds(root)) { // if smaller root not in range 
        root = (-b + sqrtd) / (2.0*a);            // check for other root
        if (!ray_t.surrounds(root))
          return false;
      }

      rec.t = root;
      rec.p = r.at(rec.t);
      vec3 outward_normal = (rec.p - centre) / radius;
      rec.set_face_normal(r, outward_normal);
      rec.mat = mat;
      return true;

    }

  private:
    point3 centre;
    double radius;
    shared_ptr<material> mat;
};

#endif // !SPHERE_H
#define SPHERE_H
