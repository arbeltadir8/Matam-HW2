

class Matrix
{
    int width;
    int length;
    int* data;

public:
    Matrix(int width, int length, int initial_value = 0);
    Matrix();
    ~Matrix();
    Matrix(Matrix& matrix2);
    Matrix& operator=(const Matrix& matrix2);
};
