#include "raytracer/colour.h"
#include "raytracer/ray.h"
#include "raytracer/vec3.h"

#include <iostream>

colour ray_colour(const ray& r) {
  return colour(0, 0, 0);
}

int main() {

	// Image Dimensions
  auto aspect_ratio = 16.0 / 9.0;	
	int image_width = 256;

  // calcualte image height, and making sure it is atleast 1.
	int image_height = int(image_width / aspect_ratio);
  image_width = (image_height < 1) ? 1 : image_height;

  // viewport virtual rectangle through which rays from the camera passes and hit objects.
  // increasing viewport_height will result in wider view.
  // a good analogy can be a rectangle window on a house.
  auto viewport_height = 2.0;
  auto viewport_width = viewport_height * (double(image_width)/image_height);

  // Camera configurations
  auto focal_length = 1.0; // distance from the viewport
  auto camera_centre = point3(0, 0, 0);

  // calcualte the vectors along horizontal and vetical edges of viewport
  auto viewport_u = vec3(viewport_width, 0, 0);
  auto viewport_v = vec3(0, -viewport_height, 0);

  // calcualte the delta of viewport_u and viewport_v from pixel to pixel
  auto pixel_delta_u = viewport_u / viewport_width;
  auto pixel_delta_v = viewport_v / viewport_height;

  // calcualte the location of the upper left pizel
  auto viewport_upper_left = camera_centre            // start from the camera_centre(0, 0, 0)
                           - vec3(0, 0, focal_length) // move towards the viewport
                           -viewport_u/2              // move left 
                           - viewport_v/2;            // move up
  
  auto pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v); // vec3

	// Render Logic	
	std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n"; 
	// file signature of PPM image format. P3 represents ascii format.
	// 255 is the max value for colour components(8-bit).

  // x-axis --> i, y-axis --> j
  for (int j = 0; j < image_height; j++) {
    std::clog << "\rlines remaining: " << image_height-j << ' ' << std::flush;
    for (int i = 0; i < image_width; i++) {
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
