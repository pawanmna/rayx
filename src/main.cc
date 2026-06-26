#include "raytracer/colour.h"
#include "raytracer/ray.h"
#include "raytracer/vec3.h"

#include <iostream>
#include <cmath>


/*
Sphere equation:
x^2 + y^2 + z^2 = r^2

On the surface of the sphere:
x^2 + y^2 + z^2 = r^2

Inside the sphere:
x^2 + y^2 + z^2 < r^2

Outside the sphere:
x^2 + y^2 + z^2 > r^2

Sphere center:
(Cx, Cy, Cz)

General sphere equation:
(Cx - x)^2 + (Cy - y)^2 + (Cz - z)^2 = r^2

Using vectors:
Point P = (x, y, z)
Center C = (Cx, Cy, Cz)

Vector from P to C:
C - P

Dot product form:
(C - P) . (C - P) = (Cx - x)^2 + (Cy - y)^2 + (Cz - z)^2
(C - P) . (C - P) = r^2

Ray equation:
P(t) = Q + t d

Substitute ray into sphere equation:
(C - P(t)) . (C - P(t)) = r^2
(C - (Q + t d)) . (C - (Q + t d)) = r^2
(-t d + (C - Q)) . (-t d + (C - Q)) = r^2

Expand:
t^2 (d . d) - 2t d . (C - Q) + (C - Q) . (C - Q) = r^2

Rearrange into quadratic:
t^2 (d . d) - 2t d . (C - Q) + (C - Q) . (C - Q) - r^2 = 0

Let:
a = d . d
b = -2 d . (C - Q)
c = (C - Q) . (C - Q) - r^2

Then solve:
a t^2 + b t + c = 0
*/

double hit_sphere(const point3& centre, double radius, const ray& r) {
  // 
  vec3 oc = centre - r.origin();
  auto a = dot(r.direction(), r.direction());
  auto b = -2.0 * dot(r.direction(), oc);
  auto c = dot(oc, oc) - radius*radius;
  auto discriminant = b*b - 4*a*c;

  if (discriminant < 0) {
    return -1.0;
  } 
  else {
    // only return the smaller value of t, larger values won't be visble in 2D.(i.e behind)
    return (-b - std::sqrt(discriminant)) / (2.0*a);
  }
}

colour ray_colour(const ray& r) {
  // sphere
  auto t = hit_sphere(point3(0, 0, -1), 0.5, r);
  if (t > 0.0) {
    vec3 N = unit_vector(r.at(t) - vec3(0, 0, -1));
    return 0.5*colour(N.x()+1, N.y()+1, N.z()+1);
  }
  // background
  vec3 unit_direction = unit_vector(r.direction());
  auto a = 0.5*(unit_direction.y() + 1.0);
  return (1.0-a)*colour(1.0, 0.9, 0.8) + a*colour(0.5, 0.7, 1.0);
}

int main() {

	// Image Dimensions
  auto aspect_ratio = 16.0 / 9.0;	
	int image_width = 400;

  // calcualte image height, and making sure it is atleast 1.
	int image_height = int(image_width / aspect_ratio);
  image_height = (image_height < 1) ? 1 : image_height;

  // viewport virtual rectangle through which rays from the camera passes and hit objects.
  // increasing viewport_height will result in wider view.
  // a good analogy can be a rectangular window on a house.
  auto viewport_height = 2.0;
  auto viewport_width = viewport_height * (double(image_width)/image_height);

  // Camera configurations
  auto focal_length = 1.0; // distance from the viewport
  auto camera_centre = point3(0, 0, 0);

  // calcualte the vectors along horizontal and vetical edges of viewport
  auto viewport_u = vec3(viewport_width, 0, 0);
  auto viewport_v = vec3(0, -viewport_height, 0);

  // calcualte the delta of viewport_u and viewport_v from pixel to pixel
  auto pixel_delta_u = viewport_u / image_width;
  auto pixel_delta_v = viewport_v / image_height;

  // calcualte the location of the upper left pizel
  auto viewport_upper_left = camera_centre            // start from the camera_centre(0, 0, 0)
                           - vec3(0, 0, focal_length) // move towards the viewpor
                           - viewport_u/2              // move left 
                           - viewport_v/2;            // move up
  
  auto pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v); // vec3

	// Render Logic	
	std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n"; 
	// file signature of PPM image format. P3 represents ascii format.
	// 255 is the max value for colour components(8-bit).

  // x-axis --> i, y-axis --> j
  for (int j = 0; j < image_height; ++j) {
    std::clog << "\rlines remaining: " << image_height-j << ' ' << std::flush;
    for (int i = 0; i < image_width; ++i) {
      // iterate through the viewport pixels, starting with pixel(0, 0);
      // calcualte centre of (i, j)th pixel on the viewport
      auto pixel_centre = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v);
      
      // create ray object from camera_centre to pixel_centre
      auto ray_direction = pixel_centre - camera_centre;
      ray r(camera_centre, ray_direction);

      colour pixel_colour = ray_colour(r);
      write_colour(std::cout, pixel_colour);
    }
  }

  std::clog << "\rDone                                    \n";

}
