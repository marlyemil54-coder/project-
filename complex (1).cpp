#include "complex.h"
#include <iostream>
#include <string>
#include <cmath>
#include <sstream>
using namespace std;
complex::complex() {
	real = 0;
	imag = 0;
}
complex::complex(float r, float im) {
	real = r;
	imag = im;
}
complex complex::add(complex mat2)
{
	return complex(real + mat2.real, imag + mat2.imag);
}

complex complex::subtract(complex mat2)
{
	return complex(real - mat2.real, imag - mat2.imag);
}

complex complex::multip(complex mat2)
{
	float r = (real * mat2.real) - (imag * mat2.imag);
	float im = (imag * mat2.real) + (real * mat2.imag);
	return complex(r, im);

}

complex complex::div(complex mat2)
{
	
		float denom = (mat2.real * mat2.real) + (mat2.imag * mat2.imag);
		if (denom == 0) {
			cout << "Error: Division by zero" << endl;
			return complex();
		}

		float r = ((real * mat2.real) + (imag * mat2.imag)) / denom;
		float im = ((imag * mat2.real) - (real * mat2.imag)) / denom;
		return complex(r, im);
	
}

float complex::getreal()
{
	return real;
}

float complex::getimag()
{
	return imag;
}

string formatFloat(float val) {
	ostringstream oss;
	oss << val;
	return oss.str();
}

string complex::toString()
{
	if (real == 0 && imag == 0) return "0";
	if (real == 0)
		return formatFloat(imag) + "i";
	else if (imag == 0)
		return formatFloat(real);
	else if (imag < 0)
		return formatFloat(real) + formatFloat(imag) + "i";
	else
		return formatFloat(real) + "+" + formatFloat(imag) + "i";
}

//string complex::toString()
//{
//	string newstring;
//	if (real == 0 && imag == 0) return "0";
//	if (real == 0)
//		newstring = to_string(imag) + "i";
//	else if (imag == 0)
//		newstring = to_string(real);
//	else if (imag < 0)
//		newstring = to_string(real) + to_string(imag) + "i";
//	else
//		newstring = to_string(real) + "+" + to_string(imag) + "i";
//	return newstring;
//}





