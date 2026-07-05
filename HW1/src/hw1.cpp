#include "hw1.h"

#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>

namespace {

// A matrix is "empty" if it has no rows (or its first row has no columns).
bool is_empty(const Matrix& m) { return m.empty() || m[0].empty(); }

std::size_t rows(const Matrix& m) { return m.size(); }
std::size_t cols(const Matrix& m) { return m.empty() ? 0 : m[0].size(); }

bool is_square(const Matrix& m) { return !m.empty() && rows(m) == cols(m); }

}  // namespace

namespace algebra {

Matrix zeros(std::size_t n, std::size_t m) {
    return Matrix(n, std::vector<double>(m, 0.0));
}

Matrix ones(std::size_t n, std::size_t m) {
    return Matrix(n, std::vector<double>(m, 1.0));
}

Matrix random(std::size_t n, std::size_t m, double min, double max) {
    if (min > max)
        throw std::logic_error("random: min cannot be greater than max");

    static std::mt19937 gen{std::random_device{}()};
    std::uniform_real_distribution<double> dist(min, max);

    Matrix result(n, std::vector<double>(m));
    for (auto& row : result)
        for (auto& elem : row)
            elem = dist(gen);
    return result;
}

void show(const Matrix& matrix) {
    for (const auto& row : matrix) {
        for (const auto& elem : row)
            std::cout << std::setw(10) << std::fixed << std::setprecision(3)
                      << elem << ' ';
        std::cout << '\n';
    }
    std::cout << std::flush;
}

Matrix multiply(const Matrix& matrix, double c) {
    Matrix result{matrix};
    for (auto& row : result)
        for (auto& elem : row)
            elem *= c;
    return result;
}

Matrix multiply(const Matrix& matrix1, const Matrix& matrix2) {
    if (is_empty(matrix1) && is_empty(matrix2))
        return Matrix{};

    if (cols(matrix1) != rows(matrix2))
        throw std::logic_error(
            "multiply: matrix1 columns must equal matrix2 rows");

    Matrix result{zeros(rows(matrix1), cols(matrix2))};
    for (std::size_t i{}; i < rows(matrix1); ++i)
        for (std::size_t j{}; j < cols(matrix2); ++j)
            for (std::size_t k{}; k < cols(matrix1); ++k)
                result[i][j] += matrix1[i][k] * matrix2[k][j];
    return result;
}

Matrix sum(const Matrix& matrix, double c) {
    if (is_empty(matrix))
        return Matrix{};
    Matrix result{matrix};
    for (auto& row : result)
        for (auto& elem : row)
            elem += c;
    return result;
}

Matrix sum(const Matrix& matrix1, const Matrix& matrix2) {
    if (is_empty(matrix1) && is_empty(matrix2))
        return Matrix{};

    if (rows(matrix1) != rows(matrix2) || cols(matrix1) != cols(matrix2))
        throw std::logic_error("sum: matrices must have matching dimensions");

    Matrix result{matrix1};
    for (std::size_t i{}; i < rows(matrix1); ++i)
        for (std::size_t j{}; j < cols(matrix1); ++j)
            result[i][j] += matrix2[i][j];
    return result;
}

Matrix transpose(const Matrix& matrix) {
    if (is_empty(matrix))
        return Matrix{};

    Matrix result{zeros(cols(matrix), rows(matrix))};
    for (std::size_t i{}; i < rows(matrix); ++i)
        for (std::size_t j{}; j < cols(matrix); ++j)
            result[j][i] = matrix[i][j];
    return result;
}

Matrix minor(const Matrix& matrix, std::size_t n, std::size_t m) {
    Matrix result;
    for (std::size_t i{}; i < rows(matrix); ++i) {
        if (i == n)
            continue;
        std::vector<double> row;
        for (std::size_t j{}; j < cols(matrix); ++j) {
            if (j == m)
                continue;
            row.push_back(matrix[i][j]);
        }
        result.push_back(std::move(row));
    }
    return result;
}

double determinant(const Matrix& matrix) {
    if (is_empty(matrix))
        return 1.0;  // determinant of an empty matrix is defined as 1

    if (!is_square(matrix))
        throw std::logic_error("determinant: matrix must be square");

    const std::size_t n{rows(matrix)};
    if (n == 1)
        return matrix[0][0];
    if (n == 2)
        return matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];

    // Laplace (cofactor) expansion along the first row, using minors only.
    double det{0.0};
    for (std::size_t j{}; j < n; ++j) {
        const double sign{(j % 2 == 0) ? 1.0 : -1.0};
        det += sign * matrix[0][j] * determinant(minor(matrix, 0, j));
    }
    return det;
}

Matrix inverse(const Matrix& matrix) {
    if (is_empty(matrix))
        return Matrix{};

    if (!is_square(matrix))
        throw std::logic_error("inverse: matrix must be square");

    const double det{determinant(matrix)};
    if (det == 0.0)
        throw std::logic_error("inverse: singular matrix has no inverse");

    const std::size_t n{rows(matrix)};

    // Build the matrix of cofactors, then adjugate = transpose of cofactors.
    Matrix cofactors{zeros(n, n)};
    for (std::size_t i{}; i < n; ++i)
        for (std::size_t j{}; j < n; ++j) {
            const double sign{((i + j) % 2 == 0) ? 1.0 : -1.0};
            cofactors[i][j] = sign * determinant(minor(matrix, i, j));
        }

    Matrix adjugate{transpose(cofactors)};
    return multiply(adjugate, 1.0 / det);
}

Matrix concatenate(const Matrix& matrix1, const Matrix& matrix2, int axis) {
    if (axis == 0) {
        if (cols(matrix1) != cols(matrix2))
            throw std::logic_error(
                "concatenate: axis 0 requires equal column counts");
        Matrix result{matrix1};
        result.insert(result.end(), matrix2.begin(), matrix2.end());
        return result;
    }

    if (axis == 1) {
        if (rows(matrix1) != rows(matrix2))
            throw std::logic_error(
                "concatenate: axis 1 requires equal row counts");
        Matrix result{matrix1};
        for (std::size_t i{}; i < rows(matrix1); ++i)
            result[i].insert(result[i].end(), matrix2[i].begin(),
                             matrix2[i].end());
        return result;
    }

    throw std::logic_error("concatenate: axis must be 0 or 1");
}

Matrix ero_swap(const Matrix& matrix, std::size_t r1, std::size_t r2) {
    if (r1 >= rows(matrix) || r2 >= rows(matrix))
        throw std::logic_error("ero_swap: row index out of range");
    Matrix result{matrix};
    std::swap(result[r1], result[r2]);
    return result;
}

Matrix ero_multiply(const Matrix& matrix, std::size_t r, double c) {
    if (r >= rows(matrix))
        throw std::logic_error("ero_multiply: row index out of range");
    Matrix result{matrix};
    for (auto& elem : result[r])
        elem *= c;
    return result;
}

Matrix ero_sum(const Matrix& matrix, std::size_t r1, double c, std::size_t r2) {
    if (r1 >= rows(matrix) || r2 >= rows(matrix))
        throw std::logic_error("ero_sum: row index out of range");
    Matrix result{matrix};
    for (std::size_t j{}; j < cols(matrix); ++j)
        result[r2][j] += c * matrix[r1][j];
    return result;
}

Matrix upper_triangular(const Matrix& matrix) {
    if (is_empty(matrix))
        return Matrix{};

    if (!is_square(matrix))
        throw std::logic_error("upper_triangular: matrix must be square");

    const std::size_t n{rows(matrix)};
    Matrix result{matrix};

    for (std::size_t i{}; i < n; ++i) {
        // Bonus: if the pivot is zero, swap with a lower row that has a
        // non-zero entry in this column so we can still eliminate.
        if (result[i][i] == 0.0) {
            for (std::size_t k{i + 1}; k < n; ++k) {
                if (result[k][i] != 0.0) {
                    result = ero_swap(result, i, k);
                    break;
                }
            }
        }
        if (result[i][i] == 0.0)
            continue;  // column already zero below the diagonal

        for (std::size_t k{i + 1}; k < n; ++k) {
            const double factor{-result[k][i] / result[i][i]};
            result = ero_sum(result, i, factor, k);
        }
    }
    return result;
}

}  // namespace algebra
