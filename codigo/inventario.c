#include<stdio.h>
#include<string.h>

#include "utilidades.h"
#include "modelos.h"
#include "inventario.h"

int registrarProveedor(Proveedores **inicio, Proveedores **final){

    char RUC[15];

    printf("Ingrese el RUC del proveedor a registrar: ");
    leerCadena(RUC, sizeof(RUC));

    if(buscarProveedor(*inicio, RUC) == 1){

        printf("Ya existe proveedor con este RUC");
        return 0;
    }

    Proveedores *nuevo = (Proveedores*)malloc(sizeof(Proveedores));

    printf("Ingrese el nombre del proveedor: ");
    leerCadena(nuevo->nombre, sizeof(nuevo->nombre));

    printf("Ingrese el telefono del proveedor: ");
    leerCadena(nuevo->telefono, sizeof(nuevo->telefono));

    printf("Ingrese el correo del proveedor: ");
    leerCadena(nuevo->correo, sizeof(nuevo->correo));

    strcpy(nuevo->RUC, RUC);

    nuevo->siguiente = NULL;

    if(*inicio == NULL){

        *inicio = nuevo;
        *final = nuevo;

    }
    else{

        (*final)->siguiente = nuevo;
        *final=nuevo;

    }

    return 1;
}


int buscarProveedor(Proveedores *inicio, char ruc_buscar[]){

    while(inicio != NULL){

        if( strcmp(inicio->RUC,ruc_buscar) == 0){

            printf("Ya hay un proveedor registrado con ese RUC\n");
            return 1;
        }

        inicio = inicio->siguiente;
    }

    return 0;
}