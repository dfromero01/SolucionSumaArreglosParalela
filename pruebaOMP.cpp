#include <iostream>
#include <omp.h> // Librería para el paralelismo

// Definición de parámetros según la guía
#define N 1000        // Cantidad de elementos en los arreglos
#define chunk 100     // Tamaño de los pedazos para cada hilo
#define mostrar 10    // Cantidad de datos a imprimir para verificar

// Prototipo de la función para imprimir
void imprimeArreglo(float* d);

int main()
{
    std::cout << "Sumando Arreglos en Paralelo con OpenMP!\n";

    // Declaración de arreglos
    float a[N], b[N], c[N];
    int i;

    // 1. Inicialización de los arreglos (proceso secuencial)
    for (i = 0; i < N; i++)
    {
        a[i] = i * 10;           // Ejemplo: 0, 10, 20...
        b[i] = (i + 3) * 3.7;    // Ejemplo: 11.1, 14.8...
    }

    int pedazos = chunk;

    // 2. Directiva para realizar la suma en PARALELO
#pragma omp parallel for \
    shared(a, b, c, pedazos) private(i) \
    schedule(static, pedazos)

    for (i = 0; i < N; i++)
    {
        c[i] = a[i] + b[i]; // Cada hilo se encarga de una parte de esta suma
    }

    // 3. Impresión de resultados para comprobar
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo a: " << std::endl;
    imprimeArreglo(a);

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo b: " << std::endl;
    imprimeArreglo(b);

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo resultante c: " << std::endl;
    imprimeArreglo(c);

    return 0;
}

// Función para mostrar los resultados en consola
void imprimeArreglo(float* d)
{
    for (int x = 0; x < mostrar; x++)
    {
        std::cout << d[x] << " - ";
    }
    std::cout << std::endl;
}