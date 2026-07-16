# Parallel Matrix Operations using OpenMP

## Module Information
**Module**: 6CS005 – High Performance Computing  
**Task**: Task 2 – Parallel Matrix Operations using OpenMP  
**Student Name**: Rojin Singh Mahat  
**University ID**: 2417733  
**Course Code**: 6CS005  
**Submission Date**: 2025/12/19

---

## Table of Contents
1. Introduction  
2. Problem Description  
3. Solution Overview  
4. Parallelisation Approach  
5. Handling Edge Cases  
6. Input and Output  
7. How to Compile and Run  

---

## 1. Introduction
This task involves performing multiple matrix operations in parallel using OpenMP to improve computation efficiency. The operations include matrix addition, subtraction, element-wise multiplication/division, transpose, and standard matrix multiplication. Parallelism is applied across rows to efficiently utilize multiple CPU cores.

---

## 2. Problem Description
The program reads matrices from an input file and performs various operations, writing the results to an output file. Users specify the number of threads to use at runtime. The program automatically adjusts the number of threads to the relevant dimension (e.g., the number of rows) to avoid oversubscription.

The program also checks whether operations are valid based on matrix dimensions (e.g., addition and subtraction require same-sized matrices, matrix multiplication requires compatible dimensions).

---

## 3. Solution Overview
1. **Matrix Reading:** The program reads matrices from a file. Each matrix is stored dynamically in memory.  
2. **Matrix Operations:** The following operations are implemented:
   - Addition  
   - Subtraction  
   - Element-wise Multiplication  
   - Element-wise Division (handles division by zero)  
   - Transpose  
   - Matrix Multiplication  
3. **Dynamic Thread Allocation:** The program caps the number of threads to the maximum relevant dimension (number of rows) for each operation.  
4. **Output:** Results for each operation are written to `Output.txt`. If an operation is invalid, an appropriate error message is included.  

---

## 4. Parallelisation Approach
- **Row-wise Parallelism:** OpenMP is used to parallelize loops over matrix rows. Each thread handles a portion of rows independently.  
- **Thread Limiting:** If the user requests more threads than the number of rows, the actual threads used are capped at the row count.  
- **Efficiency:** This approach balances workload evenly across threads and ensures all rows are processed even if the total number of rows is not divisible by the number of threads.

---

## 5. Handling Edge Cases
- **Dimension Mismatch:** Operations such as addition, subtraction, or element-wise operations are only performed if matrices have the same dimensions. Matrix multiplication is only performed if the number of columns in the first matrix matches the number of rows in the second matrix.  
- **Division by Zero:** For element-wise division, if any element in the divisor matrix is zero, the corresponding element in the result matrix is set to `NaN`.  

---

## 6. Input and Output
- **Input:** A text file containing matrices in the following format:
```
rows,columns
val1,val2,...,valN
...
```
![Image of matrices.txt](image.png)
*Figure 1: example input file*
- **Output:** A file named `Output.txt` containing the results of all valid operations, with headers indicating the operation and dimensions. Invalid operations include an explanatory message.  
- **Screenshot:** ![Image of output.txt](image-1.png)
*Figure 2: A screenshot of the `Output.txt` showing results of each operation.*

---

## 7. How to Compile and Run

```bash
gcc -fopenmp matrix.c -o matrix
./matrix MatData.txt <number_of_threads>
```
Replace <number_of_threads> with the number of threads you want to use.

**Sample Execution**:
![alt text](image-2.png)
*Figure 3: Example of Program compilation and execution.*