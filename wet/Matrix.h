#pragma once

#include <ostream>

class Matrix {
    int width;
    int length;
    int* data;

    static Matrix GetMinor_0_j(const Matrix& matrix, int j);

public:
    Matrix(int length, int width, int initial_value = 0);
    Matrix();
    ~Matrix();
    Matrix(const Matrix& matrix2);
    Matrix& operator=(const Matrix& matrix2);
    int& operator()(int row, int col);
    int operator()(int row, int col) const;
    friend std::ostream& operator<<(std::ostream& os, const Matrix& matrix);
    Matrix operator+(const Matrix& matrix2) const;
    Matrix operator-(const Matrix& matrix2) const;
    Matrix operator*(const Matrix& matrix2) const;
    Matrix& operator+=(const Matrix& matrix2);
    Matrix& operator-=(const Matrix& matrix2);
    Matrix& operator*=(const Matrix& matrix2);
    Matrix operator*(const int scalar) const;
    friend Matrix operator*(const int scalar, const Matrix& matrix);
    Matrix operator-() const;
    Matrix& operator*=(const int scalar);
    bool operator==(const Matrix& matrix2) const;
    bool operator!=(const Matrix& matrix2) const;

    Matrix rotateClockwise() const;
    Matrix rotateCounterClockwise() const;
    Matrix transpose() const;
    static int CalcFrobeniusNorm(const Matrix& matrix);
    static int CalcDeterminant (const Matrix& matrix);
};
