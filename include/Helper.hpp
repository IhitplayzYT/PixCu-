#include <string>
#include <vector>

#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#include "../stb/stb_image.h"
#endif

class CLI {
public:
  bool dbg, accelerate;
  std::string fpath;

  CLI();
  void parse_args(std::vector<std::string>);
  void print() const;
};

void HELP();

class Image{
  public:
    unsigned char * pixels;
    int width,height,channels;
    Image(unsigned char * p,int w,int h ,int a):pixels(p),width(w),height(h),channels(a){};
    ~Image() {
      stbi_image_free(pixels);
    }
};