#pragma once
#include <string>
#include "Matrix.h"

using namespace std;


class MataMvidia {
    int movie_length;
    string movie_name;
    string creator_name;
    Matrix* frames;

public:
    MataMvidia(const string movie_name, const string creator_name, const Matrix* frames,
               const int movie_length);
    ~MataMvidia();
    MataMvidia(const MataMvidia& matrix2);
    MataMvidia& operator=(const MataMvidia& matrix2);
    Matrix& operator[](const int index) const;
    MataMvidia& operator+=(const Matrix& matrix2);
    MataMvidia& operator+=(const MataMvidia& movie2);
    MataMvidia operator+(const MataMvidia& movie2) const;
    friend ostream& operator<<(ostream& os, const MataMvidia& movie);
};


