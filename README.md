# High Performance Computing – Task Suite (6CS005)

## Module Information
**Module**: 6CS005 – High Performance Computing  
**Student Name**: Rojin Singh Mahat  
**University ID**: 2417733  
**Submission Date**: 2026/02/02

---

## Table of Contents
1. [Overview](#overview)
2. [Task 1: Word Occurrence Counting using Pthreads](#task-1-word-occurrence-counting-using-pthreads)
3. [Task 2: Parallel Matrix Operations using OpenMP](#task-2-parallel-matrix-operations-using-openmp)
4. [Task 3: CUDA Password Cracker](#task-3-cuda-password-cracker)
5. [Task 4: Sobel Edge Detection using CUDA](#task-4-sobel-edge-detection-using-cuda)
6. [Compilation and Execution Summary](#compilation-and-execution-summary)

---

## Overview

This suite contains four high-performance computing tasks that demonstrate parallel programming techniques using different frameworks:
- **Task 1**: CPU multithreading with Pthreads
- **Task 2**: CPU parallelization with OpenMP
- **Task 3**: GPU acceleration with CUDA (password cracking)
- **Task 4**: GPU acceleration with CUDA (image processing)

Each task showcases proper memory management, synchronization strategies, and efficient workload distribution.

---

## Task 1: Word Occurrence Counting using Pthreads

### Description
Counts the frequency of words in a text file using multithreading with the Pthread library. The workload is divided across multiple threads with proper synchronization to ensure thread-safe access to shared data.

### Key Features
- **Dynamic Memory Allocation**: Words stored in dynamically allocated array
- **Multithreading Approach**: Dynamic slicing based on thread count
  - Total words divided evenly among threads
  - Each thread processes a distinct range of indices
  - Last thread handles remaining words for load balancing
- **Synchronization**: Mutex lock protects shared word-frequency map
- **Output**: Results sorted by frequency in `result.txt`

### Files
- `Task1/wordcount.c` - Main program
- `Task1/WordOccurrenceDataset.txt` - Sample input file
- `Task1/result.txt` - Output file with sorted word frequencies
- `Task1/README.md` - Detailed documentation

### Key Implementation Details
- **File Reading** [Lines 100-164](Task1/wordcount.c#L100-L164): Reads and cleans input, extracting alphanumeric words
- **Memory Allocation** [Lines 93-99](Task1/wordcount.c#L93-L99): Dynamic array allocation with reallocation on demand
- **Word Counting** [Lines 38-90](Task1/wordcount.c#L38-L90): Thread function with mutex protection
- **Thread Management** [Lines 173-191](Task1/wordcount.c#L173-L191): Dynamic thread creation and joining

### Compilation and Execution
```bash
cd Task1
gcc -pthread wordcount.c -o wordcount
./wordcount
# Enter file name when prompted
# Enter number of threads when prompted
# Output written to result.txt
```

---

## Task 2: Parallel Matrix Operations using OpenMP

### Description
Performs multiple matrix operations in parallel using OpenMP, including addition, subtraction, multiplication, transpose, and element-wise operations. OpenMP parallelism is applied across matrix rows for efficient CPU core utilization.

### Key Features
- **Dynamic Memory Allocation**: 2D matrices allocated with `malloc`
- **Matrix Operations**:
  - Addition and Subtraction (same-sized matrices)
  - Element-wise Multiplication and Division
  - Matrix Multiplication (standard)
  - Transpose (Aᵀ and Bᵀ)
- **OpenMP Parallelization**: Row-wise parallel loops
- **Thread Management**: Automatically adjusts threads to matrix dimensions
- **Error Handling**: Division by zero set to NaN, dimension mismatches reported
- **Output**: All results written to `Output.txt`

### Files
- `Task2/matrix.c` - Main program
- `Task2/MatData.txt` - Sample input file with matrices
- `Task2/Output.txt` - Results of all matrix operations
- `Task2/README.md` - Detailed documentation

### Key Implementation Details
- **File Reading** [Lines 12-35](Task2/matrix.c#L12-L35): CSV-format matrix reading
- **Memory Allocation** [Lines 23-31](Task2/matrix.c#L23-L31): Dynamic 2D array allocation
- **Matrix Operations** [Lines 46-189](Task2/matrix.c#L46-L189): All six operations with OpenMP parallelization
  - Addition [Lines 46-63](Task2/matrix.c#L46-L63)
  - Subtraction [Lines 65-82](Task2/matrix.c#L65-L82)
  - Matrix Multiplication [Lines 84-120](Task2/matrix.c#L84-L120)
  - Element-wise Division [Lines 122-148](Task2/matrix.c#L122-L148)
  - Element-wise Multiplication [Lines 150-167](Task2/matrix.c#L150-L167)
  - Transpose [Lines 169-189](Task2/matrix.c#L169-L189)

### Compilation and Execution
```bash
cd Task2
gcc -fopenmp matrix.c -o matrix
./matrix MatData.txt <number_of_threads>
# Example: ./matrix MatData.txt 4
# Output written to Output.txt
```

---

## Task 3: CUDA Password Cracker

### Description
GPU-accelerated brute-force password cracker that decrypts passwords encrypted using a fixed character-substitution algorithm. Demonstrates CUDA kernel programming, parallel search space decomposition, and atomic synchronization.

### Key Features
- **Password Format**:
  - Raw format: `[a-z][a-z][0-9][0-9]` (67,600 total combinations)
  - Encrypted format: 10-character output with character wrapping
- **CUDA Architecture**:
  - One CUDA block per encrypted password
  - Threads within block cooperatively search the password space
  - Each thread checks a strided subset of candidates
  - Early exit on successful match using atomic flags
- **Memory Management**:
  - Host memory for reading input file
  - GPU memory allocation proportional to password count
  - Safe data transfer between host and device
  - Proper deallocation of both CPU and GPU memory
- **Output**: Decrypted passwords written to `decrypted.txt`

### Files
- `Task3/PasswordCracking.cu` - CUDA password cracker
- `Task3/PasswordGeneratorToText.c` - Password generator utility
- `Task3/passwords.txt` - Encrypted passwords to crack
- `Task3/decrypted.txt` - Output with decrypted passwords
- `Task3/readme.md` - Detailed documentation

### Key Implementation Details
- **File Reading** [Lines 91-107](Task3/PasswordCracking.cu#L91-L107): Read encrypted passwords from file into host memory
- **GPU Memory Allocation** [Lines 109-118](Task3/PasswordCracking.cu#L109-L118): Allocate GPU arrays and transfer data
- **CUDA Kernel** [Lines 49-81](Task3/PasswordCracking.cu#L49-L81): Brute-force search with atomics
  - Encryption with `cudaCrypt()` device function
  - Comparison with `enc_equal()` device function
  - Atomic operations for race-condition prevention
- **Data Transfer Back** [Lines 120-121](Task3/PasswordCracking.cu#L120-L121): Copy results from GPU to host
- **Output Writing** [Lines 123-128](Task3/PasswordCracking.cu#L123-L128): Write decrypted passwords to file
- **Memory Deallocation** [Lines 130-136](Task3/PasswordCracking.cu#L130-L136): Free GPU and CPU memory

### Encryption Algorithm
| Position | Source Char | Operation |
|----------|-------------|-----------|
| 0-2      | raw[0]      | +2, -2, +1 |
| 3-5      | raw[1]      | +3, -3, -1 |
| 6-7      | raw[2]      | +2, -2 |
| 8-9      | raw[3]      | +4, -4 |

Characters wrap: letters in a-z, digits in 0-9

### Compilation and Execution
```bash
cd Task3
nvcc PasswordCracking.cu -o crackPasswords
./crackPasswords passwords.txt
# Output written to decrypted.txt
```

### Password Generator (Optional)
```bash
gcc PasswordGeneratorToText.c -o generatePassword
./generatePassword
# Enter number of passwords to generate
# Output written to passwords.txt
```

---

## Task 4: Sobel Edge Detection using CUDA

### Description
Implements Sobel edge detection using CUDA to process multiple PNG images in parallel on the GPU. Demonstrates image processing, GPU computation, and batch file handling.

### Key Features
- **Sobel Edge Detection**:
  - Uses two 3×3 convolution kernels (Gx for horizontal, Gy for vertical edges)
  - Calculates gradient magnitude: `√(Gx² + Gy²)`
  - Applies zero padding at image boundaries
- **Image Processing Pipeline**:
  - Read PNG images from directory
  - Convert RGBA to grayscale (luminosity method)
  - Process on GPU
  - Convert back to RGBA for output
- **CUDA Implementation**:
  - Kernel functions stored in device constant memory
  - 2D grid and block configuration (16×16 threads per block)
  - Efficient boundary handling with zero padding
- **Batch Processing**: Automatically processes all PNG files in a directory
- **Output**: Edge-detected images saved as `edges_<filename>.png`

### Files
- `Task4/sobel_edge.cu` - CUDA edge detection program
- `Task4/lodepng.h`, `lodepng.c`, `lodepng.cpp` - PNG encoding/decoding library
- `Task4/readme.md` - Detailed documentation

### Key Implementation Details
- **Image Reading** [Lines 84-95](Task4/sobel_edge.cu#L84-L95): Directory traversal, PNG file identification, image loading
- **GPU Memory Allocation** [Lines 116-120](Task4/sobel_edge.cu#L116-L120): Allocate GPU memory and transfer grayscale data
- **Sobel Kernel** [Lines 28-57](Task4/sobel_edge.cu#L28-L57): Edge detection with constant memory kernels
  - Gx kernel: `[-1 0 1; -2 0 2; -1 0 1]`
  - Gy kernel: `[-1 -2 -1; 0 0 0; 1 2 1]`
  - Gradient magnitude calculation
- **GPU to CPU Transfer** [Line 129](Task4/sobel_edge.cu#L129): Copy processed edges back to host
- **Output Image** [Lines 131-145](Task4/sobel_edge.cu#L131-L145): Convert to RGBA and save with PNG encoding
- **Memory Cleanup** [Lines 147-152](Task4/sobel_edge.cu#L147-L152): Free GPU and CPU memory, reset GPU

### Compilation and Execution
```bash
cd Task4
# Requires CUDA toolkit and lodepng library
nvcc sobel_edge.cu lodepng.cpp -o sobel_edge
./sobel_edge <image_directory>
# Example: ./sobel_edge .
# Output: edges_<filename>.png files created
```

---

## Compilation and Execution Summary

### Task 1 (Pthreads)
```bash
gcc -pthread Task1/wordcount.c -o Task1/wordcount
cd Task1 && ./wordcount
```

### Task 2 (OpenMP)
```bash
gcc -fopenmp Task2/matrix.c -o Task2/matrix
./Task2/matrix Task2/MatData.txt 4
```

### Task 3 (CUDA - Password Cracking)
```bash
nvcc Task3/PasswordCracking.cu -o Task3/crackPasswords
./Task3/crackPasswords Task3/passwords.txt
```

### Task 4 (CUDA - Edge Detection)
```bash
nvcc Task4/sobel_edge.cu Task4/lodepng.cpp -o Task4/sobel_edge
./Task4/sobel_edge Task4/
```

---

## Memory Management Summary

| Task | CPU Allocation | GPU Allocation | Synchronization |
|------|---|---|---|
| Task 1 | `malloc`/`free` | N/A | Mutex locks |
| Task 2 | `malloc`/`free` | N/A | OpenMP barriers |
| Task 3 | `malloc`/`free` + `calloc` | `cudaMalloc`/`cudaFree` | Atomic operations |
| Task 4 | `malloc`/`free` | `cudaMalloc`/`cudaFree` | GPU synchronization |

---

## Performance Characteristics

- **Task 1**: Performance scales with number of threads up to system core count
- **Task 2**: Optimal performance when threads ≤ matrix rows; handles load imbalance automatically
- **Task 3**: GPU acceleration scales with number of encrypted passwords; 67,600 search space per password
- **Task 4**: GPU acceleration significant for large images; batch processing improves overall throughput

---

## References

For detailed information about each task, refer to the individual README files:
- [Task 1 README](Task1/README.md)
- [Task 2 README](Task2/README.md)
- [Task 3 README](Task3/readme.md)
- [Task 4 README](Task4/readme.md)
