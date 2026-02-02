#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "transform.h"

int main()
{
	const int SAMPLE_LENGTH = 0x400000;
	float* testSamples = malloc(SAMPLE_LENGTH * sizeof(float));
	for (int i = 0;i < SAMPLE_LENGTH;i++)
	{
		testSamples[i] = sinf(2 * 3.1415926535898f * i / (float)SAMPLE_LENGTH);
	}

	printf("dft started: \n");

	_Fcomplex* sus = fft(testSamples, SAMPLE_LENGTH);
	for (int i = 0;i < 16;i++)
	{
		printf("%d: %f, %f\n", i, cabsf(sus[i]), cargf(sus[i]));
	}

	free(sus);
}