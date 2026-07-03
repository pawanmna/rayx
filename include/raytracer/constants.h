#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>
#include <random>

// Std usings
using std::make_shared;
using std::shared_ptr;

// --- // 
const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;


// utility functions

inline double degrees_to_radians(double degrees) {
  return degrees * pi / 180.0;
}

thread_local std::mt19937 gen(std::random_device{}());
thread_local std::uniform_real_distribution<double> dist(0.0, 1.0);
inline double random_double() {
  // Rand [0, 1)
  return dist(gen);
}

inline double random_double(double min, double max) {
  // Rand [min, max)
  return min + (max - min) * random_double();
}


// Common Headers

#include "colour.h"
#include "ray.h"
#include "vec3.h"
#include "interval.h"
#endif // !CONSTANTS_H
#define CONSTANTS_H

