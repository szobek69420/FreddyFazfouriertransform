#include "transform.h"

#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define PI 3.1415926535898f

_Fcomplex fcadd(_Fcomplex a, _Fcomplex b)
{
	return _FCbuild(crealf(a) + crealf(b), cimagf(a) + cimagf(b));
}

//simple dft things ----------------------------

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


//faz dft things -----------------------------------
_Fcomplex* fft_internal(float* values, int numValues);

_Fcomplex* fft(float* values, int numValues)
{
	//check if the value count is kosher
	if (numValues <= 0)
	{
		printf("fft: numValues must be a power of 2\n");
		return NULL;
	}

	int susAmogus = numValues;
	int isGlobus = 0;
	while (susAmogus&&!isGlobus)
	{
		if ((susAmogus & 1) && susAmogus > 1)
			isGlobus = 69;

		susAmogus >>= 1;
	}
	
	if (isGlobus)
	{
		printf("fft: numValues must be a power of 2\n");
		return NULL;
	}

	//do fft
	return fft_internal(values, numValues);
}

//assumes that numValues is a power of 2
_Fcomplex* fft_internal(float* values, int numValues)
{
	if (numValues == 1)
	{
		_Fcomplex* coeffs = malloc(sizeof(_Fcomplex));
		0[coeffs] = _FCbuild(0[values], 0);
		return coeffs;
	}
	else
	{
		//prepare the data
		float* evenPart = malloc((numValues >> 1) * sizeof(float));
		float* oddPart = malloc((numValues >> 1) * sizeof(float));
		for (int i = 0;i < numValues;i += 2)
		{
			(i >> 1)[evenPart] = i[values];
			(i >> 1)[oddPart] = (i + 1)[values];
		}

		//calculate the two smaller dfts
		_Fcomplex* evenDft = fft_internal(evenPart, numValues >> 1);
		_Fcomplex* oddDft = fft_internal(oddPart, numValues >> 1);

		//merge the coeffs
		_Fcomplex delta = _FCbuild(cosf(2 * PI / numValues), sinf(2 * PI / numValues));
		_Fcomplex lowerHalfOffset = _FCbuild(1, 0);
		_Fcomplex upperHalfOffset = _FCbuild(-1, 0);

		_Fcomplex* coeffs = malloc(numValues * sizeof(_Fcomplex));
		for (int i = 0;i < (numValues >> 1);i++)
		{
			coeffs[i] = fcadd(evenDft[i], _FCmulcc(oddDft[i], lowerHalfOffset));
			coeffs[(numValues>>1)+i] = fcadd(evenDft[i], _FCmulcc(oddDft[i], upperHalfOffset));
		
			lowerHalfOffset = _FCmulcc(lowerHalfOffset, delta);
			upperHalfOffset = _FCmulcc(upperHalfOffset, delta);
		}

		//free the unnecessary data
		free(evenPart);
		free(oddPart);
		free(evenDft);
		free(oddDft);


		return coeffs;
	}
}