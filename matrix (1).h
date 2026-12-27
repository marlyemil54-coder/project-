#pragma once
#include <iostream>
#include <string>
#include <cmath>
using namespace std;
#include "complex.h"
#include <vector>

class matrix
{
private:
    int rows;
    int cols;
    vector<complex> data;

public:
    matrix();
    matrix(int r, int c, vector<complex> d);

    int getRows();
    int getCols();
    complex getElement(int r, int c);
    void setElement(int r, int c, complex val);
    string toString();

    matrix add(matrix mat2);      //////// Abanoub
    matrix subtract(matrix mat2); //////// Abanoub
    matrix multip(matrix mat2);   //////// Micho
    matrix tran();                 //////// Micho
    matrix div(matrix mat2);      //////// Marly
    complex det();                 //////// Jovan
    matrix inverse();              //////// Jovan
    static matrix identity(int n); //////// Doris
    matrix pow(int n);             //////// Doris


};

