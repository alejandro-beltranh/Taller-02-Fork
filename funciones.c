#include "funciones.h"

// Función: leerArchivo, esta funcion lee un archivo de texto con 'n' números enteros separados por espacios
// y retorna un puntero al arreglo cargado en memoria dinámica
int* leerArchivo(const char* nombre, int n) {
    FILE* f = fopen(nombre, "r"); // Abre el archivo en modo lectura
    if (!f) { 
        perror("Error al abrir el archivo"); // Verifica si el archivo no se pudo abrir
        exit(1);
    }

    // Reserva memoria dinámica para 'n' enteros
    int* arreglo = (int*)malloc(n * sizeof(int));
    if (!arreglo) { // Verifica si la memoria fue asignada correctamente
        perror("Error al asignar memoria");
        exit(1);
    }

    // Lee los 'n' números del archivo
    for (int i = 0; i < n; i++) {
        if (fscanf(f, "%d", &arreglo[i]) != 1) { // fscanf devuelve 1 si logra leer un número
            printf("Error: el archivo %s no tiene suficientes números.\n", nombre);
            free(arreglo); // Libera memoria antes de salir
            fclose(f);
            exit(1);
        }
    }

    fclose(f); // se cierra el archivo
    return arreglo; // retorna los el arreglo con los datos leidos

} // cierre de la funcion