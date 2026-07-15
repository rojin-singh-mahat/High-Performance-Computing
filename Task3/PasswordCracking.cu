#include <stdio.h>
#include <stdlib.h>
#include <cuda.h>

#define RAW_LEN 5
#define ENC_LEN 10
#define ENC_STR 11
#define TOTAL_RAW 67600

/* ================= DEVICE UTILS ================= */

__device__ __forceinline__
int enc_equal(const char *a, const char *b) {
    for (int i = 0; i < ENC_LEN; i++) {
        if (a[i] != b[i]) return 0;
    }
    return 1;
}

__device__ __forceinline__
void cudaCrypt(const char *raw, char *enc) {
    enc[0] = raw[0] + 2;
    enc[1] = raw[0] - 2;
    enc[2] = raw[0] + 1;
    enc[3] = raw[1] + 3;
    enc[4] = raw[1] - 3;
    enc[5] = raw[1] - 1;
    enc[6] = raw[2] + 2;
    enc[7] = raw[2] - 2;
    enc[8] = raw[3] + 4;
    enc[9] = raw[3] - 4;
    enc[10] = '\0';

    for (int i = 0; i < ENC_LEN; i++) {
        if (i < 6) {
            if (enc[i] > 'z') enc[i] = (enc[i] - 'z') + 'a';
            if (enc[i] < 'a') enc[i] = ('a' - enc[i]) + 'a';
        } else {
            if (enc[i] > '9') enc[i] = (enc[i] - '9') + '0';
            if (enc[i] < '0') enc[i] = ('0' - enc[i]) + '0';
        }
    }
}

/* ================= CUDA KERNEL ================= */
/* One block cracks one encrypted password */

__global__
void crackKernel(const char *d_enc, char *d_out, int *d_found) {

    int pwIdx = blockIdx.x;
    if (d_found[pwIdx]) return;

    const char *target = d_enc + pwIdx * ENC_STR;

    for (int i = threadIdx.x; i < TOTAL_RAW; i += blockDim.x) {

        if (atomicAdd(&d_found[pwIdx], 0)) return;

        int letters = i / 100;
        int digits  = i % 100;

        char raw[RAW_LEN];
        raw[0] = 'a' + (letters / 26);
        raw[1] = 'a' + (letters % 26);
        raw[2] = '0' + (digits / 10);
        raw[3] = '0' + (digits % 10);
        raw[4] = '\0';

        char enc[ENC_STR];
        cudaCrypt(raw, enc);

        if (enc_equal(enc, target)) {
            if (atomicCAS(&d_found[pwIdx], 0, 1) == 0) {
                char *out = d_out + pwIdx * RAW_LEN;
                out[0] = raw[0];
                out[1] = raw[1];
                out[2] = raw[2];
                out[3] = raw[3];
                out[4] = '\0';
            }
            return;
        }
    }
}

/* ================= HOST CODE ================= */

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <encrypted.txt>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("File error");
        return 1;
    }

    int count = 0;
    char buf[ENC_STR];
    while (fgets(buf, ENC_STR, fp)) count++;
    rewind(fp);

    char *h_enc = (char*)malloc(count * ENC_STR);
    char *h_out = (char*)malloc(count * RAW_LEN);
    int  *h_found = (int*)calloc(count, sizeof(int));

    for (int i = 0; i < count; i++) {
        fgets(&h_enc[i * ENC_STR], ENC_STR, fp);
        h_enc[i * ENC_STR + ENC_LEN] = '\0';
    }
    fclose(fp);

    char *d_enc, *d_out;
    int  *d_found;

    cudaMalloc(&d_enc, count * ENC_STR);
    cudaMalloc(&d_out, count * RAW_LEN);
    cudaMalloc(&d_found, count * sizeof(int));

    cudaMemcpy(d_enc, h_enc, count * ENC_STR, cudaMemcpyHostToDevice);
    cudaMemset(d_out, 0, count * RAW_LEN);
    cudaMemset(d_found, 0, count * sizeof(int));

    crackKernel<<<count, 256>>>(d_enc, d_out, d_found);
    cudaDeviceSynchronize();

    cudaMemcpy(h_out, d_out, count * RAW_LEN, cudaMemcpyDeviceToHost);
    cudaMemcpy(h_found, d_found, count * sizeof(int), cudaMemcpyDeviceToHost);

    FILE *out = fopen("decrypted.txt", "w");
    for (int i = 0; i < count; i++) {
        fprintf(out, "%s\n", h_found[i] ? &h_out[i * RAW_LEN] : "----");
    }
    fclose(out);

    cudaFree(d_enc);
    cudaFree(d_out);
    cudaFree(d_found);
    free(h_enc);
    free(h_out);
    free(h_found);

    return 0;
}
