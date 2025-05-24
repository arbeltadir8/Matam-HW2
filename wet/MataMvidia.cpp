#include "MataMvidia.h"

MataMvidia::MataMvidia(string movie_name, string creator_name, Matrix* array, int movie_length) :
movie_name(movie_name), creator_name(creator_name), movie_length(movie_length) {
    frames = new Matrix[movie_length];
    for(int i = 0 ; i < movie_length ; i++) {
        frames[i] = array[i];
    }
}

MataMvidia::~MataMvidia() {
    delete[] frames;
}



