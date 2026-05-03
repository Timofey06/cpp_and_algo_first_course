#include <cassert>
#include <cinttypes>
#include <iostream>
#include <vector>

template <size_t N, size_t M, typename T = int64_t>
class Matrix {
public:
    Matrix() : matrix_(std::vector<std::vector<T>>()) {
        matrix_.resize(N);
        for (size_t i = 0; i < N; ++i) {
            matrix_[i] = std::vector<T>();
            matrix_[i].resize(M);
            for (size_t j = 0; j < M; j++) {
                matrix_[i][j] = T();
            }
        }
    }
    Matrix(const T& elem) : matrix_(std::vector<std::vector<T>>()) {
        matrix_.resize(N);
        for (size_t i = 0; i < N; ++i) {
            matrix_[i] = std::vector<T>();
            matrix_[i].resize(M);
            for (size_t j = 0; j < M; j++) {
                matrix_[i][j] = elem;
            }
        }
    }
    Matrix(std::vector<std::vector<T>> vector)
        : matrix_(std::vector<std::vector<T>>()) {
        matrix_.resize(N);
        for (size_t i = 0; i < N; ++i) {
            matrix_[i] = std::vector<T>();
            matrix_[i].resize(M);
            for (size_t j = 0; j < M; j++) {
                matrix_[i][j] = vector[i][j];
            }
        }
    }

    Matrix<N, M, T>& operator+=(const Matrix<N, M, T>& other) {
        for (size_t i = 0; i < N; i++) {
            for (size_t j = 0; j < M; j++) {
                matrix_[i][j] += other[i][j];
            }
        }
        return *this;
    }
    Matrix<N, M, T> operator+(const Matrix<N, M, T>& other) const {
        Matrix<N, M, T> res(matrix_);
        res += other;
        return res;
    }

    Matrix<N, M, T>& operator-=(const Matrix<N, M, T>& other) {
        for (size_t i = 0; i < N; i++) {
            for (size_t j = 0; j < M; j++) {
                matrix_[i][j] -= other[i][j];
            }
        }
        return *this;
    }
    Matrix<N, M, T> operator-(const Matrix<N, M, T>& other) const {
        Matrix<N, M, T> res(matrix_);
        res -= other;
        return res;
    }

    Matrix<N, M, T>& operator*=(const T& elem) {
        for (size_t i = 0; i < N; i++) {
            for (size_t j = 0; j < M; j++) {
                matrix_[i][j] *= elem;
            }
        }
        return *this;
    }
    Matrix<N, M, T> operator*(const T& elem) const {
        Matrix<N, M, T> res(matrix_);
        res *= elem;
        return res;
    }

    Matrix<M, N, T> Transposed() const {
        Matrix<M, N, T> res;
        for (size_t i = 0; i < M; i++) {
            for (size_t j = 0; j < N; j++) {
                res[i][j] = matrix_[j][i];
            }
        }
        return res;
    }

    T Trace() const { return TryTrace(*this); }

    std::vector<T>& operator[](size_t row) { return matrix_[row]; }
    const std::vector<T>& operator[](size_t row) const { return matrix_[row]; }
    T& operator()(size_t row, size_t column) { return matrix_[row][column]; }
    const T& operator()(size_t row, size_t column) const {
        return matrix_[row][column];
    }

private:
    std::vector<std::vector<T>> matrix_;
};

template <size_t N, size_t M, size_t P, typename T>
Matrix<N, M, T> operator*(const Matrix<N, P, T>& first,
    const Matrix<P, M, T>& second) {
    Matrix<N, M, T> res = Matrix<N, M, T>();
    for (size_t i = 0; i < N; i++) {
        for (size_t j = 0; j < M; j++) {
            T tmp = T();
            for (size_t k = 0; k < P; k++) {
                tmp += (first[i][k] * second[k][j]);
            }
            res[i][j] = tmp;
        }
    }
    return res;
}
template <size_t N, typename T>
T TryTrace(Matrix<N, N, T> mat) {
    T result = T();
    for (size_t i = 0; i < N; i++) {
        result += mat[i][i];
    }
    return result;
}

int main() {
    Matrix<2, 2, double> mat;
    
}