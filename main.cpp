#include <iostream>
#include <string>
#include <limits>
#include "Matrix.h"

Matrix swapRowsByValue(Matrix m,int r1=0,int r2=1){m.swapRowsInPlace(r1,r2);return m;}
Matrix swapColsByValue(Matrix m,int c1=0,int c2=1){m.swapColsInPlace(c1,c2);return m;}
Matrix updateElementByValue(Matrix m,int r=0,int c=0,int val=100){m.set(r,c,val);return m;}

int askInt(std::string prompt){int x;std::cout<<prompt;std::cin>>x;return x;}

int main(){
    std::string file;
    std::cout<<"Enter input filename: ";
    std::cin>>file;
    Matrix A,B;
    if(!Matrix::readTwoMatricesFromFile(file,A,B)){std::cout<<"File error\n";return 1;}

    int choice=0;
    while(choice!=8){
        std::cout<<"\n1.Display\n2.Add\n3.Multiply\n4.Diagonals\n5.Swap Rows\n6.Swap Cols\n7.Update Element\n8.Quit\nChoice: ";
        std::cin>>choice;
        switch(choice){
            case 1: std::cout<<"A:\n"<<A<<"B:\n"<<B; break;
            case 2: std::cout<<"A+B:\n"<<A+B; break;
            case 3: std::cout<<"A*B:\n"<<A*B; break;
            case 4:{int m;std::cout<<"Matrix(1/2):";std::cin>>m;
                Matrix& M=(m==1?A:B);
                std::cout<<"Main="<<M.sumMainDiagonal()<<", Secondary="<<M.sumSecondaryDiagonal()<<"\n";break;}
            case 5:{int m;std::cout<<"Matrix(1/2):";std::cin>>m;int r1=askInt("r1:");int r2=askInt("r2:");
                std::cout<<swapRowsByValue(m==1?A:B,r1,r2);break;}
            case 6:{int m;std::cout<<"Matrix(1/2):";std::cin>>m;int c1=askInt("c1:");int c2=askInt("c2:");
                std::cout<<swapColsByValue(m==1?A:B,c1,c2);break;}
            case 7:{int m;std::cout<<"Matrix(1/2):";std::cin>>m;int r=askInt("r:");int c=askInt("c:");int v=askInt("val:");
                std::cout<<updateElementByValue(m==1?A:B,r,c,v);break;}
        }
    }
    return 0;
}
