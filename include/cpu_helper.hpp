#include <algorithm>
#include <cmath>
#include <vector>


std::vector<float> mkgaussian_kernel(int radius,int sigma);
int clamp(int x,int mx);
void gaussianBlur(unsigned char* data, int width, int height, int channels, int radius, float sigma);
