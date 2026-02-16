// file_commands.c
// Implementación de comandos avanzados relacionados con archivos
#include "commands.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void cmd_crear(char *archivo) {
    FILE *file = fopen(archivo, "w");
    if (!file) {
        perror("fopen");
        return;
    }
    fclose(file);
    printf("Archivo '%s' creado exitosamente.\n", archivo);
}

void cmd_historial(char *history[], int history_count) {
    printf("Últimos comandos ejecutados:\n");
    for (int i = 0; i < history_count; i++) {
        printf("%d. %s", i + 1, history[i]);
    }
}

void cmd_eliminar(char *archivo) {
    if (unlink(archivo) == 0) {
        printf("Archivo '%s' eliminado exitosamente.\n", archivo);
    } else {
        perror("Error al eliminar el archivo");
    }
}