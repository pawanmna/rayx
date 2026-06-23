#ifndef COLOR_H
#define COLOR_H

#include "raytracer/vec3.h"
#include <iostream>
using color = vec3;

void write_color(std::ostream& out, const color& pixel_color) {
  auto r = pixel_color.x();
  auto g = pixel_color.y();
  auto b = pixel_color.z();

  // [0, 1] --> [0, 255]
  int rbyte = int(255.999 * r);
  int gbyte = int(255.999 * g);
  int bbyte = int(255.999 * b);

  // write the pixel color components in the out stream.
  out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

#endif // !COLOR_H
