#pragma once
#include <string>
#include "Matrix.h"

using namespace std;


class MataMvidia {
    int movie_length;
    string movie_name;
    string creator_name;
    Matrix* frames;

    static  void CopyFrames(const MataMvidia& movie, Matrix* frames, int frames_length);

public:
    MataMvidia(const string movie_name, const string creator_name, const Matrix* frames,
               const int movie_length);
    ~MataMvidia();
    MataMvidia(const MataMvidia& mataMvidia2);
    MataMvidia& operator=(const MataMvidia& mtaMvidia2);
    Matrix& operator[](const int index) const;
    MataMvidia& operator+=(const MataMvidia& mtaMvidia2);
    MataMvidia& operator+=(const Matrix& matrix2);
    MataMvidia operator+(const MataMvidia& mataMvidia2) const;

    friend std::ostream& operator<<(std::ostream& os, const MataMvidia& mataMvidia);
};


