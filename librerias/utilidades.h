
#ifndef UTILIDADES_H
#define UTILIDADES_H

#include "modelos.h"

void limpiarBuffer();   //Limpia el buffer del teclado
void leerCadena(char *cadena, int longitud);    //Lee una cadena de texto para longitud poner sizeof(cadena)
int leerEntero();   //Lee y comprueba que sea un numero y no una letra
int leerpositivo(); //Pide un numero al usuario y verifica que sea positivo
float leerpositivodecimal();    //Lo mismo que el entero pero en decimal
int fecha_valida(Fecha *fecha);  //Ingresa una fecha
void leerFecha(Fecha *fecha);    //De la fecha ingresada se verifica que sea valida y Real
int compararFechas(Fecha fecha1, Fecha fecha2); //Compara 2 fechas devuelve 0 si son iguales, 1 si la fecha1 es mayor y devuelve -1 si fecha2 es mayor (Ejemplo fecha1: 12/11/2026 - fecha2: 25/12/2026 retorna -1)  
int CalcularDias(Fecha fecha1, Fecha fecha2);   //Calcula los dias que hay entre 2 fechas la fecha actual es fecha1
Fecha obtenerFechaActual(); //Nos da la fecha actual del sistema

#endif