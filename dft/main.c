#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "transform.h"

int main()
{
	float testSamples[] = { 0.000000, 0.951057, 0.587785, -0.587786, -0.951056, 0.000000, 0.951057, 0.587785, -0.587785, -0.951056, 0.000000, 0.951056, 0.587784, -0.587786, -0.951056, 0.000000, 0.951057, 0.587784, -0.587787, -0.951056, 0.000001, 0.951057, 0.587785, -0.587787, -0.951056 };

	_Fcomplex* sus = dft(testSamples, 25);
	for (int i = 0;i < 25;i++)
	{
		printf("%d: %f, %f\n", i, cabsf(sus[i]), cargf(sus[i]));
	}

	free(sus);
}