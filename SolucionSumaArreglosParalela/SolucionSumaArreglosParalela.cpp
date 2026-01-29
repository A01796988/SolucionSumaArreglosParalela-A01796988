// SolucionSumaArreglosParalela.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

//#include "pch.h"
#include <iostream>
#include <omp.h>
#include <cstdlib>
#include <ctime>

#define N 2000
#define chunk 100
#define mostrar 10

void imprimeArreglo(float* d);

int main()
{
	std::cout << "Sumando Arreglos en Paralelo!\n";
	float a[N], b[N], c[N];
	int i;

	srand((unsigned)time(nullptr));  // Semilla para números aleatorios

	for (i = 0; i < N; i++)
	{
		a[i] = (rand() % 10000) / 100.0f;   // 0.00 a 99.99
		b[i] = (rand() % 10000) / 100.0f;   // 0.00 a 99.99
	}
	int pedazos = chunk;

#pragma omp parallel for \
	shared(a, b, c, pedazos) private(i) \
	schedule(static, pedazos)

	for (i = 0; i < N; i++)
		c[i] = a[i] + b[i];

	std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo a: " << std::endl;
	imprimeArreglo(a);
	std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo b: " << std::endl;
	imprimeArreglo(b);
	std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo c: " << std::endl;
	imprimeArreglo(c);
}

void imprimeArreglo(float* d)
{
	for (int x = 0; x < mostrar; x++)
		std::cout << d[x] << " - ";
	std::cout << std::endl;
}
