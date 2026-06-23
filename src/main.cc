#include "raytracer/color.h"
#include "raytracer/vec3.h"

#include <iostream>

int main() {

	// Image Dimensions
	
	int image_width = 256;
	int image_height = 256;

	// Render Logic
	
	std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n"; 
	// file signature of PPM image format. P3 represents ascii format.
	// 255 is the max value for colour components(8-bit).

  // x-axis --> i, y-axis --> j

  for (int j = 0; j < image_height; j++) {
    std::clog << "\rlines remaining: " << image_height-j << ' ' << std::flush;
    for (int i = 0; i < image_width; i++) {
      auto pixel_color = color(double(i)/(image_width-1), double(j)/(image_height-1), 0);
      write_color(std::cout, pixel_color);
    }
  }

  std::clog << "\rDone                                    \n";

}
