#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
#include "material.h"
#include <omp.h>

class camera {
  public:
    double aspect_ratio      = 1.0;     // Ratio of image width over height
    int    image_width       = 100;     // Rendered image width in pixel count  
    int    samples_per_pixel = 10;      // random samples per pixel
    int    max_depth         = 10;      // max num of ray bounces into the scene

    double vfov     = 90;               // vertical fov
    point3 lookfrom = point3(0, 0, 0);  
    point3 lookat   = point3(0, 0, -1);
    vec3   vup      = vec3(0, 1, 0);    // camera-relative up direction; 
                                        

    double defocus_angle = 0;
    double focus_dist    = 10;
    void render(const hittable& world) {
        initialize();

        std::vector<colour> framebuffer(image_width * image_height);

        #pragma omp parallel for collapse(2) schedule(dynamic, 32)
        for (int j = 0; j < image_height; ++j) {
          std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
            for (int i = 0; i < image_width; ++i) {
                colour pixel_colour(0, 0, 0);
                for (int sample = 0; sample < samples_per_pixel; ++sample) {
                  ray r = get_ray(i, j);
                  pixel_colour += ray_colour(r, max_depth, world);
                }

                framebuffer[j * image_width + i] = pixel_colour * pixel_samples_scale;
            }
        }
        std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";
        for (int j = 0; j < image_height; ++j)
          for (int i = 0; i < image_width; ++i)
              write_colour(std::cout,
                     framebuffer[j * image_width + i]);

        std::clog << "\rDone.                 \n";
    }

  private:
    int    image_height;       // Rendered image height
    double pixel_samples_scale; // scale factor for the sum of pixel;
    point3 centre;             // Camera centre
    point3 pixel00_loc;        // Location of pixel 0, 0
    vec3   pixel_delta_u;      // Offset to pixel to the right
    vec3   pixel_delta_v;      // Offset to pixel below
    vec3   u, v, w;            // camra frame basis vectors.
    vec3   defocus_disk_u;
    vec3   defocus_disk_v;
    void initialize() {       
        image_height = int(image_width / aspect_ratio);
        image_height = (image_height < 1) ? 1 : image_height;
        
        pixel_samples_scale = 1.0 / samples_per_pixel;
        centre = lookfrom;

        // Determine viewport dimensions.
        auto theta = degrees_to_radians(vfov);
        auto h = std::tan(theta/2);
        auto viewport_height = 2 * h * focus_dist;
        auto viewport_width = viewport_height * (double(image_width)/image_height);


        // Calculate u, v, w for camera coord frame.
        w = unit_vector(lookfrom - lookat);
        u = unit_vector(cross(vup, w));
        v = cross(w, u);

        // Calculate the vectors across the horizontal and down the vertical viewport edges.
        auto viewport_u = viewport_width *  u;
        auto viewport_v = viewport_height* -v;

        // Calculate the horizontal and vertical delta vectors from pixel to pixel.
        pixel_delta_u = viewport_u / image_width;
        pixel_delta_v = viewport_v / image_height;

        // Calculate the location of the upper left pixel.
        auto viewport_upper_left =
            centre - (focus_dist * w) - viewport_u/2 - viewport_v/2;
        pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);
        // Calculate camera defocus disl basis vectors.
        auto defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle/2));
        defocus_disk_u = u * defocus_radius;
        defocus_disk_v = v * defocus_radius;
    }

    colour ray_colour(const ray& r, int depth, const hittable& world) const {

        if (depth <= 0) return colour(0, 0, 0);
        hit_record rec;

        if (world.hit(r, interval(0.001, infinity), rec)) {
            ray scattered;
            colour attenuation;
            if (rec.mat->scatter(r, rec, attenuation, scattered)) 
              return attenuation * ray_colour(scattered, depth-1, world);
            return colour(0, 0, 0);
            

            // // Instead of choosing every direction in the hemisphere with equal probability
            // // choose directions closer to the surface normal more often.
            // vec3 direction = rec.normal + random_unit_vector();
            // return 0.5 * ray_colour(ray(rec.p, direction), depth-1, world);
        }

        vec3 unit_direction = unit_vector(r.direction());
        auto a = 0.7*(unit_direction.y() + 1.0);
        return (1.0-a)*colour(1.0, 1.0, 1.0) + a*colour(0.5, 0.7, 1.0);
    }

    ray get_ray(int i, int j) const {
      auto random_offset = random_square();

      auto pixel_sample = pixel00_loc + ((i + random_offset.x()) * pixel_delta_u)
                                      + ((j + random_offset.y()) * pixel_delta_v);

      auto ray_origin = (defocus_angle <= 0) ? centre : defocus_disk_sample();
      auto ray_direction = pixel_sample - ray_origin;
      return ray(ray_origin, ray_direction);
    }
    point3 random_square() const {
      // 
      return point3(random_double() - 0.5, random_double() -0.5, 0);
    }

    point3 defocus_disk_sample() const {
      auto p = random_in_unit_disk();
      return centre + (p[0] * defocus_disk_u) + (p[1] * defocus_disk_v);
    }
};

#endif // !CAMERA_H
#define CAMERA_H
