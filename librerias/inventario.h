#ifndef INVENTARIO_H
#define INVENTARIO_H

#include "modelos.h"
#include "utilidades.h"

int registrarProveedor(Proveedores **inicio, Proveedores **final);
int buscarProveedor(Proveedores *inicio ,char ruc_buscar[]);
/*void listarProveedores();
void insertarMedicamento();
void buscarMedicamento();
void modificarMedicamento();
void eliminar_InactivarMedicamento();
void listarMedicamentos();
void agregarLotemedicamento();
void listarLotesMedicamento();
void calcularStockMedicamento();
void descontarStock();
void consultarStockMinimo();
void consultarLotesCaducar();
void menuInventario();
void liberarInventario();
*/
#endif