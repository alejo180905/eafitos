// commands.h
// Header para los comandos de la shell
#ifndef COMMANDS_H
#define COMMANDS_H

void cmd_listar();
void cmd_leer(char *archivo);
void cmd_tiempo();
void cmd_calc(int num1, char operador, int num2);
void cmd_ayuda();
void cmd_salir();
void cmd_crear(char *archivo);
void cmd_historial();
void cmd_eliminar(char *archivo);

#endif