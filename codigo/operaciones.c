#include <stdio.h>
#include <stdlib.h>
#include "../librerias/operaciones.h"
#include "../librerias/utilidades.h"

static int ultimaReserva = 0;

// ---------- lotes ----------

// suma las unidades de los lotes NO caducados
static int stockVigente(Medicamentos *m, Fecha hoy) {
    Lotes *l;
    int suma = 0;
    for (l = m->lotes; l != NULL; l = l->siguiente)
        if (compararFechas(l->fecha_vencimiento, hoy) >= 0) suma += l->cantidad;
    return suma;
}

// lote vigente con stock que caduca antes
static Lotes *loteMasProximo(Medicamentos *m, Fecha hoy) {
    Lotes *l, *mejor = NULL;
    for (l = m->lotes; l != NULL; l = l->siguiente)
        if (l->cantidad > 0 && compararFechas(l->fecha_vencimiento, hoy) >= 0 &&
            (mejor == NULL || compararFechas(l->fecha_vencimiento, mejor->fecha_vencimiento) < 0))
            mejor = l;
    return mejor;
}

// ---------- carrito ----------

int agregarDetalle(DetalleReserva **lista, Medicamentos *m, int cantidad) {
    DetalleReserva *p, *nuevo;
    if (m == NULL || !m->estado || cantidad <= 0) return 0;
    for (p = *lista; p != NULL; p = p->siguiente)
        if (p->medicamento == m) { p->cantidad += cantidad; return 1; }   // ya estaba
    nuevo = malloc(sizeof(DetalleReserva));
    if (nuevo == NULL) return 0;
    nuevo->medicamento = m;
    nuevo->cantidad = cantidad;
    nuevo->siguiente = *lista;
    *lista = nuevo;
    return 1;
}

void liberarDetalles(DetalleReserva *lista) {
    while (lista != NULL) {
        DetalleReserva *borrar = lista;
        lista = lista->siguiente;
        free(borrar);
    }
}

// ---------- ventas ----------

// revisa que alcance TODO el pedido
static int hayStock(DetalleReserva *d, Fecha hoy) {
    for (; d != NULL; d = d->siguiente)
        if (!d->medicamento->estado || stockVigente(d->medicamento, hoy) < d->cantidad)
            return 0;
    return 1;
}

// descuenta lote por lote y anota una linea de detalle por cada uno
static void descontar(Venta *v, DetalleReserva *pedido, Fecha hoy) {
    int falta = pedido->cantidad;
    while (falta > 0) {
        Lotes *l = loteMasProximo(pedido->medicamento, hoy);
        DetalleVenta *d = malloc(sizeof(DetalleVenta));
        if (l == NULL || d == NULL) { free(d); return; }
        d->medicamento = pedido->medicamento;
        d->codigo_lote = l->codigo;
        d->cantidad = (l->cantidad < falta) ? l->cantidad : falta;
        d->precio_unitario = pedido->medicamento->precio_unitario;
        d->siguiente = v->detalle_venta;
        v->detalle_venta = d;
        l->cantidad -= d->cantidad;
        falta -= d->cantidad;
        v->total += d->cantidad * d->precio_unitario;
    }
}

// vende: revisa stock, descuenta lotes y guarda en el historial
int registrarVenta(Venta **ventas, Clientes *c, DetalleReserva *carrito, Fecha fecha) {
    Venta *v;
    Historial *h;
    if (c == NULL || !c->estado || carrito == NULL) return 0;
    if (!hayStock(carrito, fecha)) return 0;

    v = calloc(1, sizeof(Venta));
    h = malloc(sizeof(Historial));
    if (v == NULL || h == NULL) { free(v); free(h); return 0; }
    v->codigo = (*ventas == NULL) ? 1 : (*ventas)->codigo + 1;  // la ultima esta al inicio
    v->fecha = fecha;
    v->cliente = c;
    for (; carrito != NULL; carrito = carrito->siguiente)
        descontar(v, carrito, fecha);

    v->siguiente = *ventas;              // lista general de ventas
    *ventas = v;
    h->venta = v;                        // push en la pila del cliente
    h->siguiente = c->historial;
    c->historial = h;
    return v->codigo;
}

Venta *buscarVenta(Venta *ventas, int codigo) {
    while (ventas != NULL && ventas->codigo != codigo) ventas = ventas->siguiente;
    return ventas;
}

void mostrarVenta(Venta *v) {
    DetalleVenta *d;
    printf("\nVenta #%d  Fecha: %02d/%02d/%04d\n", v->codigo,
           v->fecha.dia, v->fecha.mes, v->fecha.anio);
    printf("Cliente: %s (%s)\n", v->cliente->nombre, v->cliente->cedula);
    for (d = v->detalle_venta; d != NULL; d = d->siguiente)
        printf("  %s | lote %d | %d x %.2f\n", d->medicamento->nombre, d->codigo_lote,
               d->cantidad, d->precio_unitario);
    printf("Total: %.2f\n", v->total);
}

void mostrarHistorial(Clientes *c) {     // del tope hacia abajo = LIFO, sin borrar
    Historial *h;
    if (c->historial == NULL) printf("Sin compras.\n");
    for (h = c->historial; h != NULL; h = h->siguiente)
        mostrarVenta(h->venta);
}

// ---------- reservas ----------

// guarda una copia del pedido sin descontar stock
int crearReserva(Clientes *c, DetalleReserva *carrito, Fecha fecha) {
    Reservas *nueva, **p;
    if (c == NULL || !c->estado || carrito == NULL) return 0;
    nueva = calloc(1, sizeof(Reservas));
    if (nueva == NULL) return 0;
    for (; carrito != NULL; carrito = carrito->siguiente)
        if (!agregarDetalle(&nueva->detalle_reserva, carrito->medicamento, carrito->cantidad)) {
            liberarDetalles(nueva->detalle_reserva);
            free(nueva);
            return 0;
        }
    nueva->codigo = ++ultimaReserva;
    nueva->fecha_reserva = fecha;
    for (p = &c->reservas; *p != NULL; p = &(*p)->siguiente);   // ir al final
    *p = nueva;
    return nueva->codigo;
}

int cancelarReserva(Clientes *c, int codigo) {
    Reservas **p = &c->reservas, *borrar;
    while (*p != NULL && (*p)->codigo != codigo) p = &(*p)->siguiente;
    if (*p == NULL) return 0;
    borrar = *p;
    *p = borrar->siguiente;             // se salta el nodo
    liberarDetalles(borrar->detalle_reserva);
    free(borrar);
    return 1;
}

// convierte la reserva en venta (vuelve a revisar el stock)
int concretarReserva(Venta **ventas, Clientes *c, int codigo, Fecha hoy) {
    Reservas *r = c->reservas;
    int numero;
    while (r != NULL && r->codigo != codigo) r = r->siguiente;
    if (r == NULL) return 0;
    numero = registrarVenta(ventas, c, r->detalle_reserva, hoy);
    if (numero > 0) cancelarReserva(c, codigo);
    return numero;
}

void mostrarReservas(Clientes *c) {
    Reservas *r;
    DetalleReserva *d;
    if (c->reservas == NULL) printf("Sin reservas.\n");
    for (r = c->reservas; r != NULL; r = r->siguiente) {
        printf("Reserva %d (%02d/%02d/%04d)\n", r->codigo, r->fecha_reserva.dia,
               r->fecha_reserva.mes, r->fecha_reserva.anio);
        for (d = r->detalle_reserva; d != NULL; d = d->siguiente)
            printf("  %s x %d\n", d->medicamento->nombre, d->cantidad);
    }
}

// ---------- cola (FIFO) ----------

int encolarCliente(ColaAtencion *cola, Clientes *c, Fecha fecha) {
    Turno *t;
    if (c == NULL || !c->estado) return 0;
    t = malloc(sizeof(Turno));
    if (t == NULL) return 0;
    t->numero = ++cola->contador_turnos;
    t->fecha = fecha;
    t->cliente = c;
    t->siguiente = NULL;
    if (cola->final == NULL) cola->frente = t;     // estaba vacia
    else cola->final->siguiente = t;
    cola->final = t;
    return t->numero;
}

Turno *siguienteTurno(ColaAtencion *cola) {
    return cola->frente;
}

void mostrarCola(ColaAtencion *cola) {
    Turno *t;
    if (cola->frente == NULL) printf("Cola vacia.\n");
    for (t = cola->frente; t != NULL; t = t->siguiente)
        printf("Turno %d - %s\n", t->numero, t->cliente->nombre);
}

// saca el primero; el menu decide si vende o termina sin compra
Clientes *atenderTurno(ColaAtencion *cola) {
    Turno *t = cola->frente;
    Clientes *c;
    if (t == NULL) return NULL;
    c = t->cliente;
    cola->frente = t->siguiente;
    if (cola->frente == NULL) cola->final = NULL;
    free(t);
    return c;
}

// ---------- apoyo y limpieza ----------

static int enReservas(Clientes *raiz, Medicamentos *m) {
    Reservas *r;
    DetalleReserva *d;
    if (raiz == NULL) return 0;
    for (r = raiz->reservas; r != NULL; r = r->siguiente)
        for (d = r->detalle_reserva; d != NULL; d = d->siguiente)
            if (d->medicamento == m) return 1;
    return enReservas(raiz->izq, m) || enReservas(raiz->der, m);
}

// 1 si esta en una venta o reserva: no se puede borrar
int medicamentoReferenciado(Clientes *raiz, Venta *ventas, Medicamentos *m) {
    DetalleVenta *d;
    for (; ventas != NULL; ventas = ventas->siguiente)
        for (d = ventas->detalle_venta; d != NULL; d = d->siguiente)
            if (d->medicamento == m) return 1;
    return enReservas(raiz, m);
}

void liberarCola(ColaAtencion *cola) {
    while (atenderTurno(cola) != NULL);
}

void liberarReservasEHistorial(Clientes *raiz) {
    if (raiz == NULL) return;
    liberarReservasEHistorial(raiz->izq);
    liberarReservasEHistorial(raiz->der);
    while (raiz->reservas != NULL)
        cancelarReserva(raiz, raiz->reservas->codigo);
    while (raiz->historial != NULL) {
        Historial *h = raiz->historial;
        raiz->historial = h->siguiente;
        free(h);
    }
}

void liberarVentas(Venta **ventas) {
    while (*ventas != NULL) {
        Venta *v = *ventas;
        *ventas = v->siguiente;
        while (v->detalle_venta != NULL) {
            DetalleVenta *d = v->detalle_venta;
            v->detalle_venta = d->siguiente;
            free(d);
        }
        free(v);
    }
}
