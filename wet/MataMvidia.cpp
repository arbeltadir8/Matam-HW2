#include "MataMvidia.h"

#include "Utilities.h"

MataMvidia::MataMvidia(const string movie_name, const string creator_name, const Matrix* array,
                       const int movie_length) : movie_length(movie_length),
                                                 movie_name(movie_name),
                                                 creator_name(creator_name),
                                                 frames(nullptr) {
    if (movie_length < 0) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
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
    CopyFrames(movie2, frames, movie2.movie_length);
    movie_name = movie2.movie_name;
    creator_name = movie2.creator_name;
    movie_length = movie2.movie_length;

    return *this;
}

Matrix& MataMvidia::operator[](const int index) const {
    if (index >= this->movie_length || index < 0) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return frames[index];
}

MataMvidia& MataMvidia::operator+=(const MataMvidia& mtaMvidia2) {
    Matrix* temp = new Matrix[this->movie_length + mtaMvidia2.movie_length];
    CopyFrames(*this, temp, this->movie_length + mtaMvidia2.movie_length);
    CopyFrames(mtaMvidia2, temp + this->movie_length, mtaMvidia2.movie_length);
    delete[] this->frames;
    this->movie_length += mtaMvidia2.movie_length;
    this->frames = temp;
    return *this;
}


MataMvidia& MataMvidia::operator+=(const Matrix& matrix2) {
    Matrix* temp = new Matrix[movie_length + 1];
    CopyFrames(*this, temp, movie_length + 1);
    temp[movie_length] = matrix2;

    delete[] frames;
    frames = temp;
    movie_length++;

    return *this;
}

MataMvidia MataMvidia::operator+(const MataMvidia& mataMvidia2) const
{
    int length = this->movie_length + mataMvidia2.movie_length;
    Matrix* temp = new Matrix[length];
    CopyFrames(*this, temp, length);
    CopyFrames(mataMvidia2, temp + this->movie_length, length - this->movie_length);
    MataMvidia new_movie(this->movie_name, this->creator_name, temp, length);
    delete[] temp;
    return new_movie;
}

std::ostream& operator<<(std::ostream& os, const MataMvidia& mataMvidia) {
    os << "Movie Name: " << mataMvidia.movie_name << endl;
    os << "Author: " << mataMvidia.creator_name << endl;
    os << endl;
    for (int i = 0; i < mataMvidia.movie_length; i++) {
        os << "Frame " << i << ":" << endl;
        os << mataMvidia.frames[i] << endl;
    }
    os << "-----End of Movie-----" << endl;
    return os;
}

void MataMvidia::CopyFrames(const MataMvidia& movie, Matrix* frames, const int frames_length) {
    if (movie.movie_length > frames_length) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    for (int i = 0; i < movie.movie_length; i++) {
        frames[i] = movie.frames[i];
    }
}
