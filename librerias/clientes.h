#ifndef CLIENTES_H
#define CLIENTES_H
 
#include "modelos.h"
 
int cedulaValida(const char *cedula);   //Comprueba que la cedula tenga 10 numeros
Clientes *buscarCliente(Clientes *raiz, const char *cedula);    //Busca en el arbol, devuelve NULL si no existe
int registrarCliente(Clientes **raiz, const char *cedula, const char *nombre, const char *direccion, const char *telefono, const char *correo);   //Crea un cliente y lo mete al arbol, devuelve 1 si se pudo
int modificarCliente(Clientes *raiz, const char *cedula, const char *nombre, const char *direccion, const char *telefono, const char *correo);    //Cambia los datos menos la cedula
int cambiarEstadoCliente(Clientes *raiz, const char *cedula, int estado);   //1 activo, 0 inactivo (sirve para eliminar)
void mostrarCliente(Clientes *c);   //Imprime un cliente
void mostrarClientes(Clientes *raiz);   //Imprime todos ordenados por cedula
void liberarClientes(Clientes *raiz);   //Libera la memoria del arbol
 
#endif
