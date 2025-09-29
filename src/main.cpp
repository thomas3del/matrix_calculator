#include "matrix.h"
#include <iostream>

int main() {
    std::cout << "=== Matrix Calculator ===" << std::endl;

    try {
        Matrix A = create_matrix(2, 2);
        Matrix B = create_matrix(2, 2);

        A.data[0][0] = 1; A.data[0][1] = 2;
        A.data[1][0] = 3; A.data[1][1] = 4;

        B.data[0][0] = 5; B.data[0][1] = 6;
        B.data[1][0] = 7; B.data[1][1] = 8;

        std::cout << "Matrix A:" << std::endl;
        print_matrix(A);

        std::cout << "Matrix B:" << std::endl;
        print_matrix(B);

        Matrix sum = matrix_add(A, B);
        std::cout << "A + B:" << std::endl;
        print_matrix(sum);

        Matrix product = matrix_multiply(A, B);
        std::cout << "A * B:" << std::endl;
        print_matrix(product);

        Matrix transposed = matrix_transpose(A);
        std::cout << "Transpose of A:" << std::endl;
        double total_sum = matrix_sum(A);
std::cout << "Sum of all elements in A: " << total_sum << std::endl;
        print_matrix(transposed);

        free_matrix(A);
        free_matrix(B);
        free_matrix(sum);
        free_matrix(product);
        free_matrix(transposed);

        std::cout << "All operations completed successfully!" << std::endl;

    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}