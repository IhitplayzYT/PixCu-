# PixCu++

A GPU-accelerated image processing utility for converting images into pixel art through a sophisticated processing pipeline.

## Overview

PixCu++ is a high-performance C++/CUDA application that transforms regular images into pixel art through a multi-stage processing pipeline. The project supports both CPU and GPU execution, allowing you to leverage NVIDIA CUDA for accelerated image processing.

## Why PixCu++?

Pixel art creation traditionally requires manual work or simple filters that don't preserve important image details. PixCu++ implements a computer vision-based pipeline that:

- **Intelligently identifies important regions** using saliency estimation
- **Preserves visual quality** through advanced algorithms like Lanczos resampling
- **Reduces color palettes** using K-means clustering for authentic pixel art aesthetics
- **Applies dithering** with Floyd-Steinberg algorithm for smooth color transitions
- **Scales efficiently** with GPU acceleration for large images

## Pipeline Stages

The complete pixel art pipeline consists of the following stages (in order):

1. **Gaussian Blur** - Pre-processing to reduce noise and smooth the image
2. **Saliency Estimation** - Identify visually important regions of the image
3. **Crop Important** - Automatically crop to focus on salient content
4. **Lanczos Resize** - High-quality downsampling using Lanczos filter
5. **Sharpen** - Enhance edges to maintain detail after resizing
6. **K-means Palette Reduction** - Reduce colors to a limited palette (e.g., 16 colors)
7. **Floyd-Steinberg Dithering** - Apply error diffusion dithering for smooth gradients
8. **Pixel Art Thumbnail** - Generate the final pixel art output

## Current Status


**TODO:**
-  Saliency estimation
-  Smart cropping
-  Lanczos resampling
-  Sharpening filter
-  K-means color quantization
-  Floyd-Steinberg dithering
-  Output image saving

## Dependencies

### Build Requirements
- **C++23 compatible compiler** (g++ 13+, clang 16+)
- **CUDA Toolkit** (11.0+ for GPU acceleration)
- **Make** (for build automation)

### External Libraries
- **stb_image** - Single-header image loading library (included in `stb/` directory)
- **CUDA Runtime** - For GPU kernel execution

### System Requirements
- Linux OS
- NVIDIA GPU (optional, for GPU acceleration)
- 4GB+ RAM recommended

## Installation

### Clone the Repository
```bash
git clone <repository-url>
cd PixCu++
```

### Build the Project

#### CPU-only Build
```bash
make clean
make
```

#### GPU-accelerated Build
```bash
make clean
make
```

The Makefile automatically detects and compiles both CPU and GPU components.

## Usage

### Basic Syntax
```bash
./PixCu++ [OPTIONS] <image_path>
```

### Options
- `-a, --accel` - Enable GPU acceleration (requires CUDA-capable GPU)
- `-d, --debug` - Enable debug output
- `-h, --help` - Display help message

### Examples

#### Process image on CPU
```bash
./PixCu++ image.png
```

#### Process image on GPU
```bash
./PixCu++ --accelerate photo.jpg
```

#### Process with debug output
```bash
./PixCu++ -d -a image.webp
```

#### Using make run
```bash
make run -- --accelerate image.png
```

### Supported Image Formats
- BMP (.bmp)
- JPEG (.jpg, .jpeg)
- PNG (.png)
- WebP (.webp)

## Project Structure

```
PixCu++/
├── include/           # Header files
│   ├── PixCu++.hpp    # Main header with type definitions
│   ├── Helper.hpp     # CLI and Image class definitions
│   ├── cpu_helper.hpp # CPU function declarations
│   └── gpu_helper.cuh # GPU kernel declarations
├── src/               # Source files
│   ├── PixCu++.cu     # Main entry point
│   ├── Helper.cpp     # CLI argument parsing
│   ├── cpu_main.cpp   # CPU pipeline implementation
│   ├── cpu_helper.cpp # CPU helper functions
│   ├── gpu_main.cu    # GPU pipeline implementation
│   └── gpu_main.cu    # GPU helper functions
├── stb/               # stb_image library
├── build/             # Build output directory
├── Makefile           # Build configuration
└── README.md          # This file
```

## Building from Source

The project uses a Makefile for compilation. Key targets:

- `make` - Build the project
- `make clean` - Remove build artifacts
- `make run` - Build and run (requires arguments)

### Compiler Flags
- `-std=c++23` - C++23 standard
- `-O0 -g` - No optimization, debug symbols (adjust for production)
- `-Wall -Wextra -Wpedantic` - Strict warnings

## Development

### Adding New Pipeline Stages

1. **Declare function** in appropriate header (`cpu_helper.hpp` or `gpu_helper.cuh`)
2. **Implement CPU version** in `cpu_helper.cpp`
3. **Implement GPU version** in `gpu_helper.cuh` (if applicable)
4. **Call from main pipeline** in `cpu_main.cpp` or `gpu_main.cu`

### Code Style
- Use C++23 features where appropriate
- Follow existing naming conventions (camelCase for functions, PascalCase for classes)
- Add comments for complex algorithms
- Use RAII for resource management

## Troubleshooting

### Build Errors
- **CUDA not found**: Ensure CUDA Toolkit is installed and in PATH
- **C++23 not supported**: Update your compiler (g++ 13+ or clang 16+)
- **stb_image errors**: Verify stb/ directory is present

### Runtime Errors
- **Image loading failed**: Check file path and format support
- **GPU errors**: Verify CUDA driver and GPU compatibility
- **Segmentation fault**: Check image dimensions and memory allocation

## Contributing

Contributions are welcome! Areas for contribution:
- Complete GPU kernel implementations
- Implement remaining pipeline stages
- Add more image format support
- Optimize existing algorithms
- Add unit tests

## License

This project is licensed under GPL-3.0-only. See LICENSE file for details.
