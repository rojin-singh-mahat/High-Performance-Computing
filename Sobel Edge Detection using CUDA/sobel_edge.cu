#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <dirent.h>
#include <cuda_runtime.h>
#include "lodepng.h"

#define CUDA_CHECK(call) do { \
    cudaError_t err = call; \
    if (err != cudaSuccess) { \
        fprintf(stderr, "CUDA Error at %s:%d -> %s\n", __FILE__, __LINE__, cudaGetErrorString(err)); \
        exit(1); \
    } \
} while(0)

__constant__ int d_Gx[9] = {
    -1, 0, 1,
    -2, 0, 2,
    -1, 0, 1
};

__constant__ int d_Gy[9] = {
    -1, -2, -1,
     0,  0,  0,
     1,  2,  1
};

__global__ void sobel(const unsigned char* input, unsigned char* output, int width, int height)
{
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x >= width || y >= height) return;

    int sumX = 0;
    int sumY = 0;

    for (int ky = -1; ky <= 1; ky++) {
        for (int kx = -1; kx <= 1; kx++) {
            int px = x + kx;
            int py = y + ky;

            unsigned char pixel = 0;
            if (px >= 0 && px < width && py >= 0 && py < height) {
                pixel = input[py * width + px];
            }

            int idx = (ky + 1) * 3 + (kx + 1);
            sumX += pixel * d_Gx[idx];
            sumY += pixel * d_Gy[idx];
        }
    }

    float mag = sqrtf((float)(sumX * sumX + sumY * sumY));
    mag = fminf(mag, 255.0f);
    output[y * width + x] = (unsigned char)mag;
}

int main(int argc, char** argv)
{
    const char* directory = (argc > 1) ? argv[1] : ".";

    DIR* dir = opendir(directory);
    if (dir == NULL) {
        perror("Unable to open directory");
        return 1;
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        const char* filename = entry->d_name;
        size_t len = strlen(filename);

        // Skip if not a .png or .PNG file
        if (len < 4 || strcasecmp(filename + len - 4, ".png") != 0) {
            continue;
        }

        // Build full input path if needed (if directory != ".")
        char input_path[512];
        if (strcmp(directory, ".") == 0) {
            snprintf(input_path, sizeof(input_path), "%s", filename);
        } else {
            snprintf(input_path, sizeof(input_path), "%s/%s", directory, filename);
        }

        printf("Processing: %s\n", input_path);

        unsigned char* h_rgba = NULL;
        unsigned int width, height;
        unsigned error = lodepng_decode32_file(&h_rgba, &width, &height, input_path);

        if (error) {
            fprintf(stderr, "Error loading %s: %u: %s\n", input_path, error, lodepng_error_text(error));
            continue;
        }

        size_t pixels = (size_t)width * (size_t)height;

        unsigned char* h_gray = (unsigned char*)malloc(pixels);
        unsigned char* h_output = (unsigned char*)malloc(pixels);
        unsigned char* h_out_rgba = (unsigned char*)malloc(pixels * 4);

        if (!h_gray || !h_output || !h_out_rgba) {
            fprintf(stderr, "Host memory allocation failed\n");
            free(h_rgba);
            continue;
        }

        // Convert RGBA to grayscale (luminosity method)
        for (size_t i = 0; i < pixels; i++) {
            unsigned char r = h_rgba[i * 4 + 0];
            unsigned char g = h_rgba[i * 4 + 1];
            unsigned char b = h_rgba[i * 4 + 2];
            h_gray[i] = (unsigned char)(0.299f * r + 0.587f * g + 0.114f * b);
        }

        // Device memory
        unsigned char *d_input = NULL, *d_output = NULL;
        CUDA_CHECK(cudaMalloc((void**)&d_input, pixels * sizeof(unsigned char)));
        CUDA_CHECK(cudaMalloc((void**)&d_output, pixels * sizeof(unsigned char)));

        CUDA_CHECK(cudaMemcpy(d_input, h_gray, pixels * sizeof(unsigned char), cudaMemcpyHostToDevice));

        // Kernel launch
        dim3 block(16, 16);
        dim3 grid((width + block.x - 1) / block.x, (height + block.y - 1) / block.y);

        sobel<<<grid, block>>>(d_input, d_output, (int)width, (int)height);

        CUDA_CHECK(cudaGetLastError());
        CUDA_CHECK(cudaDeviceSynchronize());

        CUDA_CHECK(cudaMemcpy(h_output, d_output, pixels * sizeof(unsigned char), cudaMemcpyDeviceToHost));

        // Convert grayscale edge map back to RGBA for saving
        for (size_t i = 0; i < pixels; i++) {
            unsigned char v = h_output[i];
            h_out_rgba[i * 4 + 0] = v;
            h_out_rgba[i * 4 + 1] = v;
            h_out_rgba[i * 4 + 2] = v;
            h_out_rgba[i * 4 + 3] = 255;
        }

        // Output filename: edges_<original>.png
        char output_path[512];
        snprintf(output_path, sizeof(output_path), "edges_%s", filename);

        error = lodepng_encode32_file(output_path, h_out_rgba, width, height);
        if (error) {
            fprintf(stderr, "Error saving %s: %u: %s\n", output_path, error, lodepng_error_text(error));
        } else {
            printf("Saved: %s\n", output_path);
        }

        // Cleanup
        CUDA_CHECK(cudaFree(d_input));
        CUDA_CHECK(cudaFree(d_output));
        free(h_rgba);
        free(h_gray);
        free(h_output);
        free(h_out_rgba);
    }

    closedir(dir);
    CUDA_CHECK(cudaDeviceReset());
    return 0;
}	
