// basic_commands.c
// Implementación de comandos básicos
#include "commands.h"
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>

void cmd_listar() {
    DIR *d;
    struct dirent *dir;
    d = opendir(".");
    if (d) {
        while ((dir = readdir(d)) != NULL) {
            printf("%s\n", dir->d_name);
        }
        closedir(d);
    } else {
        perror("opendir");
    }
}

void cmd_leer(char *archivo) {
    FILE *file = fopen(archivo, "r");
    if (!file) {
        perror("fopen");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }

    fclose(file);
}

void cmd_tiempo() {
    // Cambiar el comando para Linux
    system("date");
}

void cmd_calc(int num1, char operador, int num2) {
    int resultado;
    switch (operador) {
        case '+': resultado = num1 + num2; break;
        case '-': resultado = num1 - num2; break;
        case '*': resultado = num1 * num2; break;
        case '/':
            if (num2 == 0) {
                printf("Error: División por cero\n");
                return;
            }
            resultado = num1 / num2;
            break;
        default:
            printf("Operador no válido\n");
            return;
    }
    printf("Resultado: %d\n", resultado);
}

void cmd_ayuda() {
    printf("Comandos disponibles:\n");
    printf("- listar: Lista archivos en el directorio actual\n");
    printf("- leer <archivo>: Muestra el contenido de un archivo\n");
    printf("- tiempo: Muestra la fecha y hora actual\n");
    printf("- calc <num1> <operador> <num2>: Calculadora básica\n");
    printf("- ayuda: Muestra esta lista de comandos\n");
    printf("- salir: Termina la shell\n");
    printf("- crear <archivo>: Crea un archivo vacío\n");
    printf("- eliminar <archivo>: Elimina un archivo\n");
}

void cmd_salir() {
    printf("Saliendo de la shell...\n");
    exit(0);
}