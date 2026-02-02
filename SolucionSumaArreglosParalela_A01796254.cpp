#include <iostream>
#include <vector>
#include <cstdlib> // Para rand() y srand()
#include <ctime>   // Para time()
#include <omp.h>   // Librería obligatoria de OpenMP

using namespace std;

int main() {
    // 1. Configuración de variables
    const int N = 1000; // Tamaño del arreglo
    vector<int> A(N);
    vector<int> B(N);
    vector<int> C(N); // Arreglo para el resultado

    // Semilla para generar números aleatorios distintos en cada ejecución
    srand(time(0));

    // 2. Llenado de arreglos con valores aleatorios (Serie)
    // Esto se suele hacer en serie, aunque también podría paralelizarse.
    for (int i = 0; i < N; i++) {
        A[i] = rand() % 100; // Valores entre 0 y 99
        B[i] = rand() % 100;
    }

    cout << "Iniciando suma paralela de " << N << " elementos..." << endl;

    // 3. Realizar el FOR paralelo con OpenMP
    // #pragma omp parallel for: Indica que el ciclo for siguiente se dividirá entre los hilos disponibles
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        C[i] = A[i] + B[i];
        
        // Opcional: Descomenta la siguiente línea para ver qué hilo procesa qué índice (puede desordenar la salida)
        // printf("Hilo %d calculando índice %d\n", omp_get_thread_num(), i);
    }

    // 4. Imprimir resultados para comprobación
    // Solo imprimiremos los primeros 10 elementos para no saturar la pantalla
    cout << "\n--- Verificación de los primeros 10 resultados ---" << endl;
    cout << "Indice\tA\t+\tB\t=\tC (Suma)" << endl;
    cout << "--------------------------------------------------" << endl;
    
    for (int i = 0; i < 10; i++) {
        cout << i << "\t" << A[i] << "\t+\t" << B[i] << "\t=\t" << C[i] << endl;
    }
    
    cout << "..." << endl; // Indicar que hay más elementos

    return 0;
}