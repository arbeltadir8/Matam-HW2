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

MataMvidia::MataMvidia(const MataMvidia& movie2) : movie_length(movie2.movie_length),
                                                   movie_name(movie2.movie_name),
                                                   creator_name(movie2.creator_name),
                                                   frames(nullptr) {
    frames = new Matrix[movie_length];
    for (int i = 0; i < movie_length; i++) {
        frames[i] = movie2.frames[i];
    }
}


MataMvidia& MataMvidia::operator=(const MataMvidia& movie2) {
    if (this == &movie2) {
        return *this;
    }
    delete[] frames;
    frames = new Matrix[movie2.movie_length];
    for (int i = 0; i < movie2.movie_length; i++) {
        frames[i] = movie2.frames[i];
    }
    movie_name = movie2.movie_name;
    creator_name = movie2.creator_name;
    movie_length = movie2.movie_length;

    return *this;
}

Matrix& MataMvidia::operator[](const int index) const {
    return frames[index];
}

MataMvidia& MataMvidia::operator+=(const Matrix& matrix2) {
    Matrix* temp = new Matrix[movie_length + 1];
    for (int i = 0; i < movie_length; i++) {
        temp[i] = frames[i];
    }
    temp[movie_length] = matrix2;

    delete[] frames;
    frames = temp;
    movie_length++;

    return *this;
}

MataMvidia& MataMvidia::operator+=(const MataMvidia& movie2) {
    Matrix* temp = new Matrix[movie_length + movie2.movie_length];
    for (int i = 0; i < movie_length; i++) {
        temp[i] = frames[i];
    }
    for (int i = 0; i < movie2.movie_length; i++) {
        temp[i + movie_length] = movie2.frames[i];
    }

    delete[] frames;
    frames = temp;
    movie_length += movie2.movie_length;

    return *this;
}

MataMvidia MataMvidia::operator+(const MataMvidia& movie2) const {
    MataMvidia temp(*this);
    return (temp += movie2);
}

ostream& operator<<(ostream& os, const MataMvidia& movie) {
    os << "Movie Name: " << movie.movie_name << endl;
    os << "Author: " << movie.creator_name << endl << endl;
    for (int i = 0; i < movie.movie_length; i++) {
        os << "Frame " << i << ":" << endl;
        os << movie.frames[i] << endl;
    }
    os << "-----End of Movie-----" << endl;
    return os;
}
