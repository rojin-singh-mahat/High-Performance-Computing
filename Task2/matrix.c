#include <stdio.h>
#include <omp.h>
#include <stdlib.h>
#include <math.h>

typedef struct
{ // for keeping matrix data
    int rows;
    int columns;
    double **data;
} Matrix;

Matrix readMatrix(FILE *fptr)
{ // reads and stores matrix data
    Matrix m;
    int i, j;

    if (fscanf(fptr, "%d,%d", &m.rows, &m.columns) != 2)
    {
        m.rows = 0; // failure
        return m;
    }

    m.data = malloc(m.rows * sizeof(double *));
    for (int i = 0; i < m.rows; i++)
    {
        m.data[i] = malloc(m.columns * sizeof(double));
        for (int j = 0; j < m.columns; j++)
        {
            if (fscanf(fptr, "%lf,", &m.data[i][j]) != 1)
            {
                m.rows = 0;
                return m;
            }
        }
    }
    return m;
}

void freeMatrix(Matrix m)
{ // frees allocated memory of the matrixes
    for (int i = 0; i < m.rows; i++)
        free(m.data[i]);
    free(m.data);
}

// matrix operations
Matrix add(Matrix A, Matrix B, int numberOfThreads)
{
    Matrix C = {A.rows, A.columns, NULL};

    if (A.rows != B.rows || A.columns != B.columns)
        return C;

    C.data = malloc(C.rows * sizeof(double *));
    for (int i = 0; i < C.rows; i++)
        C.data[i] = malloc(C.columns * sizeof(double));

    int threadsToUse = numberOfThreads;
    if (threadsToUse > C.rows)
        threadsToUse = C.rows;

#pragma omp parallel for num_threads(threadsToUse)
    for (int i = 0; i < C.rows; i++)
        for (int j = 0; j < C.columns; j++)
            C.data[i][j] = A.data[i][j] + B.data[i][j];

    return C;
}

Matrix sub(Matrix A, Matrix B, int numberOfThreads)
{
    Matrix C = {A.rows, A.columns, NULL};

    if (A.rows != B.rows || A.columns != B.columns)
        return C;

    C.data = malloc(C.rows * sizeof(double *));
    for (int i = 0; i < C.rows; i++)
        C.data[i] = malloc(C.columns * sizeof(double));

    int threadsToUse = numberOfThreads;
    if (threadsToUse > C.rows)
        threadsToUse = C.rows;

#pragma omp parallel for num_threads(threadsToUse)
    for (int i = 0; i < C.rows; i++)
        for (int j = 0; j < C.columns; j++)
            C.data[i][j] = A.data[i][j] - B.data[i][j];

    return C;
}

Matrix prod(Matrix A, Matrix B, int numberOfThreads)
{
    Matrix C = {A.rows, B.columns, NULL};

    if (A.columns != B.rows)
        return C;

    C.data = malloc(C.rows * sizeof(double *));
    for (int i = 0; i < C.rows; i++)
    {
        C.data[i] = malloc(C.columns * sizeof(double));
    }
    int threadsToUse = numberOfThreads;
    if (threadsToUse > C.rows)
        threadsToUse = C.rows;

#pragma omp parallel for num_threads(threadsToUse)
    for (int i = 0; i < C.rows; i++)
    {
        for (int j = 0; j < C.columns; j++)
        {
            // first make a 0 matrix
            C.data[i][j] = 0;
            // fill the values
            for (int k = 0; k < A.columns; k++)
            {
                C.data[i][j] += A.data[i][k] * B.data[k][j];
            }
        }
    }
    return C;
}

Matrix elemDiv(Matrix A, Matrix B, int numberOfThreads)
{
    Matrix C = {A.rows, A.columns, NULL};

    if (A.rows != B.rows || A.columns != B.columns)
        return C;

    C.data = malloc(C.rows * sizeof(double *));
    for (int i = 0; i < C.rows; i++)
        C.data[i] = malloc(C.columns * sizeof(double));

    int threadsToUse = numberOfThreads;
    if (threadsToUse > C.rows)
        threadsToUse = C.rows;

#pragma omp parallel for num_threads(threadsToUse)
    for (int i = 0; i < C.rows; i++)
        for (int j = 0; j < C.columns; j++)
            if (B.data[i][j] == 0)
            {
                C.data[i][j] = NAN;
            }
            else
            {
                C.data[i][j] = A.data[i][j] / B.data[i][j];
            }

    return C;
}

Matrix elemProd(Matrix A, Matrix B, int numberOfThreads)
{
    Matrix C = {A.rows, A.columns, NULL};

    if (A.rows != B.rows || A.columns != B.columns)
        return C;

    C.data = malloc(C.rows * sizeof(double *));
    for (int i = 0; i < C.rows; i++)
        C.data[i] = malloc(C.columns * sizeof(double));

    int threadsToUse = numberOfThreads;
    if (threadsToUse > C.rows)
        threadsToUse = C.rows;

#pragma omp parallel for num_threads(threadsToUse)
    for (int i = 0; i < C.rows; i++)
        for (int j = 0; j < C.columns; j++)
            C.data[i][j] = A.data[i][j] * B.data[i][j];

    return C;
}

Matrix transpose(Matrix A, int numberOfThreads)
{
    Matrix C = {A.columns, A.rows, NULL};

    C.data = malloc(C.rows * sizeof(double *));
    for (int i = 0; i < C.rows; i++)
        C.data[i] = malloc(C.columns * sizeof(double));

    int threadsToUse = numberOfThreads;
    if (threadsToUse > C.rows)
        threadsToUse = C.rows;

#pragma omp parallel for num_threads(threadsToUse)
    for (int i = 0; i < C.rows; i++)
        for (int j = 0; j < C.columns; j++)
            C.data[i][j] = A.data[j][i];

    return C;
}
int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        fprintf(stderr, "Usage: %s <inputfile> <threads>\n", argv[0]);
        return 1;
    }

    unsigned int numberOfThreads = atoi(argv[2]);
    if (numberOfThreads < 1)
        numberOfThreads = 1;
    FILE *input = fopen(argv[1], "r");
    if (!input)
    {
        fprintf(stderr, "Error: Could not open file %s\n", argv[1]);
        return 1;
    }
    FILE *output = fopen("Output.txt", "w");
    if (!output)
    {
        fprintf(stderr, "Error: Cannot create Output.txt");
        fclose(input);
        return 1;
    }
    while (1)
    {
        Matrix A = readMatrix(input);
        if (A.rows == 0)
            break; // no more matrix

        Matrix B = readMatrix(input);
        if (B.rows == 0)
        {
            freeMatrix(A);
            break;
        }

        // add
        Matrix C = add(A, B, numberOfThreads);
        if (C.data != NULL)
        {
            fprintf(output, "Addition (%d,%d):\n", C.rows, C.columns);
            for (int i = 0; i < C.rows; i++)
            {
                for (int j = 0; j < C.columns; j++)
                {
                    fprintf(output, "%.2lf ", C.data[i][j]);
                }
                fprintf(output, "\n");
            }
            fprintf(output, "\n");
            freeMatrix(C);
        }
        else
        {
            fprintf(output, "Addition cannot be done (different sizes)\n");
        }

        // subtract
        C = sub(A, B, numberOfThreads);
        if (C.data != NULL)
        {
            fprintf(output, "Subtraction (%d,%d):\n", C.rows, C.columns);
            for (int i = 0; i < C.rows; i++)
            {
                for (int j = 0; j < C.columns; j++)
                {
                    fprintf(output, "%.2lf ", C.data[i][j]);
                }
                fprintf(output, "\n");
            }
            fprintf(output, "\n");
            freeMatrix(C);
        }
        else
        {
            fprintf(output, "Subtraction cannot be done (different sizes)\n");
        }

        // element-wise multiplication
        C = elemProd(A, B, numberOfThreads);
        if (C.data != NULL)
        {
            fprintf(output, "Element-by-element Multiplication (%d,%d):\n", C.rows, C.columns);
            for (int i = 0; i < C.rows; i++)
            {
                for (int j = 0; j < C.columns; j++)
                {
                    fprintf(output, "%.2lf ", C.data[i][j]);
                }
                fprintf(output, "\n");
            }
            fprintf(output, "\n");
            freeMatrix(C);
        }
        else
        {
            fprintf(output, "Element-by-element Multiplication cannot be done (different sizes)\n");
        }

        // element-wise division
        C = elemDiv(A, B, numberOfThreads);
        if (C.data != NULL)
        {
            fprintf(output, "Element-by-element Division (%d,%d):\n", C.rows, C.columns);
            for (int i = 0; i < C.rows; i++)
            {
                for (int j = 0; j < C.columns; j++)
                {
                    fprintf(output, "%.2lf ", C.data[i][j]);
                }
                fprintf(output, "\n");
            }
            fprintf(output, "\n");
            freeMatrix(C);
        }
        else
        {
            fprintf(output, "Element-by-element Division cannot be done (different sizes)\n");
        }

        // transpose of A
        C = transpose(A, numberOfThreads);
        fprintf(output, "Transpose of A (%d,%d):\n", C.rows, C.columns);
        for (int i = 0; i < C.rows; i++)
        {
            for (int j = 0; j < C.columns; j++)
            {
                fprintf(output, "%.2lf ", C.data[i][j]);
            }
            fprintf(output, "\n");
        }
        fprintf(output, "\n");
        freeMatrix(C);

        // transpose of B
        C = transpose(B, numberOfThreads);
        fprintf(output, "Transpose of B (%d,%d):\n", C.rows, C.columns);
        for (int i = 0; i < C.rows; i++)
        {
            for (int j = 0; j < C.columns; j++)
            {
                fprintf(output, "%.2lf ", C.data[i][j]);
            }
            fprintf(output, "\n");
        }
        fprintf(output, "\n");
        freeMatrix(C);

        // Matrix multiplication
        C = prod(A, B, numberOfThreads);
        if (C.data != NULL)
        {
            fprintf(output, "Matrix multiplication (%d,%d):\n", C.rows, C.columns);
            for (int i = 0; i < C.rows; i++)
            {
                for (int j = 0; j < C.columns; j++)
                {
                    fprintf(output, "%.2lf ", C.data[i][j]);
                }
                fprintf(output, "\n");
            }
            fprintf(output, "\n");
            freeMatrix(C);
        }
        else
        {
            fprintf(output, "Matrix multiplication cannot be done (A.columns != B.rows)\n");
        }

        fprintf(output, "\n");
        static int pair = 1;
        fprintf(output, "===== Matrix Pair %d =====\n", pair++);
        fprintf(output, "\n");

        freeMatrix(A);
        freeMatrix(B);
    }

    fclose(input);
    fclose(output);

    return 0;
}