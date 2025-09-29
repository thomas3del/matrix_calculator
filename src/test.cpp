#include "matrix.h"
#include <iostream>
#include <cassert>

void test_matrix_creation() {
    std::cout << "Testing matrix creation..." << std::endl;
    Matrix m = create_matrix(2, 3);
    assert(m.rows == 2);
    assert(m.cols == 3);
    assert(m.data != nullptr);
    free_matrix(m);
    std::cout << "Matrix creation test passed!" << std::endl;
}

void test_matrix_addition() {
    std::cout << "Testing matrix addition..." << std::endl;
    Matrix A = create_matrix(2, 2);
    Matrix B = create_matrix(2, 2);

    A.data[0][0] = 1; A.data[0][1] = 2;
    A.data[1][0] = 3; A.data[1][1] = 4;

    B.data[0][0] = 5; B.data[0][1] = 6;
    B.data[1][0] = 7; B.data[1][1] = 8;

    Matrix result = matrix_add(A, B);
    assert(result.data[0][0] == 6);
    assert(result.data[0][1] == 8);
    assert(result.data[1][0] == 10);
    assert(result.data[1][1] == 12);

    free_matrix(A);
    free_matrix(B);
    free_matrix(result);
    std::cout << "Matrix addition test passed!" << std::endl;
}

void test_matrix_multiplication() {
    std::cout << "Testing matrix multiplication..." << std::endl;
    Matrix A = create_matrix(2, 2);
    Matrix B = create_matrix(2, 2);

    A.data[0][0] = 1; A.data[0][1] = 2;
    A.data[1][0] = 3; A.data[1][1] = 4;

    B.data[0][0] = 5; B.data[0][1] = 6;
    B.data[1][0] = 7; B.data[1][1] = 8;

    Matrix result = matrix_multiply(A, B);
    assert(result.data[0][0] == 19);
    assert(result.data[0][1] == 22);
    assert(result.data[1][0] == 43);
    assert(result.data[1][1] == 50);

    free_matrix(A);
    free_matrix(B);
    free_matrix(result);
    std::cout << "Matrix multiplication test passed!" << std::endl;
}

void test_invalid_addition() {
    std::cout << "Testing invalid addition..." << std::endl;
    Matrix A = create_matrix(2, 2);
    Matrix B = create_matrix(3, 3);

    try {
        Matrix result = matrix_add(A, B);
        assert(false);
    } catch (const std::exception& e) {
        assert(std::string(e.what()) == "Matrix dimensions must match for addition");
    }

    free_matrix(A);
    free_matrix(B);
    std::cout << "Invalid addition test passed!" << std::endl;
}

int main() {
    std::cout << "=== Running Matrix Tests ===" << std::endl;

    test_matrix_creation();
    test_matrix_addition();
    test_matrix_multiplication();
    test_invalid_addition();

    std::cout << "All tests passed successfully!" << std::endl;
    return 0;
}