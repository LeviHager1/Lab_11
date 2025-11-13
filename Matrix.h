#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <fstream>

class Matrix {
private:
    int N;
    int *data;

    void allocate(int n);
    void copyFrom(const Matrix &other);

public:
    Matrix();
    Matrix(int n);
    Matrix(const Matrix &other);
    Matrix& operator=(const Matrix &other);
    ~Matrix();

    int size() const;
    int get(int r, int c) const;
    void set(int r, int c, int val);

    Matrix operator+(const Matrix &other) const;
    Matrix operator*(const Matrix &other) const;

    friend std::ostream& operator<<(std::ostream &os, const Matrix &m);

    static bool readTwoMatricesFromFile(const std::string &filename, Matrix &m1, Matrix &m2);

    int sumMainDiagonal() const;
    int sumSecondaryDiagonal() const;

    void swapRowsInPlace(int r1, int r2);
    void swapColsInPlace(int c1, int c2);
};

#endif
