//*************************************************************
// LAB 02
// Realizado por: Alejandro Beltrán Huertas y Mauricio Beltrán Huertas
// Sistemas Operativos
// 27/10/2025
//*******************************************************************

//****************************************************************** 
//Este programa implementa el uso de procesos y comunicación
//entre procesos mediante la función fork() y el uso de pipes.
//Lee dos archivos de texto con números enteros, calcula la suma de cada
//uno en procesos independientes (nieto y segundo hijo), combina los
//resultados en el primer hijo y finalmente el proceso padre muestra
//la suma total en pantalla.
//************************************************************************


#include <stdio.h>
#include <stdlib.h> // Interfaz para funciones como malloc(), free(), atoi(), exit()
#include <unistd.h> // Interfaz para funciones del sistema UNIX como fork(), pipe(), read(), write()
#include <sys/wait.h> // Interfaz para la función wait(), que permite al padre esperar a sus hijos
#include "funciones.h"


int main(int argc, char* argv[]) {
    // Se espera recibir exactamente 5 datos
    if (argc != 5) {
        printf("Uso: %s N1 archivo00 N2 archivo01\n", argv[0]);
        return 1;
    }

// Convierte los datos de texto a enteros
    int N1 = atoi(argv[1]);
    int N2 = atoi(argv[3]);
    char* archivo1 = argv[2];
    char* archivo2 = argv[4];

// Llama a la función para leer ambos archivos
    int *arr1 = leerArchivo(archivo1, N1);
    int *arr2 = leerArchivo(archivo2, N2);

 // Se crean tres pipes
    int pipePadre[2]; // Comunicación del primer hijo hacia el padre
    int pipeNieto[2]; // Comunicación del nieto hacia el primer hijo
    int pipeHijo2[2]; // Comunicación del segundo hijo hacia el primer hijo

// Se inicializan los pipes
    pipe(pipePadre);
    pipe(pipeNieto);
    pipe(pipeHijo2);

    pid_t pid1 = fork(); // Se crea el primer proceso hijo

    if (pid1 == 0) { // Este hijo se encargará de crear al segundo hijo y al nieto,
                     // recibir las sumas parciales de cada uno y sumarlas.
        
        pid_t pid2 = fork(); // Se crea el segundo proceso hijo

        if (pid2 == 0) {    // Este hijo calcula la suma total del arreglo del archivo01
                           // y la envía al primer hijo mediante pipeHijo2.
            
            int sumaB = 0;
            for (int i = 0; i < N2; i++)
                sumaB += arr2[i]; // Suma todos los valores del segundo arreglo



            // Envía la sumaB al primer hijo
            write(pipeHijo2[1], &sumaB, sizeof(int));
            close(pipeHijo2[1]);// Cierra el extremo de escritura del pipe
            // Libera la memoria antes de terminar
            free(arr1);
            free(arr2);
            exit(0); // Finaliza el segundo hijo 
        }

        pid_t pid3 = fork(); // Se crea el nieto 

        if (pid3 == 0) {
            // Este Calcula la suma total del arreglo del archivo00
            // y la envía al primer hijo mediante pipeNieto. 

            int sumaA = 0;
            for (int i = 0; i < N1; i++)
                sumaA += arr1[i]; // Suma todos los valores del primer arreglo

                // Envía la sumaA al primer hijo
            write(pipeNieto[1], &sumaA, sizeof(int));
            close(pipeNieto[1]); // Cierra el extremo de escritura del pipe
            
            // Libera memoria y termina
            free(arr1);
            free(arr2);
            exit(0);
        }

        //El primer hijo espera las sumas de sus dos hijos y 
        // calcula la suma total y la envía al padre.
        int sumaA, sumaB;
        read(pipeNieto[0], &sumaA, sizeof(int)); // Recibe suma del nieto
        read(pipeHijo2[0], &sumaB, sizeof(int)); // Recibe suma del segundo hijo

        int sumaTotal = sumaA + sumaB; // Calcula la suma total
        write(pipePadre[1], &sumaTotal, sizeof(int)); // Envía la suma total al padre
        close(pipePadre[1]); // Cierra el extremo de escritura

        // Espera a que terminen sus hijos
        wait(NULL);
        wait(NULL);
        // Libera memoria y termina
        free(arr1);
        free(arr2);
        exit(0);

    } else {
        // El padre recibe la suma total desde el primer hijo y la imprime.
        int sumaTotal;
        read(pipePadre[0], &sumaTotal, sizeof(int)); // Recibe el resultado final

        // Imprime los resultados en pantalla
        printf("\n===== RESULTADOS =====\n");
        printf("Suma total de archivo00 + archivo01 = %d\n", sumaTotal);
        printf("=======================\n\n");

        // Espera a que termine el primer hijo
        wait(NULL);

        // Libera memoria usada
        free(arr1);
        free(arr2);
    }

    return 0; // Fin del programa principal
}

