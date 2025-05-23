#include "Matrix.h"

Matrix::Matrix(int width, int length, int initial_value) : width(width), length(length)
{
    data = new int[width * length];

    for (int i = 0; i < width * length; i++)
    {
        data[i] = initial_value;
    }
}

Matrix::Matrix(): width(0), length(0), data(nullptr)
{
}

Matrix::~Matrix()
{
    delete[] data;
}

Matrix::Matrix(Matrix& matrix2) : width(matrix2.width), length(matrix2.length),
                                  data(new int[width * length])
{
    for(int i = 0 ; i < width * length ; i++)
    {
        data[i] = matrix2.data[i];
    }
}
