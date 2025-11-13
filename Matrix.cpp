#include "Matrix.h"
#include <cstring>
#include <sstream>

void Matrix::allocate(int n) {
    N = n;
    data = (N > 0) ? new int[N*N]() : nullptr;
}

void Matrix::copyFrom(const Matrix &other) {
    allocate(other.N);
    std::memcpy(data, other.data, sizeof(int)*N*N);
}

Matrix::Matrix(): N(0), data(nullptr) {}
Matrix::Matrix(int n) { allocate(n); }
Matrix::Matrix(const Matrix &other) { copyFrom(other); }

Matrix& Matrix::operator=(const Matrix &other) {
    if (this != &other) {
        delete[] data;
        copyFrom(other);
    }
    return *this;
}
Matrix::~Matrix() { delete[] data; }

int Matrix::size() const { return N; }

int Matrix::get(int r, int c) const {
    if (r<0||r>=N||c<0||c>=N) throw std::out_of_range("index out of range");
    return data[r*N+c];
}

void Matrix::set(int r,int c,int val){
    if (r<0||r>=N||c<0||c>=N) throw std::out_of_range("index out of range");
    data[r*N+c]=val;
}

Matrix Matrix::operator+(const Matrix &o) const {
    if (N!=o.N) throw std::invalid_argument("size mismatch");
    Matrix res(N);
    for (int i=0;i<N*N;++i) res.data[i]=data[i]+o.data[i];
    return res;
}

Matrix Matrix::operator*(const Matrix &o) const {
    if (N!=o.N) throw std::invalid_argument("size mismatch");
    Matrix res(N);
    for (int r=0;r<N;++r)
      for(int c=0;c<N;++c){
        int sum=0;
        for(int k=0;k<N;++k) sum+=get(r,k)*o.get(k,c);
        res.set(r,c,sum);
      }
    return res;
}

std::ostream& operator<<(std::ostream &os,const Matrix &m){
    int n=m.size();
    int width=3;
    for(int r=0;r<n;++r){
        for(int c=0;c<n;++c) os<<std::setw(width)<<m.get(r,c);
        os<<"\n";
    }
    return os;
}

bool Matrix::readTwoMatricesFromFile(const std::string &fname, Matrix &m1, Matrix &m2){
    std::ifstream in(fname);
    if(!in) return false;
    int n; in>>n;
    if(!in) return false;
    Matrix a(n),b(n);
    for(int r=0;r<n;++r)for(int c=0;c<n;++c){int v;in>>v;a.set(r,c,v);}
    for(int r=0;r<n;++r)for(int c=0;c<n;++c){int v;in>>v;b.set(r,c,v);}
    m1=a; m2=b; return true;
}

int Matrix::sumMainDiagonal() const {
    int s=0; for(int i=0;i<N;++i)s+=get(i,i); return s;
}
int Matrix::sumSecondaryDiagonal() const {
    int s=0; for(int i=0;i<N;++i)s+=get(i,N-1-i); return s;
}

void Matrix::swapRowsInPlace(int r1,int r2){
    for(int c=0;c<N;++c) std::swap(data[r1*N+c],data[r2*N+c]);
}
void Matrix::swapColsInPlace(int c1,int c2){
    for(int r=0;r<N;++r) std::swap(data[r*N+c1],data[r*N+c2]);
}
