#include "../include/cpu_helper.hpp"
#include <algorithm>
#include <vector>


std::vector<float> mkgaussian_kernel(int radius,int sigma){
    std::vector<float> ret(2 * radius +1);

    float tot = 0.0f;
    for (int i = -radius ; i <= radius;i++){
        float x = std::exp(-(std::pow(i,2)) / (2 * std::pow(sigma,2)));
        ret[i+radius] = x;        
        tot += x;
    }
    for (float &x:ret) x /= tot;
    return ret;
}

int clamp(int x,int mx){
    return std::max(0,std::min(mx-1,x));
}



void gaussianBlur(unsigned char* data, int width, int height, int channels, int radius, float sigma){
    std::vector<float> kernel = mkgaussian_kernel(radius, sigma);
    std::vector<float> temp(width * height * channels);
    std::vector<float> ret(width * height * channels);
    for (int i = 0  ; i < height;i++){
        for (int j = 0 ; j < width; j++){
            for (int z = 0; z < channels;z++){
                float tot = 0.0f;
                for (int k = -radius;k <= radius;k++){
                    int coord = clamp(j+k, width);
                    tot += data[(i * width + coord) * channels + z] * kernel[k+radius];
                }
                temp[ (i*width+j) * channels + z] = static_cast<float>(tot);

            }
        }
    }

    for (int i = 0  ; i < height;i++){
            for (int j = 0 ; j < width; j++){
                for (int z = 0; z < channels;z++){
                    float tot = 0.0f;
                    for (int k = -radius;k <= radius;k++){
                        int coord = clamp(i+k, height);
                        tot += temp[(coord * width + j) * channels + z] * kernel[k+radius];
                    }
                    ret[ (i*width+j) * channels + z] = static_cast<float>(tot);

                }
            }
        }

        std::copy(ret.begin(),ret.end(),data);
}
