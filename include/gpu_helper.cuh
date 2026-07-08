#ifndef CUDA
#define CUDA
#include <cuda_runtime.h>
#endif



std::vector<float> mkgaussian_kernel(int radius,int sigma){
    std::vector<float> ret(2 * radius +1);

    float tot = 0.0f;
    for (int i = -radius ; i <= radius;i++){
        float x = std::exp(-(std::pow(i,2)) / (2 * std::pow(sigma,2)));
        ret[i] = x;        
        tot += x;
    }
    for (float &x:ret) x /= tot;
    return ret;
}

__device__ inline int clamp(int x,int mx){
    return std::max(0,std::min(mx-1,x));
}


__global__ void gaussian_horizontal(const unsigned char * pixel,float * temp,int w,int h,int a,const float * kernel,int radius){
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    int j = blockIdx.y * blockDim.y + threadIdx.y;
    if (i >= w || j >= h) return;
    for (int z = 0; z < a;a++){
        float tot = 0.0;
        for (int k = -radius;k <= radius;k++){
            int coord = clamp(i+k,w);
            tot += pixel[(j * w + coord) * a + z] * kernel[k+radius];
        }
        temp[(j * width + i) * a + z] = tot;
    }
}



__global__ void gaussianBlur(unsigned char* data, int width, int height, int channels, int radius, float sigma){
}

