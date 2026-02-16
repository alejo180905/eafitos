// shell_loop.c
// Implementación del bucle REPL para la shell
#include "shell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "commands.h"
#define MAX_HISTORY 10

char *history[MAX_HISTORY];
int history_count = 0;

void add_to_history(const char *command) {
    if (history_count < MAX_HISTORY) {
        history[history_count++] = strdup(command);
    } else {
        free(history[0]);
        for (int i = 1; i < MAX_HISTORY; i++) {
            history[i - 1] = history[i];
        }
        history[MAX_HISTORY - 1] = strdup(command);
    }
}

void shell_loop() {
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    while (1) {
        printf("EAFITos> ");
        nread = getline(&line, &len, stdin);
        if (nread == -1) {
            perror("getline");
            break;
        }

        // Parsear y ejecutar el comando
        add_to_history(line);
        if (strcmp(line, "salir\n") == 0) {
            cmd_salir();
        } else if (strcmp(line, "listar\n") == 0) {
            cmd_listar();
        } else if (strncmp(line, "leer ", 5) == 0) {
            char *archivo = strtok(line + 5, " \n");
            if (archivo) {
                cmd_leer(archivo);
            } else {
                printf("Uso: leer <archivo>\n");
            }
        } else if (strcmp(line, "tiempo\n") == 0) {
            cmd_tiempo();
        } else if (strncmp(line, "calc ", 5) == 0) {
            int num1, num2;
            char operador;
            if (sscanf(line + 5, "%d %c %d", &num1, &operador, &num2) == 3) {
                cmd_calc(num1, operador, num2);
            } else {
                printf("Uso: calc <num1> <operador> <num2>\n");
            }
        } else if (strncmp(line, "crear ", 6) == 0) {
            char *archivo = strtok(line + 6, " \n");
            if (archivo) {
                cmd_crear(archivo);
            } else {
                printf("Uso: crear <archivo>\n");
            }
        } else if (strcmp(line, "historial\n") == 0) {
            cmd_historial(history, history_count);
        } else if (strcmp(line, "ayuda\n") == 0) {
            cmd_ayuda();
        } else if (strncmp(line, "eliminar ", 9) == 0) {
            char *archivo = strtok(line + 9, " \n");
            if (archivo) {
                cmd_eliminar(archivo);
            } else {
                printf("Uso: eliminar <archivo>\n");
            }
        } else {
            printf("Comando no reconocido: %s", line);
        }
    }

    free(line);
}