#ifndef OPERACIONES_H
#define OPERACIONES_H

#include "modelos.h"

int agregarDetalle(DetalleReserva **lista, Medicamentos *m, int cantidad);  //Agrega un medicamento al carrito
void liberarDetalles(DetalleReserva *lista);    //Libera el carrito

int registrarVenta(Venta **ventas, Clientes *c, DetalleReserva *carrito, Fecha fecha);  //Vende y devuelve el numero de venta, 0 si no se pudo
Venta *buscarVenta(Venta *ventas, int codigo);  //Busca una venta por su numero
void mostrarVenta(Venta *v);    //Imprime la venta con su detalle
void mostrarHistorial(Clientes *c); //Imprime las compras de la ultima a la primera

int crearReserva(Clientes *c, DetalleReserva *carrito, Fecha fecha);    //Guarda una reserva sin descontar stock
int cancelarReserva(Clientes *c, int codigo);   //Borra una reserva
int concretarReserva(Venta **ventas, Clientes *c, int codigo, Fecha hoy);   //Convierte la reserva en venta
void mostrarReservas(Clientes *c);  //Imprime las reservas del cliente

int encolarCliente(ColaAtencion *cola, Clientes *c, Fecha fecha);   //Pone al cliente al final de la cola
Turno *siguienteTurno(ColaAtencion *cola);  //Muestra quien sigue sin sacarlo
void mostrarCola(ColaAtencion *cola);   //Imprime la cola
Clientes *atenderTurno(ColaAtencion *cola); //Saca al primero de la cola

int medicamentoReferenciado(Clientes *raiz, Venta *ventas, Medicamentos *m);    //Devuelve 1 si no se puede borrar el medicamento

void liberarCola(ColaAtencion *cola);   //Libera los turnos
void liberarReservasEHistorial(Clientes *raiz); //Libera reservas e historial (antes de liberarClientes)
void liberarVentas(Venta **ventas); //Libera las ventas

#endif
