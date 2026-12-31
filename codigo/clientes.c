#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../librerias/clientes.h"

// copia sin pasarse del tamano del destino
static void copiar(char *destino, const char *origen, int tam) {
    strncpy(destino, origen, tam - 1);
    destino[tam - 1] = '\0';
}

static void llenarDatos(Clientes *c, const char *nombre, const char *direccion,
                        const char *telefono, const char *correo) {
    copiar(c->nombre, nombre, sizeof(c->nombre));
    copiar(c->direccion, direccion, sizeof(c->direccion));
    copiar(c->telefono, telefono, sizeof(c->telefono));
    copiar(c->correo, correo, sizeof(c->correo));
}

int cedulaValida(const char *cedula) {
    int i;
    if (strlen(cedula) != 10) return 0;
    for (i = 0; i < 10; i++)
        if (!isdigit((unsigned char)cedula[i])) return 0;
    return 1;
}

// busca en el ABB: menor va a la izquierda, mayor a la derecha
Clientes *buscarCliente(Clientes *raiz, const char *cedula) {
    int cmp;
    if (raiz == NULL) return NULL;
    cmp = strcmp(cedula, raiz->cedula);
    if (cmp == 0) return raiz;
    if (cmp < 0) return buscarCliente(raiz->izq, cedula);
    return buscarCliente(raiz->der, cedula);
}

static void insertar(Clientes **raiz, Clientes *nuevo) {
    if (*raiz == NULL)
        *raiz = nuevo;
    else if (strcmp(nuevo->cedula, (*raiz)->cedula) < 0)
        insertar(&(*raiz)->izq, nuevo);
    else
        insertar(&(*raiz)->der, nuevo);
}

// valida, crea el nodo con memoria dinamica y lo mete al arbol
int registrarCliente(Clientes **raiz, const char *cedula, const char *nombre,
                     const char *direccion, const char *telefono, const char *correo) {
    Clientes *nuevo;
    if (!cedulaValida(cedula) || nombre[0] == '\0' || strchr(correo, '@') == NULL) return 0;
    if (buscarCliente(*raiz, cedula) != NULL) return 0;       // cedula repetida
    nuevo = calloc(1, sizeof(Clientes));                      // todo en 0 / NULL
    if (nuevo == NULL) return 0;
    strcpy(nuevo->cedula, cedula);
    llenarDatos(nuevo, nombre, direccion, telefono, correo);
    nuevo->estado = 1;
    insertar(raiz, nuevo);
    return 1;
}

int modificarCliente(Clientes *raiz, const char *cedula, const char *nombre,
                     const char *direccion, const char *telefono, const char *correo) {
    Clientes *c = buscarCliente(raiz, cedula);
    if (c == NULL || nombre[0] == '\0' || strchr(correo, '@') == NULL) return 0;
    llenarDatos(c, nombre, direccion, telefono, correo);
    return 1;
}

// eliminar = inactivar, asi las ventas no apuntan a memoria borrada
int cambiarEstadoCliente(Clientes *raiz, const char *cedula, int estado) {
    Clientes *c = buscarCliente(raiz, cedula);
    if (c == NULL) return 0;
    c->estado = estado;
    return 1;
}

void mostrarCliente(Clientes *c) {
    printf("%s | %s | %s | %s | %s | %s\n", c->cedula, c->nombre, c->direccion,
           c->telefono, c->correo, c->estado ? "Activo" : "Inactivo");
}

void mostrarClientes(Clientes *raiz) {      // inorden = ordenados por cedula
    if (raiz == NULL) return;
    mostrarClientes(raiz->izq);
    mostrarCliente(raiz);
    mostrarClientes(raiz->der);
}

void liberarClientes(Clientes *raiz) {      // postorden: hijos primero
    if (raiz == NULL) return;
    liberarClientes(raiz->izq);
    liberarClientes(raiz->der);
    free(raiz);
}
