#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <complex.h>


//returns the dft coefficients in a dynamically allocated array with size of numValues
_Fcomplex* dft(float* values, int numValues);


//numValues must be a power of 2, otherwise a NULL pointer is returned
//returns the dft coefficients in a dynamically allocated array with size of numValues
_Fcomplex* fft(float* values, int numValues);

#endif