#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include "modelos.h"

int cargarClientes(Clientes **raiz, const char *ruta);  //Lee clientes.txt, devuelve cuantos cargo o -1
int reporteTop5(Venta *ventas, const char *ruta);   //Reporte de los 5 mas vendidos
int reporteIngresos(Venta *ventas, Fecha desde, Fecha hasta, const char *ruta); //Reporte de ingresos entre 2 fechas

#endif
