#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <complex.h>


//returns the dft coefficients in a dynamically allocated array with size of numValues
_Fcomplex* dft(float* values, int numValues);

#endif