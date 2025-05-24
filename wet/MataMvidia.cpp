#include "MataMvidia.h"

MataMvidia::MataMvidia(const string movie_name, const string creator_name, const Matrix* array,
                       const int movie_length) :
    movie_name(movie_name), creator_name(creator_name), movie_length(movie_length) {
    frames = new Matrix[movie_length];
    for (int i = 0; i < movie_length; i++) {
        frames[i] = array[i];
    }
}

MataMvidia::~MataMvidia() {
    delete[] frames;
}

MataMvidia::MataMvidia(const MataMvidia& movie2){
    MataMvidia temp(movie2.movie_name, movie2.creator_name,movie2.frames, movie2.movie_length);
}



