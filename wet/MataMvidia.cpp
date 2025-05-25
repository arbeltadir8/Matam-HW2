#include "MataMvidia.h"

MataMvidia::MataMvidia(const string movie_name, const string creator_name, const Matrix* array,
                       const int movie_length) : movie_length(movie_length),
                                                 movie_name(movie_name), creator_name(creator_name),
                                                 frames(nullptr) {
    frames = new Matrix[movie_length];
    for (int i = 0; i < movie_length; i++) {
        frames[i] = array[i];
    }
}

MataMvidia::~MataMvidia() {
    delete[] frames;
}
