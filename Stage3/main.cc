//==============================================================================================
// Originally written in 2016 by Peter Shirley <ptrshrl@gmail.com>
//
// To the extent possible under law, the author(s) have dedicated all copyright and related and
// neighboring rights to this software to the public domain worldwide. This software is
// distributed without any warranty.
//
// You should have received a copy (see file COPYING.txt) of the CC0 Public Domain Dedication
// along with this software. If not, see <http://creativecommons.org/publicdomain/zero/1.0/>.
//==============================================================================================

#include "rtweekend.h"

#include "camera.h"
#include "hittable.h"
#include "hittable_list.h"
#include "material.h"
#include "sphere.h"

#include <string>
#ifdef _OPENMP
#include <omp.h>
#endif
int main(int argc, char** argv) {
    int width = 400, threads = 1;
    std::string schedule = "static";
    try {
        if (argc > 1) width = std::stoi(argv[1]);
        if (argc > 2) threads = std::stoi(argv[2]);
        if (argc > 3) schedule = argv[3];
        if (argc > 4 || width < 1 || width > 10000 || threads < 1 ||
            (schedule != "static" && schedule != "dynamic" && schedule != "guided"))
            throw std::invalid_argument("arguments");
    } catch (...) {
        std::cerr << "Usage: raytracer [width] [threads] [static|dynamic|guided]\n";
        return 1;
    }
#ifdef _OPENMP
    omp_set_dynamic(0);
    omp_set_num_threads(threads);
    omp_set_schedule(schedule == "static" ? omp_sched_static :
                     schedule == "dynamic" ? omp_sched_dynamic : omp_sched_guided, 0);
#else
    if (threads != 1) return 1;
#endif
    // Fixed seed for repeatable sequential runs.
    set_random_seed(42);

    hittable_list world;

    auto ground_material = make_shared<lambertian>(color(0.5, 0.5, 0.5));
    world.add(make_shared<sphere>(
        point3(0, -1000, 0), 1000, ground_material
    ));

    for (int a = -11; a < 11; a++) {
        for (int b = -11; b < 11; b++) {
            auto choose_mat = random_double();
            point3 center(
                a + 0.9 * random_double(),
                0.2,
                b + 0.9 * random_double()
            );

            if ((center - point3(4, 0.2, 0)).length() > 0.9) {
                shared_ptr<material> sphere_material;

                if (choose_mat < 0.8) {
                    // Diffuse
                    auto albedo = color::random() * color::random();
                    sphere_material = make_shared<lambertian>(albedo);
                    world.add(make_shared<sphere>(
                        center, 0.2, sphere_material
                    ));
                } else if (choose_mat < 0.95) {
                    // Metal
                    auto albedo = color::random(0.5, 1);
                    auto fuzz = random_double(0, 0.5);
                    sphere_material = make_shared<metal>(albedo, fuzz);
                    world.add(make_shared<sphere>(
                        center, 0.2, sphere_material
                    ));
                } else {
                    // Glass
                    sphere_material = make_shared<dielectric>(1.5);
                    world.add(make_shared<sphere>(
                        center, 0.2, sphere_material
                    ));
                }
            }
        }
    }

    auto material1 = make_shared<dielectric>(1.5);
    world.add(make_shared<sphere>(
        point3(0, 1, 0), 1.0, material1
    ));

    auto material2 = make_shared<lambertian>(color(0.4, 0.2, 0.1));
    world.add(make_shared<sphere>(
        point3(-4, 1, 0), 1.0, material2
    ));

    auto material3 = make_shared<metal>(color(0.7, 0.6, 0.5), 0.0);
    world.add(make_shared<sphere>(
        point3(4, 1, 0), 1.0, material3
    ));

    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = width;
    cam.samples_per_pixel = 10;
    cam.max_depth         = 20;

    cam.vfov     = 20;
    cam.lookfrom = point3(13, 2, 3);
    cam.lookat   = point3(0, 0, 0);
    cam.vup      = vec3(0, 1, 0);

    cam.defocus_angle = 0.6;
    cam.focus_dist    = 10.0;

    cam.render(world);
}