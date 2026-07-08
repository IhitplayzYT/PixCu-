#include "../include/PixCu++.hpp"
#include "../include/cpu_helper.hpp"
#define RADIUS 5
#define ALPHA 2.0


void cpu_main(CLI &clargs,Image& img) {

    // Applied 1D kernel 2 axis pass to mutate the original image
    gaussianBlur(img.pixels, img.width, img.height, img.channels, RADIUS, ALPHA);

    


    


}
