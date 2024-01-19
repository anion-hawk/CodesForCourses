#ifndef __MATRIX_HPP__
#define __MATRIX_HPP__

#include <bits/stdc++.h>

using namespace std;

class Matrix
{
private:
    int n, m; // n rows, m columns
    vector<vector<double>> mat;

public:
    Matrix(int rows = 4, int columns = 4)
    {
        n = rows;
        m = columns;
        mat.resize(n);
        for (int i = 0; i < n; i++)
            mat[i].resize(m);
    }

    Matrix(const vector<vector<double>> &matrix)
    {
        n = matrix.size();
        m = matrix[0].size();
        mat = matrix;
    }

    Matrix(const Matrix &matrix)
    {
        n = matrix.n;
        m = matrix.m;
        mat = matrix.mat;
    }

    ~Matrix()
    {
        mat.clear();
    }

    bool setElement(int row, int column, double value)
    {
        if (row >= n || column >= m)
            return false;
        mat[row][column] = value;
        return true;
    }

    vector<vector<double>> getMatrix() const
    {
        return mat;
    }

    int getRowDim() const
    {
        return n;
    }

    int getColumnDim() const
    {
        return m;
    }

    double determinant() const
    {
        if (n != m)
            return 0;
        if (n == 1)
            return mat[0][0];
        if (n == 2)
            return mat[0][0] * mat[1][1] - mat[0][1] * mat[1][0];
        double det = 0;
        for (int i = 0; i < n; i++)
        {
            Matrix sub(n - 1, n - 1);
            for (int j = 1; j < n; j++)
                for (int k = 0; k < n; k++)
                    if (k != i)
                        sub.mat[j - 1][k < i ? k : k - 1] = mat[j][k];
            det += (i % 2 == 0 ? 1 : -1) * mat[0][i] * sub.determinant();
        }
        return det;
    }

    bool operator==(const Matrix &matrix) const
    {
        if (n != matrix.n || m != matrix.m)
            return false;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (mat[i][j] != matrix.mat[i][j])
                    return false;
        return true;
    }

    Matrix operator+(const Matrix &matrix) const
    {
        if (n != matrix.n || m != matrix.m)
            return Matrix();
        Matrix result(n, m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                result.mat[i][j] = mat[i][j] + matrix.mat[i][j];
        return result;
    }

    Matrix operator-(const Matrix &matrix) const
    {
        if (n != matrix.n || m != matrix.m)
            return Matrix();
        Matrix result(n, m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                result.mat[i][j] = mat[i][j] - matrix.mat[i][j];
        return result;
    }

    Matrix operator*(const double &k) const
    {
        Matrix result(n, m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                result.mat[i][j] = mat[i][j] * k;
        return result;
    }

    Matrix operator/(const double &k) const
    {
        Matrix result(n, m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                result.mat[i][j] = mat[i][j] / k;
        return result;
    }

    Matrix operator*(const Matrix &matrix) const
    {
        if (m != matrix.n)
            return Matrix();
        Matrix result(n, matrix.m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < matrix.m; j++)
                for (int k = 0; k < m; k++)
                    result.mat[i][j] += mat[i][k] * matrix.mat[k][j];
        return result;
    }

    Matrix transpose() const
    {
        Matrix result(m, n);
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                result.mat[i][j] = mat[j][i];
        return result;
    }

    void print(ostream &stream_out = cout) const
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m - 1; j++)
                stream_out << mat[i][j] << " ";
            stream_out << mat[i][m - 1] << endl;
        }
    }

    static Matrix identity(int dim)
    {
        Matrix result(dim, dim);
        for (int i = 0; i < dim; i++)
            result.mat[i][i] = 1;
        return result;
    }
};

#endif // __MATRIX_HPP__