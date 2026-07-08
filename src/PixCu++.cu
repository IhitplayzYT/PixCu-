/* PixCu++.c */
#include "../include/PixCu++.hpp"
#include <iostream>
#include <ostream>
#include <string>
#include <vector>


#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#include "../stb/stb_image.h"
#endif


int main(int argc, char *argv[]) {
  std::vector<std::string> params;
  for (ssize_t i = 0; i < argc; i++) {
    params.push_back(std::string{argv[i]});
  }
  CLI clargs{};
  clargs.parse_args(params);
  if (clargs.dbg) {
    clargs.print();
  }

    int width, height, channels;
    unsigned char* pixel = stbi_load(clargs.fpath.c_str(), &width, &height, &channels, 4);
    if (!pixel){
      std::cerr << "Image Loading Failed, Reason: " << stbi_failure_reason() << std::endl;
    }

    if (clargs.dbg){
        std::cout << "Loaded Image: " << clargs.fpath << std::endl << "Dimensions(W x H | A): " << width << " x " << height << " | " << channels << std::endl;   
    }
    
    Image img = Image(pixel, width, height, channels);


  if (clargs.accelerate) {
    gpu_main(clargs,img);
  } else {
    cpu_main(clargs,img);
  }

  stbi_image_free(pixel);
  return 0;
}
