#pragma once
#include <string>
using namespace std;
class complex
{
	private:
		float real, imag;
	public:
		complex();
		complex(float r, float im);

		complex add(complex mat2); /////// Abanoub
		complex subtract(complex mat2); ///////// Abanoub
		complex multip(complex mat2);  //////// Micho
		complex div(complex mat2); //////// Marly
		
		float getreal();
		float getimag();
		string toString();
};

