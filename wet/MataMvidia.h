#pragma once
#include <string>
#include "Matrix.h"

using namespace std;


class MataMvidia {
    Matrix* frames;
    int movie_length;
    string movie_name;
    string creator_name;

public:
    MataMvidia(string movie_name, string creator_name, Matrix* frames, int movie_length);
    ~MataMvidia();
};


