# Sobel Edge Detection using CUDA
## Overview

This project implements Sobel edge detection using CUDA to process multiple PNG images in parallel on the GPU.
Each image is read on the CPU, transferred to the GPU, processed using a CUDA kernel, and written back to disk as an edge-detected image.

The implementation follows the standard Sobel operator using two 3×3 convolution kernels (Gx and Gy) and applies zero padding at image boundaries.

## Sobel Edge Detection

Sobel edge detection highlights areas of rapid intensity change (edges) in an image.

It uses two convolution kernels:

### Gx (horizontal gradient)
```
-1  0  1
-2  0  2
-1  0  1
```
### Gy (vertical gradient)
```-1 -2 -1
 0  0  0
 1  2  1
```

These kernels measure changes in pixel intensity:

* Gx detects left-to-right edges

* Gy detects top-to-bottom edges

### Convolution Process (3×3)

For each pixel in the image:

* Take the 3×3 neighbourhood around the pixel

* Multiply each pixel value by the corresponding kernel value

* Sum all results to obtain Gx or Gy

* Repeat for every pixel in the image

## Zero Padding

At image borders, where neighbours are missing, zero padding is used.
Pixels outside the image are treated as having value 0, allowing convolution to be applied uniformly.

## Gradient Magnitude Calculation

Once Gx and Gy are computed, the edge strength is calculated using:
```
G = sqrt(Gx² + Gy²)
```
Example
```
Gx = 6
Gy = 8
```
```
G = sqrt(6² + 8²) = 10
```

Higher values represent stronger edges.

## CUDA Implementation
### Parallelisation Strategy

* Each CUDA thread processes one pixel

* Threads are organised in 2D blocks (16×16)

* The grid covers the entire image

This allows thousands of pixels to be processed in parallel

### Program Flow

* Open a directory containing PNG images

* Load each PNG image into CPU memory using LodePNG

* Convert the image from RGBA to grayscale

* Allocate GPU memory for input and output images

* Transfer grayscale image to GPU

* Launch CUDA Sobel kernel

* Copy the edge-detected result back to CPU

* Convert result back to RGBA format

* Save output image as edges_<original>.png

* Free all CPU and GPU memory

## CUDA Kernel

The Sobel kernel:

* Uses constant memory for Gx and Gy

* Applies convolution using nested loops

* Computes gradient magnitude

* Clamps output values to the range [0, 255]

This ensures correct and efficient edge detection.

## Compilation

Compile using nvcc:
```
nvcc sobel.cu lodepng.c -o sobel
```

Make sure:

* CUDA is installed

* lodepng.h and lodepng.c are in the same directory

## Usage
```
./sobel <image_directory>
```

If no directory is provided, the current directory (.) is used.

Example
```
./sobel images
```
### Output

For each input image:

input.png → edges_input.png


Output images are grayscale edge maps

Bright pixels indicate strong edges

Dark pixels indicate flat regions

![](hck.png)
***Figure:*** Input image
![](edges_hck.png)***Figure:*** output image
### Compilation

![alt text](image.png)
***Figure:*** compilation of the program
### Program Execution

![alt text](image-1.png)
***Figure:*** Execution of the program

The program found the edges of all the existing png files in the folder

### Output Images
![alt text](edges_hck.png)![alt text](edges_edges_hck.png)![alt text](edges_image.png)

## Memory Management

* GPU memory is allocated using cudaMalloc

* Data is transferred using cudaMemcpy

* All GPU memory is freed using cudaFree

* All CPU memory is freed using free

* cudaDeviceReset() is called before program exit

This ensures no memory leaks.


## Limitations

* Only supports PNG images

* Uses grayscale edge detection

* Designed for educational / coursework use

## Technologies Used

* CUDA C

* NVIDIA CUDA Runtime API

* LodePNG

* GPU parallel programming

## Author

**Name:** Rojin Singh Mahat
**Student ID:** 2417733