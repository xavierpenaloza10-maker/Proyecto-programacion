#ifndef INVENTARIO_H
#define INVENTARIO_H

#include "modelos.h"
#include "utilidades.h"

int registrarProveedor(Proveedores **inicio, Proveedores **final);
Proveedores *buscarProveedor(Proveedores *inicio ,char ruc_buscar[]);
void listarProveedores(Proveedores *inicio);
int insertarMedicamento(Medicamentos ** raiz, Medicamentos nuevo);
Medicamentos *buscarMedicamento(Medicamentos *raiz, int codigo_buscar);
int modificarMedicamento(Medicamentos *raiz, int codigo_buscar);

int eliminarOInactivarMedicamento(Medicamentos **raiz, int codigo, Venta *ventas, Clientes *clientes);
int estaEnReservas(Clientes *referencia, Medicamentos *med);
int estaEnVentas(Venta *referencia, Medicamentos *med);
int tieneExistencias(Lotes *referencia);
void liberarLotes(Lotes *lotes);
void eliminarNodoABB(Medicamentos **raiz, int codigo);
Medicamentos *encontrarMinimo(Medicamentos *nodo);

void listarMedicamentos(Medicamentos *raiz);

int agregarLotemedicamento(Medicamentos *mediraiz, Proveedores *refproveedor, int codigo_medicamento, int codigo_lote, char RUC_proveedor[], Fecha fecha_vencimiento, int cantidad);
int existeLote(Lotes *buscar, int codigo);

void listarLotesMedicamento(Medicamentos *med_raiz, int codigo_medicamento);
int calcularStockMedicamento(Medicamentos *med, Fecha fecha_actual);
int descontarStock(Medicamentos *med, int cantidad_solicitada, Fecha fecha_actual, DetalleVenta **venta);
void consultarStockMinimo(Medicamentos *med, int minimo, Fecha fecha_actual);
void consultarLotesCaducar(Medicamentos *med, Fecha fecha_actual);
void menuInventario(Medicamentos **raizMed, Proveedores **listaProv, Venta *ventas, Clientes *clientes, Fecha fecha_actual);
void liberarInventario(Medicamentos **raizMed, Proveedores **listaProv);

#endif