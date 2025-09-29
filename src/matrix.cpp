#include "matrix.h"
#include <iostream>
#include <iomanip>

/**
 * @brief Create a new matrix with specified dimensions
 * @param rows Number of rows (must be > 0)
 * @param cols Number of columns (must be > 0)
 * @return Matrix Newly created matrix with zero-initialized elements
 * @exception std::invalid_argument If rows or cols are not positive
 * @exception std::bad_alloc If memory allocation fails
 */
Matrix create_matrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Matrix dimensions must be positive integers");
    }

    Matrix mat;
    mat.rows = rows;
    mat.cols = cols;

    mat.data = new double*[rows];
    if (mat.data == nullptr) {
        throw std::bad_alloc();
    }

    for (int i = 0; i < rows; i++) {
        mat.data[i] = new double[cols];
        if (mat.data[i] == nullptr) {
            for (int j = 0; j < i; j++) {
                delete[] mat.data[j];
            }
            delete[] mat.data;
            throw std::bad_alloc();
        }

        for (int j = 0; j < cols; j++) {
            mat.data[i][j] = 0.0;
        }
    }

    return mat;
}

/**
 * @brief Free memory allocated for matrix
 * @param m Matrix to free
 * @note Prevents memory leaks and double-free errors
 */
void free_matrix(Matrix m) {
    if (m.data == nullptr) {
        return;
    }

    for (int i = 0; i < m.rows; i++) {
        if (m.data[i] != nullptr) {
            delete[] m.data[i];
            m.data[i] = nullptr;
        }
    }

    delete[] m.data;
    m.data = nullptr;
    m.rows = 0;
    m.cols = 0;
}

/**
 * @brief Add two matrices
 * @param a First matrix
 * @param b Second matrix
 * @return Matrix Result of matrix addition
 * @exception std::invalid_argument If matrix dimensions don't match
 */
Matrix matrix_add(Matrix a, Matrix b) {
    if (a.rows != b.rows || a.cols != b.cols) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }

    Matrix result = create_matrix(a.rows, a.cols);

    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            result.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }

    return result;
}
/**
 * @brief Calculate sum of all matrix elements
 * @param m Matrix
 * @return double Sum of elements
 */
double matrix_sum(Matrix m) {
    if (m.data == nullptr || m.rows <= 0 || m.cols <= 0) {
        return 0.0;
    }

    double sum = 0.0;
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            sum += m.data[i][j];
        }
    }
    return sum;
}
/**
 * @brief Multiply two matrices
 * @param a First matrix (M×N)
 * @param b Second matrix (N×K)
 * @return Matrix Result of matrix multiplication (M×K)
 * @exception std::invalid_argument If matrix dimensions are incompatible
 * @note Time complexity: O(M×N×K)
 */
Matrix matrix_multiply(Matrix a, Matrix b) {
    if (a.cols != b.rows) {
        throw std::invalid_argument("Matrix dimensions incompatible for multiplication");
    }

    Matrix result = create_matrix(a.rows, b.cols);

    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            result.data[i][j] = 0.0;
            for (int k = 0; k < a.cols; k++) {
                result.data[i][j] += a.data[i][k] * b.data[k][j];
            }
        }
    }

    return result;
}

/**
 * @brief Transpose a matrix
 * @param m Original matrix
 * @return Matrix Transposed matrix
 */
Matrix matrix_transpose(Matrix m) {
    Matrix result = create_matrix(m.cols, m.rows);

    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            result.data[j][i] = m.data[i][j];
        }
    }

    return result;
}

/**
 * @brief Print matrix to console with formatting
 * @param m Matrix to print
 */
void print_matrix(Matrix m) {
    if (m.data == nullptr || m.rows <= 0 || m.cols <= 0) {
        std::cout << "[Empty matrix]" << std::endl;
        return;
    }

    std::cout << std::fixed << std::setprecision(2);

    for (int i = 0; i < m.rows; i++) {
        std::cout << "[";
        for (int j = 0; j < m.cols; j++) {
            std::cout << std::setw(6) << m.data[i][j];
            if (j < m.cols - 1) {
                std::cout << " ";
            }
        }
        std::cout << "]" << std::endl;
    }
}

/**
 * @brief Create matrix from 1D array
 * @param data 1D array of data
 * @param rows Number of rows
 * @param cols Number of columns
 * @return Matrix Created matrix
 */
Matrix matrix_from_array(double* data, int rows, int cols) {
    Matrix result = create_matrix(rows, cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.data[i][j] = data[i * cols + j];
        }
    }

    return result;
    
}