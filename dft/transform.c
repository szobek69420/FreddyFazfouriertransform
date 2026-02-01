#include "transform.h"

#include <stdlib.h>
#include <math.h>

#define PI 3.1415926535898f

_Fcomplex fcadd(_Fcomplex a, _Fcomplex b)
{
	return _FCbuild(crealf(a) + crealf(b), cimagf(a) + cimagf(b));
}

_Fcomplex calculateDftCoeff(float* values, int numValues, float freq);

_Fcomplex* dft(float* values, int numValues)
{
	_Fcomplex* coeffs = malloc(numValues * sizeof(_Fcomplex));
	
	for (int i = 0;i < numValues;i++)
		coeffs[i] = calculateDftCoeff(values, numValues, 2.0f * PI * i / numValues);

	return coeffs;
}

_Fcomplex calculateDftCoeff(float* values, int numValues, float freq)
{
	_Fcomplex delta = _FCbuild(cosf(freq), sinf(freq));
	_Fcomplex currentFreqValue = _FCbuild(1.0f, 0.0f);	//the current value of the compared frequency

	_Fcomplex coeff = _FCbuild(0.0f, 0.0f);

	for (int i = 0;i < numValues;i++)
	{
		coeff = fcadd(coeff, _FCmulcr(currentFreqValue, values[i]));
		currentFreqValue = _FCmulcc(currentFreqValue, delta);		//step the sampling part
	}

	return coeff;
}