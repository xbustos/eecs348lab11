#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <numeric>
#include <algorithm>

class Matrix {
private:
    std::vector<std::vector<int>> data;
    int size;

public:
    Matrix() : size(0) {}

    bool readFromFile(const std::string& filename, Matrix& matrix1, Matrix& matrix2) {
        std::ifstream inFile(filename);
        if (!inFile) {
            std::cerr << "Error opening file: " << filename << std::endl;
            return false;
        }

        if (!(inFile >> size)) {
            std::cerr << "Error reading matrix size N." << std::endl;
            return false;
        }

        matrix1.size = size;
        matrix1.data.resize(size, std::vector<int>(size));
        matrix2.size = size;
        matrix2.data.resize(size, std::vector<int>(size));

        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) {
                if (!(inFile >> matrix1.data[i][j])) {
                    std::cerr << "Error reading matrix 1 data." << std::endl;
                    return false;
                }
            }
        }

        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) {
                if (!(inFile >> matrix2.data[i][j])) {
                    std::cerr << "Error reading matrix 2 data." << std::endl;
                    return false;
                }
            }
        }

        inFile.close();
        return true;
    }

    void display() const {
        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) {
                std::cout << std::setw(3) << data[i][j] << " ";
            }
            std::cout << std::endl;
        }
    }

    Matrix operator+(const Matrix& other) const {
        if (size != other.size) {
            throw std::invalid_argument("Matrices must be of the same size for addition.");
        }
        Matrix result;
        result.size = size;
        result.data.resize(size, std::vector<int>(size));
        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) {
                result.data[i][j] = data[i][j] + other.data[i][j];
            }
        }
        return result;
    }

    Matrix operator*(const Matrix& other) const {
        if (size != other.size) {
            throw std::invalid_argument("Matrices must be of the same size for multiplication.");
        }
        Matrix result;
        result.size = size;
        result.data.resize(size, std::vector<int>(size));
        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) {
                result.data[i][j] = 0;
                for (int k = 0; k < size; ++k) {
                    result.data[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return result;
    }

    void displayDiagonalSums() const {
        long long mainSum = 0;
        long long secondarySum = 0;
        for (int i = 0; i < size; ++i) {
            mainSum += data[i][i];
            secondarySum += data[i][size - 1 - i];
        }
        std::cout << "Sum of main diagonal elements: " << mainSum << std::endl;
        std::cout << "Sum of secondary diagonal elements: " << secondarySum << std::endl;
    }

    void swapRows(int row1 = 0, int row2 = 1) {
        if (row1 >= 0 && row1 < size && row2 >= 0 && row2 < size) {
            std::swap(data[row1], data[row2]);
        } else {
            std::cout << "Invalid row indices for swapping." << std::endl;
        }
    }

    void swapColumns(int col1 = 0, int col2 = 1) {
        if (col1 >= 0 && col1 < size && col2 >= 0 && col2 < size) {
            for (int i = 0; i < size; ++i) {
                std::swap(data[i][col1], data[i][col2]);
            }
        } else {
            std::cout << "Invalid column indices for swapping." << std::endl;
        }
    }

    void updateElement(int row = 0, int col = 0, int newValue = 100) {
        if (row >= 0 && row < size && col >= 0 && col < size) {
            data[row][col] = newValue;
        } else {
            std::cout << "Invalid indices for updating element." << std::endl;
        }
    }
};

int main() {
    Matrix m;
    Matrix matrix1, matrix2;
    std::string filename = "input.txt";

    if (!m.readFromFile(filename, matrix1, matrix2)) {
        return 1;
    }

    std::cout << "--- Matrix 1 ---" << std::endl;
    matrix1.display();
    std::cout << "\n--- Matrix 2 ---" << std::endl;
    matrix2.display();

    std::cout << "\n--- Matrix 1 + Matrix 2 ---" << std::endl;
    try {
        Matrix sum = matrix1 + matrix2;
        sum.display();
    } catch (const std::invalid_argument& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    std::cout << "\n--- Matrix 1 * Matrix 2 ---" << std::endl;
    try {
        Matrix product = matrix1 * matrix2;
        product.display();
    } catch (const std::invalid_argument& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    std::cout << "\n--- Matrix 1 Diagonal Sums ---" << std::endl;
    matrix1.displayDiagonalSums();

    std::cout << "\n--- Matrix 1 after swapping rows 0 and 1 (default) ---" << std::endl;
    Matrix matrix1_rowSwap_copy = matrix1;
    matrix1_rowSwap_copy.swapRows();
    matrix1_rowSwap_copy.display();
    std::cout << "Original Matrix 1 remains unchanged:" << std::endl;
    matrix1.display();

    std::cout << "\n--- Matrix 1 after swapping columns 0 and 1 (default) ---" << std::endl;
    matrix1.swapColumns();
    matrix1.display();

    std::cout << "\n--- Matrix 1 after updating element at (0, 0) (default) to 100 (default) ---" << std::endl;
    matrix1.updateElement();
    matrix1.display();
    
    std::cout << "\n--- Matrix 2 after swapping rows 2 and 3 ---" << std::endl;
    matrix2.swapRows(2, 3);
    matrix2.display();

    std::cout << "\n--- Matrix 2 after updating element at (1, 2) to 500 ---" << std::endl;
    matrix2.updateElement(1, 2, 500);
    matrix2.display();

    return 0;
}
