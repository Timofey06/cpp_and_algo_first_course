#include <cinttypes>
#include <iostream>
#include <vector>

template <size_t N, size_t M, typename T = int64_t>
class Matrix {
public:
	Matrix<N, M, T>() : matrix_(std::vector<std::vector<T>>()) {
		matrix_.resize(N);
		for (size_t i = 0; i < N; ++i) {
			matrix_[i] = std::vector<T>();
			matrix_[i].resize(M);
			for (size_t j = 0; j < M; j++) {
				matrix_[i][j] = T();
			}
		}
	}
	Matrix<N, M, T>(const T& elem) : matrix_(std::vector<std::vector<T>>()) {
		matrix_.resize(N);
		for (size_t i = 0; i < N; ++i) {
			matrix_[i] = std::vector<T>();
			matrix_[i].resize(M);
			for (size_t j = 0; j < M; j++) {
				matrix_[i][j] = elem;
			}
		}
	}
	Matrix<N, M, T>(std::vector<std::vector<T>> vector)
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
		Matrix<N, M, T> res = Matrix<N, M, T>(matrix_);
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
		Matrix<N, M, T> res = Matrix<N, M, T>(matrix_);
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
		Matrix<N, M, T> res = Matrix<N, M, T>(matrix_);
		res *= elem;
		return res;
	}

	Matrix<M, N, T> Transposed() const {
		Matrix<M, N, T> res = Matrix<M, N, T>();
		for (size_t i = 0; i < M; i++) {
			for (size_t j = 0; j < N; j++) {
				res[i][j] = matrix_[j][i];
			}
		}
		return res;
	}

	T Trace() {
		T result;
		Matrix<N - 1, N - 1> temp_matrix;
		for (size_t i = 1; i < N; i++) {
			for (size_t j = 1; j < N; j++) {
				temp_matrix[i - 1][j - 1] = matrix_[i][j];
			}
		}
		result += temp_matrix.Trace();
		for (size_t i = 1; i < N; i++) {
			for (size_t j = 1; j < N; j++) {
				temp_matrix[i - 1][j - 1] = matrix_[i - 1][j];
			}
			result += temp_matrix.Trace();
		}
		return result;
	}


	std::vector<T>& operator[](size_t row) { return matrix_[row]; }
	const std::vector<T>& operator[](size_t row) const { return matrix_[row]; }

private:
	std::vector<std::vector<T>> matrix_;
};

template <size_t N, size_t M, size_t P, typename T>
Matrix<N, M, T> operator*(const Matrix<N, P, T>& first, const Matrix<P, M, T>& second) {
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

int main() {
	Matrix<3, 3> mat;
	mat[0][0] = 1;
	mat[0][1] = 2;
	mat[1][0] = 2;
	mat[0][2] = 3;
	mat[1][1] = 3;
	mat[2][0] = 3;
	mat[1][2] = 4;
	mat[2][1] = 4;
	mat[2][2] = 5;
	std::cout << mat.Trace();
}