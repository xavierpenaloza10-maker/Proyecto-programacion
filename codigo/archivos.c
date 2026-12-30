#include <stdio.h>
#include <stdlib.h>
#include "../librerias/archivos.h"
#include "../librerias/clientes.h"
#include "../librerias/utilidades.h"

// formato: cedula;nombre;direccion;telefono;correo;estado
int cargarClientes(Clientes **raiz, const char *ruta) {
    FILE *arch = fopen(ruta, "r");
    char linea[300], cedula[11], nombre[50], direccion[100], telefono[15], correo[50];
    int estado, total = 0;
    if (arch == NULL) return -1;
    while (fgets(linea, sizeof(linea), arch) != NULL) {
        if (sscanf(linea, "%10[^;];%49[^;];%99[^;];%14[^;];%49[^;];%d",
                   cedula, nombre, direccion, telefono, correo, &estado) != 6)
            continue;                                   // linea mal escrita
        if (registrarCliente(raiz, cedula, nombre, direccion, telefono, correo)) {
            cambiarEstadoCliente(*raiz, cedula, estado != 0);
            total++;
        }
    }
    fclose(arch);
    return total;
}

typedef struct Conteo {       // lista temporal solo para el reporte
    Medicamentos *med;
    int cantidad;
    struct Conteo *siguiente;
} Conteo;

static void sumar(Conteo **lista, Medicamentos *m, int cantidad) {
    Conteo *c;
    for (c = *lista; c != NULL; c = c->siguiente)
        if (c->med == m) { c->cantidad += cantidad; return; }
    c = malloc(sizeof(Conteo));
    if (c == NULL) return;
    c->med = m;
    c->cantidad = cantidad;
    c->siguiente = *lista;
    *lista = c;
}

// suma lo vendido por medicamento y escribe los 5 mayores
int reporteTop5(Venta *ventas, const char *ruta) {
    FILE *arch = fopen(ruta, "w");
    Conteo *lista = NULL, *c, *mayor;
    DetalleVenta *d;
    int i;
    if (arch == NULL) return 0;
    for (; ventas != NULL; ventas = ventas->siguiente)
        for (d = ventas->detalle_venta; d != NULL; d = d->siguiente)
            sumar(&lista, d->medicamento, d->cantidad);

    fprintf(arch, "TOP 5 MEDICAMENTOS MAS VENDIDOS\n");
    for (i = 1; i <= 5; i++) {
        mayor = NULL;
        for (c = lista; c != NULL; c = c->siguiente)
            if (c->cantidad > 0 && (mayor == NULL || c->cantidad > mayor->cantidad))
                mayor = c;
        if (mayor == NULL) break;
        fprintf(arch, "%d. %s (%d): %d unidades\n", i, mayor->med->nombre,
                mayor->med->codigo, mayor->cantidad);
        mayor->cantidad = 0;                    // para no repetirlo
    }
    while (lista != NULL) {
        c = lista;
        lista = lista->siguiente;
        free(c);
    }
    fclose(arch);
    return 1;
}

// suma las ventas entre dos fechas
int reporteIngresos(Venta *ventas, Fecha desde, Fecha hasta, const char *ruta) {
    FILE *arch;
    float total = 0;
    if (compararFechas(desde, hasta) > 0)
        return 0;
    arch = fopen(ruta, "w");
    if (arch == NULL) return 0;
    fprintf(arch, "INGRESOS DEL %02d/%02d/%04d AL %02d/%02d/%04d\n", desde.dia,
            desde.mes, desde.anio, hasta.dia, hasta.mes, hasta.anio);
    for (; ventas != NULL; ventas = ventas->siguiente)
        if (compararFechas(ventas->fecha, desde) >= 0 && compararFechas(ventas->fecha, hasta) <= 0) {
            fprintf(arch, "Venta #%d  %02d/%02d/%04d  %.2f\n", ventas->codigo,
                    ventas->fecha.dia, ventas->fecha.mes, ventas->fecha.anio, ventas->total);
            total += ventas->total;
        }
    fprintf(arch, "TOTAL: %.2f\n", total);
    fclose(arch);
    return 1;
}
