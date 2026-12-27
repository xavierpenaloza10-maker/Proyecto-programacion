#ifndef MODELOS_H
#define MODELOS_H

typedef struct Clientes Clientes;
typedef struct Medicamentos Medicamentos;
typedef struct Lotes Lotes;
typedef struct Proveedores Proveedores;
typedef struct DetalleReserva DetalleReserva;
typedef struct Reservas Reservas;
typedef struct Venta Venta;
typedef struct DetalleVenta DetalleVenta;
typedef struct Historial Historial;
typedef struct Turno Turno;

typedef struct {

    int dia, mes, anio;

}Fecha;

struct Clientes{

    char cedula[11];
    char nombre[50];
    char direccion[100];
    char telefono[15];
    char correo[50];
    int estado; /// 1 activo, 0 inactivo

    Historial *historial; //Lista ligada historial;
    Clientes *izq, *der;
    Reservas *reservas; //Lista ligada reservas;

};

struct Medicamentos{

    int codigo;
    char nombre[50];
    char principio_activo[50];
    char presentacion[50];
    float precio_unitario;
    Lotes *lotes; //Lista ligada lotes;
    int estado; /// 1 activo, 0 inactivo
    Medicamentos *izq, *der;

};

struct Lotes{

    int codigo;
    Proveedores *proveedor;
    Fecha fecha_vencimiento;
    int cantidad;
    Lotes *siguiente;

};

struct Proveedores{

    char RUC[15];
    char nombre[50];
    char telefono[15];
    char correo[50];
    Proveedores *siguiente;

};

struct DetalleReserva{

    Medicamentos *medicamento;
    int cantidad;
    DetalleReserva *siguiente;

};

struct Reservas{

    int codigo;
    Reservas *siguiente;
    Fecha fecha_reserva;
    DetalleReserva *detalle_reserva;

};

struct Venta{

    int codigo;
    Fecha fecha;
    Clientes *cliente;
    DetalleVenta *detalle_venta;
    float total;
    Venta *siguiente;

};

struct DetalleVenta{

    Medicamentos *medicamento;
    int codigo_lote;
    int cantidad;
    float precio_unitario;
    DetalleVenta *siguiente;
};

struct Historial{

    Venta *venta;
    Historial *siguiente;

};

struct Turno{

    int numero;
    Fecha fecha;
    Clientes *cliente;

    struct Turno *siguiente;

};

typedef struct {
    Turno *frente;
    Turno *final;
    int contador_turnos;

} ColaAtencion;

#endif