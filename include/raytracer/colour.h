#ifndef COLOUR_H
#define COLOUR_H

#include "raytracer/interval.h"
#include "raytracer/vec3.h"

using colour = vec3;

void write_colour(std::ostream& out, const colour& pixel_colour) {
  auto r = pixel_colour.x();
  auto g = pixel_colour.y();
  auto b = pixel_colour.z();

  // [0, 1] --> [0, 255]
  // Every object would carry its own empty/universe, which makes no sense because empty/universe is the same for everyone.

  static const interval intensity(0.000, 0.999);
  int rbyte = int(256 * intensity.clamp(r));
  int gbyte = int(256 * intensity.clamp(g));
  int bbyte = int(256 * intensity.clamp(b));

  // write the pixel colour components in the out stream.
  out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

#endif // !COLOUR_H
