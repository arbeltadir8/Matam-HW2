#include "Matrix.h"

#include <cmath>

#include "Utilities.h"

using namespace std;

Matrix::Matrix(int length, int width, int initial_value) : width(width), length(length) {
    data = new int[width * length];

    for (int i = 0; i < width * length; i++) {
        data[i] = initial_value;
    }
}

Matrix::Matrix(): width(0), length(0), data(nullptr) {
}

Matrix::~Matrix() {
    delete[] data;
}

Matrix::Matrix(const Matrix& matrix2) : width(matrix2.width), length(matrix2.length),
                                        data(new int[width * length]) {
    for (int i = 0; i < width * length; i++) {
        data[i] = matrix2.data[i];
    }
}

Matrix& Matrix::operator=(const Matrix& matrix2) {
    if (this == &matrix2) {
        return *this;
    }
    delete[] this->data;
    this->data = new int[matrix2.width * matrix2.length];
    this->width = matrix2.width;
    this->length = matrix2.length;
    for (int i = 0; i < width * length; i++) {
        data[i] = matrix2.data[i];
    }
    return *this;
}

int& Matrix::operator()(int row, int col) {
    if (row >= length || col >= width) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return this->data[row * width + col];
}

int Matrix::operator()(int row, int col) const {
    if (row >= length || col >= width) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return this->data[row * width + col];
}

std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {
    for (int i = 0; i < matrix.length; i++) {
        if (matrix.width != 0) {
            for (int j = 0; j < matrix.width; j++) {
                os << "|" << matrix(i, j);
            }

            os << "|" << endl;
        }
    }
    return os;
}

Matrix Matrix::operator+(const Matrix& matrix2) const {
    if (this->width != matrix2.width || this->length != matrix2.length) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    Matrix sum(*this);
    for (int i = 0; i < matrix2.length; i++) {
        for (int j = 0; j < matrix2.width; j++) {
            sum(i, j) += matrix2(i, j);
        }
    }
    return sum;
}


Matrix Matrix::operator-(const Matrix& matrix2) const {
    if (this->width != matrix2.width || this->length != matrix2.length) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    Matrix diff(*this);
    for (int i = 0; i < matrix2.length; i++) {
        for (int j = 0; j < matrix2.width; j++) {
            diff(i, j) -= matrix2(i, j);
        }
    }
    return diff;
}

Matrix Matrix::operator*(const Matrix& matrix2) const {
    if (this->width != matrix2.length) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    Matrix multi(this->length, matrix2.width);
    for (int j = 0; j < multi.width; j++) {
        for (int i = 0; i < multi.length; i++) {
            for (int k = 0; k < this->width; k++) {
                multi(i, j) += (*this)(i, k) * matrix2(k, j);
            }
        }
    }
    return multi;
}

Matrix& Matrix::operator+=(const Matrix& matrix2) {
    (*this) = (*this) + matrix2;
    return *this;
}

Matrix& Matrix::operator-=(const Matrix& matrix2) {
    (*this) = (*this) - matrix2;
    return *this;
}

Matrix& Matrix::operator*=(const Matrix& matrix2) {
    (*this) = (*this) * matrix2;
    return *this;
}

Matrix Matrix::operator*(const int scalar) const {
    Matrix result(*this);
    for (int i = 0; i < length; i++) {
        for (int j = 0; j < width; j++) {
            result(i, j) *= scalar;
        }
    }
    return result;
}

Matrix operator*(const int scalar, const Matrix& matrix) {
    Matrix result(matrix);
    for (int i = 0; i < result.length; i++) {
        for (int j = 0; j < result.width; j++) {
            result(i, j) *= scalar;
        }
    }
    return result;
}

Matrix Matrix::operator-() const {
    return ((*this) * (-1));
}

Matrix& Matrix::operator*=(const int scalar) {
    Matrix result(*this);
    (*this) = (result * scalar);
    return *this;
}

bool Matrix::operator==(const Matrix& matrix2) const {
    if (this->width != matrix2.width || this->length != matrix2.length) {
        return false;
    }
    for (int i = 0; i < length; i++) {
        for (int j = 0; j < width; j++) {
            if ((*this)(i, j) == matrix2(i, j)) {
                continue;
            }
            return false;
        }
    }
    return true;
}

bool Matrix::operator!=(const Matrix& matrix2) const {
    return (!((*this) == matrix2));
}

Matrix Matrix::rotateClockwise() const {
    Matrix rotate(this->width, this->length);

    for (int i = 0; i < this->length; i++) {
        for (int j = 0; j < this->width; j++) {
            rotate(j, this->length - 1 - i) = (*this)(i, j);
        }
    }
    return rotate;
}

Matrix Matrix::rotateCounterClockwise() const {
    Matrix rotate(this->width, this->length);

    for (int i = 0; i < this->length; i++) {
        for (int j = 0; j < this->width; j++) {
            rotate(this->width - 1 - j, i) = (*this)(i, j);
        }
    }
    return rotate;
}

Matrix Matrix::transpose() const {
    Matrix transposed(this->width, this->length);

    for (int i = 0; i < this->length; i++) {
        for (int j = 0; j < this->width; j++) {
            transposed(j, i) = (*this)(i, j);
        }
    }
    return transposed;
}

int Matrix::CalcFrobeniusNorm(const Matrix& matrix)
{
    int sum = 0;
    for (int i = 0; i < matrix.length; i++) {
        for (int j = 0; j < matrix.width; j++) {
            sum += matrix(i, j) * matrix(i, j);
        }
    }
    return std::sqrt(sum);
}

int Matrix::CalcDeterminant(const Matrix& matrix)
{
    if (matrix.length != matrix.width){exitWithError(MatamErrorType::NotSquareMatrix);}
    //Det is undefined for non-square matrices.
    if (matrix.length == 1) return matrix(0, 0);
    else if (matrix.length == 0) return 0;
    int determinant = 0;
    for (int j = 0, sign = 1; j < matrix.width; j++, sign *= -1)
    {
        determinant += sign*matrix(0, j)*CalcDeterminant(GetMinor_0_j(matrix, j));
    }
    return determinant;
}

Matrix Matrix::GetMinor_0_j(const Matrix& matrix, int j)
{
    if (matrix.length != matrix.width) {exitWithError(MatamErrorType::NotSquareMatrix);}
    //only square matrices has minors.
    Matrix new_matrix(matrix.length-1, matrix.width-1);
    for (int l = 1; l < matrix.length; l++)
    {
        int place = 0;
        for (int w = 0; w < matrix.width; w++)
        {
            if (w != j)
            {
                new_matrix(l - 1, place++) = matrix(l,w);
            }
        }
    }
    return new_matrix;
}


