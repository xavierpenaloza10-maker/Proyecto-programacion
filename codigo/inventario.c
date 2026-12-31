#include<stdio.h>
#include<string.h>

#include "utilidades.h"
#include "modelos.h"
#include "inventario.h"
#include "operaciones.h"

int registrarProveedor(Proveedores **inicio, Proveedores **final){

    char RUC[15];

    printf("Ingrese el RUC del proveedor a registrar: ");
    leerCadena(RUC, sizeof(RUC));

    if(buscarProveedor(*inicio, RUC) != NULL){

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


Proveedores *buscarProveedor(Proveedores *inicio, char ruc_buscar[]){

    while(inicio != NULL){

        if( strcmp(inicio->RUC,ruc_buscar) == 0){

            printf("Ya hay un proveedor registrado con ese RUC\n");
            return inicio;
        }

        inicio = inicio->siguiente;
    }

    return inicio;
}

void listarProveedores(Proveedores *inicio){

    if(inicio == NULL){

        printf("\nNo hay ningun proveedor registrado\n");
        return;
    }

    printf("=================LISTA PROVEEDORES=================\n");
    printf("|RUC|NOMBRE|TELEFONO|CORREO|\n");

    while(inicio != NULL){

        printf("|%s|%s|%s|%s|\n", inicio->RUC, inicio->nombre, inicio->telefono, inicio->correo);
        inicio = inicio->siguiente;
    }
}

int insertarMedicamento(Medicamentos **raiz, Medicamentos nuevo){

    if(*raiz == NULL){

        Medicamentos *nodo = (Medicamentos *)malloc(sizeof(Medicamentos));
        *nodo = nuevo;
        nodo->der = NULL;
        nodo->izq = NULL;
        nodo->lotes = NULL;

        *raiz= nodo;

        return 0;
    }

    if((*raiz)->codigo > nuevo.codigo){

        return insertarMedicamento(&(*raiz)->izq, nuevo);
    
    }else if((*raiz)->codigo < nuevo.codigo){

        return insertarMedicamento(&(*raiz)->der, nuevo);
    
    }else

        return 1;
}

Medicamentos *buscarMedicamento(Medicamentos *raiz, int codigo_buscar){

    if(raiz == NULL){

        return NULL;
    }

    if(raiz->codigo == codigo_buscar){

        return raiz;
    }
    else if(raiz->codigo> codigo_buscar){

        return buscarMedicamento(raiz->izq, codigo_buscar);

    }else if(raiz->codigo < codigo_buscar){

        return buscarMedicamento(raiz->der, codigo_buscar);
    }
}

int modificarMedicamento(Medicamentos *raiz, int codigo_buscar) {

    Medicamentos *med = buscarMedicamento(raiz, codigo_buscar);

    if (med == NULL) {

        return 0;
    }

    printf("Ingrese el nombre del medicamento: ");
    leerCadena(med->nombre, sizeof(med->nombre));

    printf("Ingrese el principio activo: ");
    leerCadena(med->principio_activo, sizeof(med->principio_activo));

    printf("Ingrese la presentacion: ");
    leerCadena(med->presentacion, sizeof(med->presentacion));

    printf("Ingrese el precio unitario: ");
    med->precio_unitario = leerpositivodecimal();

    do {
        printf("Ingrese el estado del medicamento (1 = Activo, 0 = Inactivo): ");
        med->estado = leerEntero();

        if (med->estado != 1 && med->estado != 0) {

            printf("Estado invalido. Debe ser 1 o 0.\n");
        }

    } while (med->estado != 1 && med->estado != 0);

    return 1;
}

int eliminarOInactivarMedicamento(Medicamentos **raiz, int codigo, Venta *ventas, Clientes *clientes){

    Medicamentos *med = buscarMedicamento(*raiz, codigo);

    if(med == NULL){

        printf("No se encontro un medicamento con ese codigo\n");
        return 0;
    }

    if (tieneExistencias(med->lotes) || estaEnVentas(ventas, med) || estaEnReservas(clientes, med)) {
        med->estado = 0;
        printf("El medicamento tiene stock o referencias en ventas/reservas. Se marco como inactivo.\n");
        return 1;
    }

    liberarLotes(med->lotes);
    med->lotes = NULL;
    eliminarNodoABB(raiz, codigo);
    printf("Medicamento eliminado fisicamente.\n");
    return 1;

}

int tieneExistencias(Lotes *referencia){

    if(referencia == NULL){

        return 0;
    }
    else if(referencia->cantidad > 0)

        return 1;

    return tieneExistencias(referencia->siguiente);
}

int estaEnVentas(Venta *referencia, Medicamentos *med){

    while(referencia != NULL){

        DetalleVenta *det = referencia->detalle_venta;

        while(det != NULL){

            if(det->medicamento == med){

                return 1;
            }

            det = det->siguiente;
        }

        referencia = referencia->siguiente;
    }

    return 0;
}

int estaEnReservas(Clientes *referencia, Medicamentos *med){

    if(referencia == NULL){

        return 0;
    }

    Reservas *res = referencia->reservas;

    while(res != NULL){

        DetalleReserva *det = res->detalle_reserva;

        while(det != NULL){

            if(det->medicamento == med){

                return 1;
            }

            det = det->siguiente;
        }

        res = res->siguiente;
    }

    if (estaEnReservas(referencia->izq, med)) return 1;
    if (estaEnReservas(referencia->der, med)) return 1;

    return 0;
}

void liberarLotes(Lotes *lotes) {

    while (lotes != NULL) {

        Lotes *temp = lotes;
        lotes = lotes->siguiente;
        free(temp);
    }
}

Medicamentos *encontrarMinimo(Medicamentos *nodo) {

    while (nodo != NULL && nodo->izq != NULL) {

        nodo = nodo->izq;
    }
    return nodo;
}

void eliminarNodoABB(Medicamentos **raiz, int codigo){

    if (*raiz == NULL) {
        return;
    }

    if (codigo < (*raiz)->codigo) {

        eliminarNodoABB(&((*raiz)->izq), codigo);

    } else if (codigo > (*raiz)->codigo) {

        eliminarNodoABB(&((*raiz)->der), codigo);

    } else {

        // Caso 1 (0 hijos) y Caso 2 (1 hijo)
        if ((*raiz)->izq == NULL) {

            Medicamentos *temp = *raiz;
            *raiz = (*raiz)->der;
            free(temp);

        } else if ((*raiz)->der == NULL) {

            Medicamentos *temp = *raiz;
            *raiz = (*raiz)->izq;
            free(temp);
        } else {

            // Caso 3 (2 hijos): buscar el sucesor inorden
            Medicamentos *sucesor = encontrarMinimo((*raiz)->der);

            (*raiz)->codigo = sucesor->codigo;
            strcpy((*raiz)->nombre, sucesor->nombre);
            strcpy((*raiz)->principio_activo, sucesor->principio_activo);
            strcpy((*raiz)->presentacion, sucesor->presentacion);
            (*raiz)->precio_unitario = sucesor->precio_unitario;
            (*raiz)->estado = sucesor->estado;
            (*raiz)->lotes = sucesor->lotes;

            eliminarNodoABB(&((*raiz)->der), sucesor->codigo);
        }
    }
}

void listarMedicamentos(Medicamentos *raiz){

    if(raiz == NULL){

        return;
    }

    /*printf("=================LISTA MEDICAMENTOS=================\n");
    printf("|CODIGO|NOMBRE|PRINCIPIO ACTIVO|PRESENTACION|PRECIO UNITARIO|ESTADO|\n");*/

    listarMedicamentos(raiz->izq);
    printf("|%s|%s|%s|%s|%.2f|%d|\n");
    listarMedicamentos(raiz->der);

}

int agregarLotemedicamento(Medicamentos *mediraiz, Proveedores *refproveedor, int codigo_medicamento, int codigo_lote, char RUC_proveedor[], Fecha fecha_vencimiento, int cantidad){

    Medicamentos *med = buscarMedicamento(mediraiz, codigo_medicamento);

    if(med == NULL){

        printf("No hay un medicamente con ese codigo no se le puede anexar el Lote\n");
        return 0;
    }

    Proveedores *pro = buscarProveedor(refproveedor, RUC_proveedor);

    if(pro == NULL){

        printf("No se encontro ningun proveedor con ese RUC no se puede registrar el Lote\n");
        return 0;
    }

    if( existeLote(med->lotes, codigo_lote)){

        return 1;
    }

    Lotes *nodo = (Lotes*)malloc(sizeof(Lotes));

    nodo->cantidad= cantidad;
    nodo->codigo = codigo_lote;
    nodo->fecha_vencimiento = fecha_vencimiento;
    nodo->proveedor = pro;
    nodo->siguiente = NULL;

    if (med->lotes == NULL || compararFechas(fecha_vencimiento, med->lotes->fecha_vencimiento) < 0){

        nodo->siguiente = med->lotes;
        med->lotes = nodo;

    }else{

        Lotes *actual = med->lotes;

        while (actual->siguiente != NULL && compararFechas(actual->siguiente->fecha_vencimiento, fecha_vencimiento) <= 0) {

            actual = actual->siguiente;
        }
        nodo->siguiente = actual->siguiente;
        actual->siguiente = nodo;

    }

    return 1;
}

int existeLote(Lotes *buscar, int codigo){

    while(buscar != NULL){

        if(buscar->codigo == codigo){

            printf("El codigo esta asignado a otro Lote de este medicamento\n");
            return 1;
        }

        buscar= buscar->siguiente;
    }

    return 0;
}

void listarLotesMedicamento(Medicamentos *med_raiz, int codigo_medicamento){

    Medicamentos *med = buscarMedicamento(med_raiz, codigo_medicamento);

    if(med == NULL){

        printf("No hay un medicamento con ese codigo\n");
        return;
    }

    printf("=================LISTA LOTES=================\n");
    printf("|CODIGO|PROVEEDOR|RUC PROVEEDOR|FECHA VENCIMIENTO|CANTIDAD|\n");

    while(med->lotes != NULL){

        printf("|%s|%s|%s|%s|%s|%d|\n", med->lotes->codigo, med->lotes->proveedor->nombre, med->lotes->proveedor->RUC, med->lotes->fecha_vencimiento, med->lotes->cantidad);

        med->lotes = med->lotes->siguiente;
    }

}

int calcularStockMedicamento(Medicamentos *med, Fecha fecha_actual){

    int total=0;

    if(med == NULL){

        printf("No existe ese medicamento con ese codigo\n");
        return total;
    }

    while(med->lotes != NULL){

        if(compararFechas(med->lotes->fecha_vencimiento, fecha_actual) >= 0)
        
            total+=med->lotes->cantidad;

        med->lotes = med->lotes->siguiente;
    }

    return total;
}

int descontarStock(Medicamentos *med, int cantidad_solicitada, Fecha fecha_actual, DetalleVenta **venta){

    if(med == NULL){

        printf("No existe ese medicamento\n");
        return 0;
    }
    if(med->estado == 0){

        printf("El medicamento esta inactivo");
        return 0;
    }

    if(calcularStockMedicamento(med, fecha_actual) < (*venta)->cantidad){

        printf("No hay el suficiente stock para la cantidad de medicamentos requeridos");
        return 0;
    }

    int restante = cantidad_solicitada;
    Lotes *actual = med->lotes; 

    while (actual != NULL && restante > 0) {
        
        if (actual->cantidad > 0 && compararFechas(actual->fecha_vencimiento, fecha_actual) >= 0) {
            int tomar;

            if (restante < actual->cantidad) {
                tomar = restante;
            } else {
                tomar = actual->cantidad;
            }

            actual->cantidad -= tomar;
            restante -= tomar;

            DetalleVenta *nodo = (DetalleVenta *)malloc(sizeof(DetalleVenta));
            if (nodo == NULL) {
                return 0;
            }

            nodo->medicamento = med;
            nodo->codigo_lote = actual->codigo;
            nodo->cantidad = tomar;
            nodo->precio_unitario = med->precio_unitario;

            nodo->siguiente = *venta;
            *venta = nodo;
        }

        actual = actual->siguiente;
    }

    return 1;
}

void consultarStockMinimo(Medicamentos *med, int minimo, Fecha fecha_actual){

    if(med == NULL){

        printf("No hay medicamentos\n");
        return;
    }

    listarMedicamentos(med->izq);

    if(med->estado == 1){

        int stock = calcularStockMedicamento(med, fecha_actual);

        if(stock < minimo)

            printf("|%d|%s|%d|\n", med->codigo, med->nombre, stock);
    }

    listarMedicamentos(med->der);

}

void consultarLotesCaducar(Medicamentos *med, Fecha fecha_actual){

    consultarLotesCaducar(med->izq, fecha_actual);

    int dias = CalcularDias(fecha_actual, med->lotes->fecha_vencimiento);

    if(dias >= 0 && dias <= 30 ){

        printf("|%s|%d|%s|%d|%d|", med->nombre, med->lotes->codigo, med->lotes->fecha_vencimiento, med->lotes->cantidad, dias);
    }

    consultarLotesCaducar(med->izq, fecha_actual);

}

void menuInventario(Medicamentos **raizMed, Proveedores **listaProv, Venta *ventas, Clientes *clientes, Fecha fecha_actual){

    int opcion;

    do{

        printf("=======MENU INVENTARIO=======\n");
        printf("1. Registrar Proveedor");
        printf("2. Listar Proveedores");
        printf("3. Registrar Medicamentos");
        printf("4. Buscar Medicamento");
        printf("5. Eliminar Medicamento");
        printf("6. Listar Medicamentos");
        printf("7. Listar Lotes");
        printf("8. Agregar Lotes");
        printf("9. Consultar stock bajo minimo");
        printf("10. Consultar Lotes proximos a caducar");
        printf("11. Volver");

        opcion = leerEntero();

        switch(opcion){




            default:

                printf("Opcion incorrecta\n\n");
        }


    }while(opcion != 11);

}

void liberarInventario(Medicamentos **raizMed, Proveedores **listaProv) {

    if (listaProv != NULL) {
        Proveedores *actual = *listaProv;
        while (actual != NULL) {
            Proveedores *siguiente = actual->siguiente;
            free(actual);
            actual = siguiente;
        }
        *listaProv = NULL;
    }

    if (raizMed != NULL) {
        liberarMedicamentos(*raizMed);
        *raizMed = NULL;
    }
}