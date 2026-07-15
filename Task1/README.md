# Word Occurrence Counting using Pthreads

## Module Information
**Module**: 6CS005 – High Performance Computing  
**Task**: Task 1 – Word Occurrence Counting using Multithreading  
**Student Name**: Rojin Singh Mahat  
**University ID**: 2417733  
**Course Code**: 6CS005  
**Submission Date**: 2025/12/19

---

## Table of Contents
1. Introduction  
2. Problem Description  
3. Solution Overview  
4. Multithreading Approach  
5. Synchronisation Strategy  
6. Input and Output  
7. How to Compile and Run  

---

## 1. Introduction
This task involves counting the frequency of words in a text file using multithreading with the Pthread library. The workload is divided across multiple threads to improve performance while ensuring correct and safe access to shared data.

---

## 2. Problem Description
The program reads a text file provided by the user and counts how many times each word appears. The user specifies the number of threads to use at runtime. The final word frequencies are sorted and written to an output file.

---

## 3. Solution Overview
The solution first reads and cleans the input file by extracting only alphanumeric words and converting them to lowercase. The words are stored in a dynamically allocated array. Multiple threads are then created to process distinct portions of the word array.

Each thread updates a shared word-frequency map, and a mutex is used to ensure thread-safe access. After all threads complete execution, the results are merged and sorted by frequency. All dynamically allocated memory for words and counts is freed after program execution.

---

## 4. Multithreading Approach
The total number of words is divided evenly among the specified number of threads. Each thread processes a range of indices from the word array. The last thread handles any remaining words to ensure all data is processed. This ensures that all words are processed even if the total number of words isn’t evenly divisible by the number of threads.

This approach provides dynamic slicing and balanced workload distribution.

---

## 5. Synchronisation Strategy
A mutex lock is used to protect the shared word map. This ensures that only one thread at a time can update the word counts, preventing race conditions and data corruption.

---

## 6. Input and Output
- **Input:** A text file specified by the user that is in the same directory as the executable file. For example:
![image of the input file](image.png)
*Figure 1: Input file used during execution*

- **Output:** A file named `result.txt` containing each word and its frequency of occurrence, sorted by frequency.
- **Screenshot:**
![alt text](image-2.png)
*Figure 2: Sample output in result.txt*

Words are defined as contiguous alphanumeric sequences; punctuation and symbols are ignored.

---

## 7. How to Compile and Run

```bash
gcc -pthread wordcount.c -o wordcount
./wordcount
```
Here you will be prompted to enter the file name. Simply enter the file name for which you want to count word frequencies. Then, you'll be prompted to enter the number of threads you'd like to use, enter the appropriate number of threads and then the program will print ‘The output is written in result.txt,’ which will be saved in the same folder as the executable.
![alt text](image-1.png)
*Figure 3: sample compile and run*