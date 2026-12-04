# Sparse Image Data Representation System

## 1. Project Overview

The **Sparse Image Data Representation System** is a console-based project developed using the C programming language.

This project represents a grayscale image using a 2D array and converts it into a sparse matrix using Triplet Representation.

The main purpose of this project is to reduce unnecessary storage of zero values and demonstrate sparse matrix operations.

## 2. Objectives

- To understand the concept of Sparse Matrices.
- To represent an image using a 2D array.
- To convert a normal matrix into Triplet Representation.
- To perform transpose of a sparse matrix.
- To compare normal and sparse storage.

## 3. Technologies Used

- **Programming Language:** C
- **Concepts:** Arrays, Sparse Matrix, Transpose
- **Interface:** Console Based
- **Header File:** `stdio.h`

## 4. Features

1. **Enter Image:** Allows users to enter image dimensions and pixel values.
2. **Load Sample Image:** Loads a predefined 6 × 8 sample image.
3. **Show Normal Image:** Displays the complete image matrix.
4. **Show Sparse Representation:** Displays only non-zero values with their row and column positions.
5. **Transpose Image:** Performs transpose using sparse matrix representation.
6. **Storage Statistics:** Compares normal matrix storage with sparse representation.
7. **Exit:** Terminates the program.

## 5. Sparse Matrix Representation

A sparse matrix is a matrix that contains mostly zero elements.

Instead of storing all elements, this project stores only non-zero elements using Triplet Representation.

Each triplet contains:
- Row Number
- Column Number
- Value

The first row stores:
- Total number of rows
- Total number of columns
- Total number of non-zero elements

## 6. Project Functions

| Function | Description |
|---|---|
| `readImage()` | Takes image input from the user. |
| `loadSample()` | Loads a predefined sample image. |
| `makeSparse()` | Converts the image into sparse representation. |
| `showImage()` | Displays the original image matrix. |
| `showSparse()` | Displays the sparse matrix. |
| `transposeSparse()` | Performs sparse matrix transpose. |
| `showStats()` | Displays storage comparison. |
| `main()` | Controls the complete program. |

## 7. How to Run the Project

**Step 1:** Save the source code as `sparse_image.c`.

**Step 2:** Compile the program using GCC:

```bash
gcc sparse_image.c -o sparse_image
```

**Step 3:** Run the program:

```bash
./sparse_image
```

For Windows:

```bash
sparse_image.exe
```

## 8. Sample Input

```text
Enter choice: 1
Enter rows: 3
Enter cols: 3

123 213 122
128 245 0
0 0 255
```

## 9. Expected Sparse Representation

```text
Row   Col   Value
3     3     7
0     0     123
0     1     213
0     2     122
1     0     128
1     1     245
2     2     255
```

## 10. Conclusion

This project demonstrates how a normal image matrix can be converted into sparse matrix representation using arrays in C.

It helps understand how non-zero elements are stored efficiently and how transpose operations are performed on sparse matrices.

The project provides practical knowledge of 2D arrays, sparse matrices, triplet representation and matrix operations.
