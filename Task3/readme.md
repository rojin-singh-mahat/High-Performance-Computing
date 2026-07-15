# CUDA Password Cracker
## Overview

This project implements a GPU-accelerated brute-force password cracker using NVIDIA CUDA.
It decrypts passwords that were encrypted using a fixed character-substitution algorithm by exhaustively searching all valid password combinations in parallel on the GPU.

The solution demonstrates:

* CUDA kernel programming

* Parallel search space decomposition

* Safe device-side string handling

* Atomic synchronization to avoid race conditions

### Password Format
Raw (plaintext) password
```
[a–z][a–z][0–9][0–9]
```


**Examples**:
```
aa00
mz49
zz99
```

**Total combinations**:
```
26 × 26 × 10 × 10 = 67,600
```
**Encrypted password**

* Length: 10 characters

* Derived from the raw password using a fixed transformation

* Alphabetic characters wrap within a–z

* Numeric characters wrap within 0–9

## Encryption Algorithm

Each raw password is encrypted on the GPU using the following logic:

| Encrypted Index | Source Character | Operation |
|-----------------|------------------|-----------|
| 0 | raw[0] | +2 |
| 1 | raw[0] | −2 |
| 2 | raw[0] | +1 |
| 3 | raw[1] | +3 |
| 4 | raw[1] | −3 |
| 5 | raw[1] | −1 |
| 6 | raw[2] | +2 |
| 7 | raw[2] | −2 |
| 8 | raw[3] | +4 |
| 9 | raw[3] | −4 |


Alphabetic results wrap in the range a–z, and numeric results wrap in the range 0–9.

### CUDA Parallelization Strategy

* One CUDA block per encrypted password

* Threads within a block cooperatively search the 67,600-password space

* Each thread checks a strided subset of candidates

* When a password is found:

    * An atomic flag marks completion

    * Other threads exit early to save computation

This approach:

* Maximizes GPU utilization

* Avoids redundant work

* Prevents race conditions

## Program Flow

* Read encrypted passwords from an input file

* Copy encrypted data to GPU memory

* Launch CUDA kernel:

    * Each block cracks one encrypted password

    * Copy decrypted results back to the host

    * Write results to decrypted.txt

## Compilation

Compile using nvcc:
```
nvcc -o cuda_cracker cuda_cracker.cu
```

Ensure that CUDA is installed and nvcc is available in your PATH.

## Usage
```
./cuda_cracker encrypted.txt
```
**Input file** (encrypted.txt)

* One encrypted password per line

* Each line must be at least 10 characters long

**Output file** (decrypted.txt)


**Example:**
![alt text](image.png)
***figure:*** image of an output file 

## Correctness and Safety

* No host C library functions (strcmp, strcpy, etc.) are used in device code

* All string operations are implemented manually on the GPU

* Atomic operations ensure only one thread writes the result

* Kernel execution is deterministic and race-free

## Performance Notes

* Total search space per password: 67,600 candidates

* Threads per block: 256

* Average workload per thread: ~264 candidates

* Significantly faster than a serial CPU brute-force approach

## Limitations

* Password format is fixed (2 lowercase letters + 2 digits)

* Encryption algorithm is hardcoded

* Designed for educational / coursework purposes, not real-world password cracking

## Technologies Used

* C / CUDA C

* NVIDIA CUDA Runtime API

* GPU parallel programming

## Author

**Name:** Rojin Singh Mahat

**Student ID:** 2417733