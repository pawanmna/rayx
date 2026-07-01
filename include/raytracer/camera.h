#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
#include "material.h"

class camera {
  public:
    double aspect_ratio      = 1.0;  // Ratio of image width over height
    int    image_width       = 100;  // Rendered image width in pixel count  
    int    samples_per_pixel = 10;   // random samples per pixel
    int    max_depth         = 10;   // max num of ray bounces into the scene
    void render(const hittable& world) {
        initialize();

        std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

        for (int j = 0; j < image_height; j++) {
            std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
            for (int i = 0; i < image_width; i++) {
              colour pixel_colour(0, 0, 0);
              for (int sample = 0; sample < samples_per_pixel; ++sample) {
                ray r = get_ray(i, j);
                int sectors = 10;
                double shade = (i / (image_width / sectors)) * 0.1;
                // int sectors = 10;
                // int sector = j * sectors / image_height;
                // double shade = 1.0 - sector * 0.1;
                // pixel_colour += ray_colour(shade, r, max_depth, world);
                pixel_colour += ray_colour(r, max_depth, world);
              }

              write_colour(std::cout, pixel_samples_scale * pixel_colour);
            }
        }

        std::clog << "\rDone.                 \n";
    }

  private:
    int    image_height;       // Rendered image height
    double pixel_samples_scale; // scale factor for the sum of pixel;
    point3 centre;             // Camera centre
    point3 pixel00_loc;        // Location of pixel 0, 0
    vec3   pixel_delta_u;      // Offset to pixel to the right
    vec3   pixel_delta_v;      // Offset to pixel below
    void initialize() {
        image_height = int(image_width / aspect_ratio);
        image_height = (image_height < 1) ? 1 : image_height;
        
        pixel_samples_scale = 1.0 / samples_per_pixel;
        centre = point3(0, 0, 0);

        // Determine viewport dimensions.
        auto focal_length = 1.0;
        auto viewport_height = 2.0;
        auto viewport_width = viewport_height * (double(image_width)/image_height);

        // Calculate the vectors across the horizontal and down the vertical viewport edges.
        auto viewport_u = vec3(viewport_width, 0, 0);
        auto viewport_v = vec3(0, -viewport_height, 0);

        // Calculate the horizontal and vertical delta vectors from pixel to pixel.
        pixel_delta_u = viewport_u / image_width;
        pixel_delta_v = viewport_v / image_height;

        // Calculate the location of the upper left pixel.
        auto viewport_upper_left =
            centre - vec3(0, 0, focal_length) - viewport_u/2 - viewport_v/2;
        pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);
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
      return ray(centre, pixel_sample - centre);
    }
    point3 random_square() const {
      // 
      return point3(random_double() - 0.5, random_double() -0.5, 0);
    }
};

#endif // !CAMERA_H
#define CAMERA_H
