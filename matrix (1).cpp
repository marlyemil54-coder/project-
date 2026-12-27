#include "matrix.h"
#include <iostream>
#include <string>
#include <cmath>
using namespace std;
#include "complex.h"
#include <vector>

matrix::matrix() {
    rows = 0;
    cols = 0;
}

matrix::matrix(int r, int c, vector<complex> d) {
    rows = r;
    cols = c;
    data = d;
}

int matrix::getRows() {
    return rows;
}

int matrix::getCols() {
    return cols;
}

complex matrix::getElement(int r, int c) {
    return data[r * cols + c];
}
void matrix::setElement(int r, int c, complex val) {
    data[r * cols + c] = val;
}
string matrix::toString() {
    string result = "[";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result += getElement(i, j).toString();
            if (j < cols - 1) result += " ";
        }
        if (i < rows - 1) result += "; ";
    }
    result += "]";
    return result;
}


matrix matrix::add(matrix mat2) {
    if (rows != mat2.rows || cols != mat2.cols)
        return matrix();

    vector<complex> result;
    for (int i = 0; i < rows * cols; i++)
        result.push_back(data[i].add(mat2.data[i]));

    return matrix(rows, cols, result);
}

matrix matrix::subtract(matrix mat2) {
    if (rows != mat2.rows || cols != mat2.cols)
        return matrix();

    vector<complex> result;
    for (int i = 0; i < rows * cols; i++)
        result.push_back(data[i].subtract(mat2.data[i]));

    return matrix(rows, cols, result);
}

matrix matrix::multip(matrix mat2) {
    if (cols != mat2.rows)
        return matrix();

    vector<complex> multiplied(rows * mat2.cols, complex(0, 0));
    matrix result(rows, mat2.cols, multiplied);

    for (int i = 0; i < rows;i++) {
        for (int j = 0; j < mat2.cols;j++) {
            complex sum(0, 0);
            for (int k = 0;k < cols;k++) {
                complex prod = getElement(i, k).multip(mat2.getElement(k, j));
                sum = sum.add(prod);
            }
            result.setElement(i, j, sum);
        }
    }
    return result;
}

matrix matrix::tran() {
    if (rows == 0 || cols == 0)
        return matrix();

    vector<complex> transposed(cols * rows, complex(0, 0));
    matrix result(cols, rows, transposed);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.setElement(j, i, getElement(i, j));
        }
    }

    return result;
}

matrix matrix::div(matrix mat2) {
        if (mat2.rows != mat2.cols || cols != mat2.rows)
            return matrix();

        matrix inv = mat2.inverse();
        if (inv.rows == 0)
            return matrix();

        return multip(inv);
    }

complex matrix::det() {
        // Must be square and non-empty
        if (rows != cols || rows == 0)
            return complex(0, 0);   // error signal

        int n = rows;

        // Work on a local copy so the original matrix is not modified
        vector<complex> a = data;

        complex determinant(1, 0);   // running product of pivots
        int sign = 1;                // track row-swap sign

        for (int col = 0; col < n; col++) {
            // 1. Find pivot row (largest magnitude for numerical stability)
            int pivot = col;
            float best = a[col * n + col].getreal() * a[col * n + col].getreal()
                + a[col * n + col].getimag() * a[col * n + col].getimag();

            for (int r = col + 1; r < n; r++) {
                float m = a[r * n + col].getreal() * a[r * n + col].getreal()
                    + a[r * n + col].getimag() * a[r * n + col].getimag();
                if (m > best) {
                    best = m;
                    pivot = r;
                }
            }

            // 2. If pivot is zero -> determinant is 0
            float pivMag = a[pivot * n + col].getreal() * a[pivot * n + col].getreal()
                + a[pivot * n + col].getimag() * a[pivot * n + col].getimag();
            if (pivMag < 1e-12f)
                return complex(0, 0);

            // 3. Swap pivot row into place (if needed)
            if (pivot != col) {
                for (int j = 0; j < n; j++) {
                    complex tmp = a[col * n + j];
                    a[col * n + j] = a[pivot * n + j];
                    a[pivot * n + j] = tmp;
                }
                sign = -sign;
            }

            // 4. Multiply determinant by the pivot
            determinant = determinant.multip(a[col * n + col]);

            // 5. Eliminate below the pivot
            for (int r = col + 1; r < n; r++) {
                complex factor = a[r * n + col].div(a[col * n + col]);
                for (int j = col; j < n; j++) {
                    a[r * n + j] = a[r * n + j].subtract(factor.multip(a[col * n + j]));
                }
            }
        }

        // 6. Apply sign from row swaps
        if (sign < 0)
            determinant = complex(0, 0).subtract(determinant);

        return determinant;
    }


matrix matrix::inverse() {
    // Must be square and non-empty
    if (rows != cols || rows == 0)
        return matrix();   // empty matrix = error signal

    int n = rows;

    // Build augmented matrix [A | I] as a flat vector of width 2n
    vector<complex> aug(n * 2 * n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            aug[i * (2 * n) + j] = data[i * n + j];          // left: A
            aug[i * (2 * n) + (n + j)] = (i == j)
                ? complex(1, 0) : complex(0, 0);              // right: I
        }
    }

    // Gauss-Jordan elimination
    for (int col = 0; col < n; col++) {
        // 1. Find pivot (largest magnitude in column col, rows col..n-1)
        int pivot = col;
        float best = aug[col * (2 * n) + col].getreal() * aug[col * (2 * n) + col].getreal()
            + aug[col * (2 * n) + col].getimag() * aug[col * (2 * n) + col].getimag();

        for (int r = col + 1; r < n; r++) {
            float m = aug[r * (2 * n) + col].getreal() * aug[r * (2 * n) + col].getreal()
                + aug[r * (2 * n) + col].getimag() * aug[r * (2 * n) + col].getimag();
            if (m > best) { best = m; pivot = r; }
        }

        // 2. Zero pivot -> singular -> no inverse
        float pivMag = aug[pivot * (2 * n) + col].getreal() * aug[pivot * (2 * n) + col].getreal()
            + aug[pivot * (2 * n) + col].getimag() * aug[pivot * (2 * n) + col].getimag();
        if (pivMag < 1e-12f)
            return matrix();

        // 3. Swap pivot row into place
        if (pivot != col) {
            for (int j = 0; j < 2 * n; j++) {
                complex tmp = aug[col * (2 * n) + j];
                aug[col * (2 * n) + j] = aug[pivot * (2 * n) + j];
                aug[pivot * (2 * n) + j] = tmp;
            }
        }

        // 4. Scale pivot row so the pivot becomes 1
        complex piv = aug[col * (2 * n) + col];
        for (int j = 0; j < 2 * n; j++) {
            aug[col * (2 * n) + j] = aug[col * (2 * n) + j].div(piv);
        }

        // 5. Eliminate this column in ALL other rows (above and below)
        for (int r = 0; r < n; r++) {
            if (r == col) continue;
            complex factor = aug[r * (2 * n) + col];
            for (int j = 0; j < 2 * n; j++) {
                aug[r * (2 * n) + j] =
                    aug[r * (2 * n) + j].subtract(factor.multip(aug[col * (2 * n) + j]));
            }
        }
    }

    // Extract right half = inverse
    vector<complex> result(n * n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            result[i * n + j] = aug[i * (2 * n) + (n + j)];

    return matrix(n, n, result);
}

matrix matrix::identity(int n) {
    // Doris: return an n x n matrix with 1 on the diagonal and 0 elsewhere
    if (n <= 0)
        return matrix();                     // guard: no zero/negative size

    vector<complex> d;                    // this will hold all cells, row by row
    d.reserve(n * n);                     // total cells = n × n

    for (int i = 0; i < n; i++) {         // i = row index
        for (int j = 0; j < n; j++) {     // j = column index
            if (i == j)
                d.push_back(complex(1, 0));   // on diagonal -> 1 + 0i
            else
                d.push_back(complex(0, 0));   // off diagonal -> 0 + 0i
        }
    }
    return matrix(n, n, d);               // build matrix object with these values
}



matrix matrix::pow(int n) {
    // Doris: check if rows == cols; use identity() for n == 0
// 1. Validate: must be square, non-empty, and n >= 0
    if (rows != cols || rows == 0 || n < 0)
        return matrix();   // empty matrix = error signal

    // 2. Special case: A^0 = identity matrix
    if (n == 0)
        return identity(rows);

    // 3. Start from identity (the "multiplicative 1")
    matrix result = identity(rows);

    // 4. Make a copy of the current matrix (avoid *this)
    matrix base(rows, cols, data);

    // 5. Multiply by base exactly n times
    for (int k = 0; k < n; k++) {
        result = result.multip(base);
    }

    // 6. Return A^n
    return result;
}



