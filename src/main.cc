#include "raytracer/constants.h"
#include "raytracer/hittable.h"
#include "raytracer/hittable_list.h"
#include "raytracer/sphere.h"
#include "raytracer/camera.h"
#include "raytracer/triangle.h"
#include "raytracer/material.h"

int main() {

	// // // Image Dimensions
	//  // auto aspect_ratio = 16.0 / 9.0;	
	// // int image_width = 400;
	//
	//  // // calcualte image height, and making sure it is atleast 1.
	// // int image_height = int(image_width / aspect_ratio);
	//  // image_height = (image_height < 1) ? 1 : image_height;
	//
	//  // // viewport virtual rectangle through which rays from the camera passes and hit objects.
	//  // // increasing viewport_height will result in wider view.
	//  // // a good analogy can be a rectangular window on a house.
	//  // auto viewport_height = 2.0;
	//  // auto viewport_width = viewport_height * (double(image_width)/image_height);
	//
	//  // // Camera configurations
	//  // auto focal_length = 1.0; // distance from the viewport
	//  // auto camera_centre = point3(0, 0, 0);
	//
	//  // // calcualte the vectors along horizontal and vetical edges of viewport
	//  // auto viewport_u = vec3(viewport_width, 0, 0);
	//  // auto viewport_v = vec3(0, -viewport_height, 0);
	//
	//  // // calcualte the delta of viewport_u and viewport_v from pixel to pixel
	//  // auto pixel_delta_u = viewport_u / image_width;
	//  // auto pixel_delta_v = viewport_v / image_height;
	//
	//  // // calcualte the location of the upper left pizel
	//  // auto viewport_upper_left = camera_centre            // start from the camera_centre(0, 0, 0)
	//  //                          - vec3(0, 0, focal_length) // move towards the viewpor
	//  //                          - viewport_u/2              // move left 
	//  //                          - viewport_v/2;            // move up
	//
	//  // auto pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v); // vec3
	//
	//
	//  // world
	//
	//  hittable_list world;
	//
	//  auto material_ground = make_shared<lambertian>(colour(0.6, 0.8, 0.0));
	//  auto material_centre = make_shared<lambertian>(colour(0.1, 0.2, 0.5));
	//  auto material_left   = make_shared<dielectric>(1.50);
	//  auto material_bubble = make_shared<dielectric>(1.00 / 1.50);
	//  auto material_right  = make_shared<metal>(colour(0.8, 0.6, 0.2), 1.0);
	//  auto material_triang = make_shared<metal>(colour(0.5, 0.5, 0.5), 1.0);
	//
	//  world.add(make_shared<sphere>(point3( 0.0, -100.5, -1.0), 100.0, material_ground));
	//  world.add(make_shared<sphere>(point3( 0.0,    0.0, -1.2),   0.5, material_centre));
	//  world.add(make_shared<sphere>(point3(-1.0,    0.0, -1.0),   0.5, material_left));
	//  world.add(make_shared<sphere>(point3(-1.0,    0.0, -1.0),   0.4, material_bubble));
	//  world.add(make_shared<sphere>(point3( 1.0,    0.0, -1.0),   0.5, material_right));
	//
	//  world.add(make_shared<triangle> (
	//                                point3(-2.5, -1.5, -1.5),   // bottom-left
	//                                point3( 2.5, -1.5, -1.5),   // bottom-right
	//                                point3( 0.0,  1.5, -1.5)    // top-centre
	//                                , material_triang));
	//  // world.add(make_shared<triangle> (
	//  //                               point3(-2.5, -1.5, -0.5),   // bottom-left
	//  //                               point3( 2.5, -1.5, -0.5),   // bottom-right
	//  //                               point3( 0.0,  1.5, -0.5)    // top-centre
	//  //                               , material_triang));
	//
	//  camera cam;
	//
	//  cam.aspect_ratio      = 16.0 / 9.0;
	//  cam.image_width       = 400;
	//  cam.samples_per_pixel = 100;
	//  cam.max_depth         = 50;
	//
	//  cam.vfov     = 20;
	//  cam.lookfrom = point3(-2, 2, 1);
	//  cam.lookat   = point3(0, 0, -1);
	//  cam.vup      = vec3(0, 1, 0);
	//
	//  cam.defocus_angle = 10.0;
	//  cam.focus_dist    = 3.4; 
	//
  
  hittable_list world;

  auto ground_material = make_shared<lambertian>(colour(0.5, 0.5, 0.5));
  world.add(make_shared<sphere>(point3(0,-1000,0), 1000, ground_material));

  for (int a = -11; a < 11; a++) {
    for (int b = -11; b < 11; b++) {
      auto choose_mat = random_double();
        point3 center(a + 0.9*random_double(), 0.2, b + 0.9*random_double());

        if ((center - point3(4, 0.2, 0)).length() > 0.9) {
          shared_ptr<material> sphere_material;

        if (choose_mat < 0.8) {
          // diffuse
          auto albedo = colour::random() * colour::random();
          sphere_material = make_shared<lambertian>(albedo);
          world.add(make_shared<sphere>(center, 0.2, sphere_material));
        } else if (choose_mat < 0.95) {
          // metal
          auto albedo = colour::random(0.5, 1);
          auto fuzz = random_double(0, 0.5);
          sphere_material = make_shared<metal>(albedo, fuzz);
          world.add(make_shared<sphere>(center, 0.2, sphere_material));
          } else {
          // glass
          sphere_material = make_shared<dielectric>(1.5);
          world.add(make_shared<sphere>(center, 0.2, sphere_material));
          }
        }
    }
  }

  auto material1 = make_shared<dielectric>(1.5);
  world.add(make_shared<sphere>(point3(0, 1, 0), 1.0, material1));

  auto material2 = make_shared<lambertian>(colour(0.4, 0.2, 0.1));
  world.add(make_shared<sphere>(point3(-4, 1, 0), 1.0, material2));

  auto material3 = make_shared<metal>(colour(0.7, 0.6, 0.5), 0.0);
  world.add(make_shared<sphere>(point3(4, 1, 0), 1.0, material3));

  camera cam;

  cam.aspect_ratio      = 16.0 / 9.0;
  cam.image_width       = 1200;
  cam.samples_per_pixel = 500;
  cam.max_depth         = 50;

  cam.vfov     = 20;
  cam.lookfrom = point3(13,2,3);
  cam.lookat   = point3(0,0,0);
  cam.vup      = vec3(0,1,0);

  cam.defocus_angle = 0.6;
  cam.focus_dist    = 10.0;

  cam.render(world);
}
