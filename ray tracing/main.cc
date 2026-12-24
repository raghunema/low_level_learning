#include <iostream>
#include "vec3.h"

int main () {

    // int image_height = 400;
    // int image_width = 400;

    // std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

    // for (int i = 0; i < image_height; i++) {
    //     std::clog << "\rScan Lines remaining: " << (image_height - i) << ' ' << std::flush;

    //     for (int j = 0; j < image_width; j++) {

    //         auto r = double(i) / (image_width - 1);
    //         auto g = double(j) / (image_height - 1);
    //         auto b = 0.0;

    //         int ir = int(255.999 * r);
    //         int ig = int(255.999 * g);
    //         int ib = int(255.999 * b);

    //         std::cout << ir << ' ' << ig << ' ' << ib << '\n';

    //     }
    // }

    vec3 new_vec = vec3(1, 2, 3);
    double temp = new_vec[1];
    std::clog << temp << "\n" << std::flush;

    //std::clog << "\r Done                                                   \n" << std::flush;

    return 1;
}