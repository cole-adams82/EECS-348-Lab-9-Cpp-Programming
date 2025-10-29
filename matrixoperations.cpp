/*
 * EECS 348 – Software Engineering I
 * Lab 9: C++ Programming
 * File: matrixoperations.cpp
 * Author: Cole Adams
 * 
 * Description:
 *  This program reads in two NxN matrices from a file and performs basic matrix operations:
 *  1. Adding matrices (A + B)
 *  2. Multiplying matrices (AB)
 *  3. Summing main and secondary diagonals
 *  4. Swapping rows and columns
 *  5. Updating specific matrix elements
 *
 * The program validates input and prints all results.
 */

#include <iostream> // Input/output (std::cout, std::cin).
#include <vector>   // Representing matrices (std::vector).
#include <cstddef>  // Storing row and column sizes (std::size_t).
#include <iomanip>  // Formatting output (std::setw, std::setfill).
#include <fstream>  // Reading from files (std::ifstream).
#include <string>   // Working with strings (std::string).
#include <utility>  // Returning matrix dimensions easily (std::pair).

// Helper for representing matrices as vectors of vectors of integers.
using Matrix = std::vector<std::vector<int>>;

// Helper for formating output cleanly.
#define HEADER(str) std::string(5, '=') + " " + str + " " + std::string(5, '=')

// Helper for finding the dimensions of a matrix.
// std::pair was introduced to me by ChatGPT.
// std::size_t was also introduced to me by ChatGPT for handling sizes properly.
std::pair<std::size_t, std::size_t> dimensions(const Matrix& A) {
    if (A.empty()) return {0, 0};   // Handle empty matrices as being 0x0.
    return {A.size(), A[0].size()}; // Return the MxN dimensions as a pair.
}

// Helper for confirming that a matrix has consistent row/column lengths.
bool isRectangular(const Matrix& A) {
    if (A.empty()) return true;     // We'll consider an empty matrix to be rectangular; however, our input will assume M = N > 0.
    const std::size_t cols = A[0].size();
    for (const auto& row : A) {     // Compare each row lenght to the first. Inconsistent size -> return false.
        if (row.size() != cols) return false;
    }
    return true;                    // All rows have equal length.
}

// addMatrices helper that confirms matrices A and B have equal dimensions.
bool sameDimensions(const Matrix& A, const Matrix& B) {
    if (!isRectangular(A) || !isRectangular(B)) {   // Verify that the matrices are valid.
        std::cout << "Error: Matrix is not rectangular.\n";
        return false;
    }
    
    // Find the dimensions for both A and B.
    auto [rowsA, colsA] = dimensions(A);
    auto [rowsB, colsB] = dimensions(B);

    // Returns true if the rows and columns are equal between A and B.
    return rowsA == rowsB && colsA == colsB;
}

// multiplyMatrices helper that confirms matrices A and B can be multiplied.
// That is, A's columns is equal to B's rows.
bool isMultipliable(const Matrix& A, const Matrix& B) {
    if (!isRectangular(A) || !isRectangular(B)) {   // Verify that the matrices are valid.
        std::cout << "Error: Matrix is not rectangular.\n";
        return false;
    }
    
    // Find the dimensions for A and B.
    auto [rowsA, colsA] = dimensions(A);
    auto [rowsB, colsB] = dimensions(B);
    
    // Returns true if number of columns in A equals the number of rows in B.
    return colsA == rowsB;
}

// Helper for printing a matrix with consistent, aligned columns.
void printMatrix(const Matrix& A) {
    if (A.empty()) {
        std::cout << "[Empty matrix]\n";    // Unique output if the dimensions are ever 0x0. Assumed not allowed per lab instructions.
        return;
    }
    
    // std::setw and std::setfill was introduced to me by ChatGPT as methods for formatting strings.
    for (const auto& row : A) {
        for (const int& elem : row) {
            // Displays each element from a row in the format 0001, 0002, etc...
            std::cout << std::setw(4) << std::setfill('0') << elem << ' ';
            // Displays each row on a new line.
        }
        std::cout << '\n';
    }

    std::cout << std::setfill(' '); // Resets the setting for std::setfill. Not necessary, but could be nice.
    return;
}

// Add two matrices and print the result.
// Matrices are added element-wise: C[i][j] = A[i][j] + B[i][j].
int addMatrices(const Matrix& A, const Matrix& B) {
    // Check if the dimensions do not match, in which case we cannot add.
    if (!sameDimensions(A, B)) {
        std::cout << "Error: Matrices must have the same dimensions.\n";
        return 1;
    }
    
    // Find the dimensions for one of the matrices.
    // We know by this point that the dimensions for A and B match, so either work.
    auto [rows, cols] = dimensions(A);

    // Initialize an empty matrix.
    Matrix out;
    out.assign(rows, std::vector<int>(cols, 0));

    // Fill each element in the result matrix the sum of A[i][j] + B[i][j].
    for (std::size_t i = 0; i < rows; i++) {
        for (std::size_t j = 0; j < cols; j++) {
            out[i][j] = A[i][j] + B[i][j];
        }
    }

    // Print the result for the user.
    std::cout << "Result of matrix addition:\n";
    printMatrix(out);
    return 0;
}

// Multiply two matrices (AB) and print the result.
// Matrix multiplication is defined only when A's columns = B's rows.
int multiplyMatrices(const Matrix& A, const Matrix& B) {
    // Verify that A and B can be multiplied.
    if (!isMultipliable(A, B)) {
        std::cout << "Error: Matrices cannot be multiplied.";
        return 1;
    }
    
    // Find the dimensions for A and B.
    auto [rowsA, colsA] = dimensions(A);
    auto [rowsB, colsB] = dimensions(B);

    // Initialize an empty matrix for the result.
    Matrix out;
    out.assign(rowsA, std::vector<int>(colsB, 0));

    // Along each row of A and column of B, multiply the elements at k and add it to the sum.
    // After traversing the entire row/column, set the corresponding element of the result matrix to the sum.
    for (std::size_t i = 0; i < rowsA; i++) {
        for (std::size_t j = 0; j < colsB; j++) {
            int sum = 0;
            for (std::size_t k = 0; k < colsA; k++) {
                sum += A[i][k] * B[k][j];
            }
            out[i][j] = sum;
        }
    }

    // Print the result matrix for the user.
    std::cout << "Result of matrix multiplication:\n";
    printMatrix(out);
    return 0;
}

// Calculates and prints the main diagonal sum and secondary diagonal sum of a matrix.
// Matrix must be a square matrix.
int sumDiagonals(const Matrix& A) {
    // Verify the matrix is rectangular.
    if (!isRectangular(A)) {
        std::cout << "Error: Matrix is not rectangular.\n";
        return 1;
    }

    // Furthermore, verify the matrix is a square matrix (rows = columns).
    auto [rows, cols] = dimensions(A);
    if (rows != cols) {
        std::cout << "Error: Matrix must be square to have diagonals.\n";
        return 2;
    }

    // Initialize result variables for the sums.
    int mainSum = 0;
    int secondarySum = 0;

    // Iterate along both diagonals at the same time and add their subtotal to the result.
    for (std::size_t i = 0; i < rows; i++) {
        mainSum += A[i][i];
        secondarySum += A[i][rows - 1 - i];
    }

    // Print the resulting sums for the user.
    std::cout << "Main diagonal sum: " << mainSum << "\n";
    std::cout << "Secondary diagonal sum: " << secondarySum << "\n";
    return 0;
}


// Swaps all elements of row r1 and r2 in a matrix A if r1 and r2 are within range.
int swapRows(const Matrix& A, int r1, int r2) {
    // Check if the matrix is valid (rectangular).
    if (!isRectangular(A)) {
        std::cout << "Error: Matrix is not rectangular.\n";
        return 1;
    }

    // Store the dimensions of A.
    auto [rows, cols] = dimensions(A);

    // Check if the matrix is empty before accessing any indices (not necessary, but nice to have).
    // Cannot swap rows if there are no rows.
    if (rows == 0 || cols == 0) {
        std::cout << "Error: Matrix is empty.\n";
        return 2;
    }

    // Verify that the row indices are within the range of A.
    if (r1 < 0 || r2 < 0 || r1 >= static_cast<int>(rows) || r2 >= static_cast<int>(rows)) {
        std::cout << "Error: Row index out of range.\n";
        return 3;
    }

    // Initialize a result matrix.
    Matrix result = A;

    // Swap each row and its elements utilizing a temporary variable.
    std::vector<int> temp = result[r1];
    result[r1] = result[r2];
    result[r2] = temp;

    // Print the resulting matrix for the user.
    std::cout << "Matrix after swapping rows " << r1 << " and " << r2 << ":\n";
    printMatrix(result);
    return 0;
}

// Swaps all elements of column c1 and c2 in a matrix A if c1 and c2 are within range.
int swapCols(const Matrix& A, int c1, int c2) {
    // Check if the matrix is valid (rectangular).
    if (!isRectangular(A)) {
        std::cout << "Error: Matrix is not rectangular.\n";
        return 1;
    }

    // Store the dimensions of A.
    auto [rows, cols] = dimensions(A);
    
    // Check if the matrix is empty before accessing any indices.
    // Cannot swap columns if no columns exist.
    if (rows == 0 || cols == 0) {
        std::cout << "Error: Matrix is empty.\n";
        return 2;
    }

    // Verify that the column indices are within the range of A.
    if (c1 < 0 || c2 < 0 || c1 >= static_cast<int>(cols) || c2 >= static_cast<int>(cols)) {
        std::cout << "Error: Column index out of range.\n";
        return 3;
    }

    // Initialize a result matrix.
    Matrix result = A;

    // Iterate through each row in A and swap the elements in the swapped columns.
    for (std::size_t i = 0; i < rows; i++) {
        int temp = result[i][c1];
        result[i][c1] = result[i][c2];
        result[i][c2] = temp;
    }

    // Print the resulting matrix for the user.
    std::cout << "Matrix after swapping columns " << c1 << " and " << c2 << ":\n";
    printMatrix(result);
    return 0;
}

// Changes an element at the index (r, c) if it is within the range of A.
int updateMatrix(const Matrix& A, int r, int c, int newElem) {
    // Verify that A is a valid, rectangular matrix.
    if (!isRectangular(A)) {
        std::cout << "Error: Matrix is not rectangular.\n";
        return 1;
    }

    // Find the dimensions of A.
    auto [rows, cols] = dimensions(A);

    // Check if the matrix A is empty.
    // Cannot change an element from A if no elements exist.
    if (rows == 0 || cols == 0) {
        std::cout << "Error: Matrix is empty.\n";
        return 2;
    }

    // Verify that the index (r, c) is within the range of A.
    if (r < 0 || c < 0 || r >= static_cast<int>(rows) || c >= static_cast<int>(cols)) {
        std::cout << "Error: Index out of range.\n";
        return 3;
    }

    // Copy A to a new, result matrix and reassign the element at (r, c).
    Matrix result = A;
    result[r][c] = newElem;

    // Print the new matrix for the user.
    std::cout << "Matrix after updating element at (" << r << ", " << c << ") to " << newElem << ":\n";
    printMatrix(result);
    return 0;
}

/* Finds a file by the given filename and converts its contents to two matrices
 * if its contents are properly formatted. An example of proper formatting is:
 * 4
 * 01 02 03 04
 * 05 06 07 08
 * 09 10 11 12
 * 13 14 15 16
 * 13 14 15 16
 * 09 10 11 12
 * 05 06 07 08
 * 01 02 03 04
 * Where the first row contains a single, positive integer representing the size N
 * of both NxN matrices. Prints the matrices back to the user once converted.
 */
int readMatricesFromFile(const std::string& filename, Matrix& A, Matrix& B) {
    // Find the input file.
    std::ifstream file(filename);

    // If the input file cannot be found, or there is some other problem, inform the user.
    if (!file) {
        std::cout << "Error: Cannot open file.\n";
        return 1;
    }

    // Find the size N of the square matrices NxN and check if it properly formatted and a positive integer.
    int N;
    if (!(file >> N) || N <= 0) {
        std::cout << "Error: Invalid matrix size.\n";
        file.close();
        return 2;
    }

    // Initialize the size of the matrices A and B given the input N.
    A.assign(N, std::vector<int>(N, 0));
    B.assign(N, std::vector<int>(N, 0));

    // Parse each following integer in the file to fill matrix A.
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            file >> A[i][j];
    
    // Parse each following integer in the file to also fill matrix B.
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            file >> B[i][j];
    
    // If any error was encountered when filling the elements of either matrix,
    // print an error message informing the user, close the file, then return 3 to
    // indicate there was a problem reading the file.
    if (!file) {
        std::cout << "Error: File has improperly formatted matrix.\n";
        file.close();
        return 3;
    }

    // Close the file. Not necessary here, but good practice.
    file.close();

    // Print the matrices back to the user so they can confirm the input is correct
    // and compare with future results and calculations.
    std::cout << HEADER("Matrix A") << "\n";
    printMatrix(A);
    std::cout << "\n";
    std::cout << HEADER("Matrix B") << "\n";
    printMatrix(B);
    std::cout << "\n";

    return 0;   // Reading the file was a success -> return 0.
}

// Program entry point.
int main(void) {
    // Initialize variables for both matrices and the filename.
    Matrix A, B;
    std::string filename;

    // Prompt the user for the filename with the extension.
    std::cout << "Enter input filename (include .txt): ";
    std::cin >> filename;
    std::cout << "\n";

    // Attempt to read the file. If an error has occurred, inform the user and end the program.
    if (readMatricesFromFile(filename, A, B)) {
        std::cout << "Failed to read matrices file. Ending program...\n";
        return 1;
    }

    // Section for the addMatrices function. Prints results.
    std::cout << HEADER("ADDING MATRICES (A + B)") << "\n";
    addMatrices(A, B);
    std::cout << "\n";

    // Section for the multiplyMatrices function. Prints results.
    std::cout << HEADER("MULTIPLYING MATRICES (AB)") << "\n";
    multiplyMatrices(A, B);
    std::cout << "\n";

    // Section for the diagonal sums function. Prints both results.
    std::cout << HEADER("SUMMING DIAGONALS (First Matrix; Matrix A)") << "\n";
    sumDiagonals(A);
    std::cout << "\n";

    // Section for the swapping rows function. Asks the user for rows r1 and r2 to swap.
    // Prints the input and result, or an error message if the matrix or indices are invalid.
    std::cout << HEADER("SWAPPING ROWS (Matrix A)") << "\n";
    int r1, r2;
    std::cout << "Enter r1: ";
    std::cin >> r1;
    std::cout << "Enter r2: ";
    std::cin >> r2;
    std::cout << "\n";

    std::cout << "Original matrix:\n";
    printMatrix(A);
    std::cout << "\n";
    swapRows(A, r1, r2);
    std::cout << "\n";

    // Section for the swapping columns function. Asks the user for columns c1 and c2 to swap.
    // Prints the input and result, or an error message if the matrix or indices are invalid.
    std::cout << HEADER("SWAPPING COLUMNS (Matrix A)") << "\n";
    int c1, c2;
    std::cout << "Enter c1: ";
    std::cin >> c1;
    std::cout << "Enter c2: ";
    std::cin >> c2;
    std::cout << "\n";

    std::cout << "Original matrix:\n";
    printMatrix(A);
    std::cout << "\n";
    swapCols(A, c1, c2);
    std::cout << "\n";

    // Section for the update matrix element function. Asks the user for index (r, c) and a
    // new element. Prints the input and result, or an error message if the matrix or indices are invalid.
    std::cout << HEADER("UPDATE MATRIX (Matrix A)") << "\n";
    int r, c, newElem;
    std::cout << "Enter row index: ";
    std::cin >> r;
    std::cout << "Enter column index: ";
    std::cin >> c;
    std::cout << "Enter new element: ";
    std::cin >> newElem;
    std::cout << "\n";

    std::cout << "Original matrix:\n";
    printMatrix(A);
    std::cout << "\n";
    updateMatrix(A, r, c, newElem);
    std::cout << "\n";

    // Progam has run successfully. End and return 0.
    std::cout << "Program complete. Ending...\n";
    return 0;
}