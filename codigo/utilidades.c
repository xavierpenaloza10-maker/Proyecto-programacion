#include<stdio.h>
#include<string.h>
#include <time.h>
#include "utilidades.h"

void limpiarBuffer(){

    int c;
        while ((c = getchar()) != '\n' && c != EOF) {
    }

}

void leerCadena(char *cadena, int longitud){

    do{

        fgets(cadena, longitud, stdin);

        if(*cadena == '\n'){
        
            printf("Solo presiono enter vuelva a ingresar: ");
        }

    }while(*cadena == '\n');

    cadena[strcspn(cadena, "\n")] = '\0';
}

int leerEntero(){

    int numero;

    while( scanf("%d", &numero) != 1 ){

        printf("No ingreso un numero, vuelva a intentarlo\n");
        limpiarBuffer();
    }
    
    limpiarBuffer();

    return numero;
}

int leerpositivo(){

    int num;

    do{
        num = leerEntero();

        if(num<=0)

            printf("El numero debe ser mayor a cero\nVuelva a ingresar\n");

    }while(num<=0);

    return num;
}

float leerpositivodecimal(){

    float num;

    do{

        while( scanf("%f", &num) != 1 ){

            printf("No ingreso un numero, vuelva a intentarlo\n");
            limpiarBuffer();
        }
    
        limpiarBuffer();

        if(num<=0)

            printf("El numero debe ser mayor a cero\nVuelva a ingresar\n");

    }while(num<=0);

    return num;
}

int fecha_valida(Fecha *fecha) {
    
    int esBisiesto = (fecha->anio % 4 == 0 && fecha->anio % 100 != 0) || (fecha->anio % 400 == 0);

    if (fecha->anio < 1900 || fecha->anio > 2027 || fecha->mes > 12 || fecha->dia > 31) {

        return 1;
    }

    else if (fecha->mes == 2 && esBisiesto && fecha->dia > 29) {

        return 1;
    }

    else if (fecha->mes == 2 && !esBisiesto && fecha->dia > 28) {

        return 1;
    }

    else if ((fecha->mes == 4 || fecha->mes == 6 || fecha->mes == 9 || fecha->mes == 11) && fecha->dia > 30) {

        return 1;
    }

    return 0;
}

void leerFecha(Fecha *fecha){

    printf("Ingrese DD/MM/AA\n");

    do{
        
        printf("Dia (DD): ");
        fecha->dia = leerEntero();

        printf("Mes (MM): ");
        fecha->mes = leerEntero();

        printf("Anio (AAAA): ");
        fecha->anio = leerEntero();

        if(fecha_valida(fecha) != 0){

            printf("Fecha invalida. Vuelva a ingresar una fecha correcta\n");
        }
    }while(fecha_valida(fecha) != 0);
}

int compararFechas(Fecha fecha1, Fecha fecha2){

    if (fecha1.anio != fecha2.anio) {
        return (fecha1.anio < fecha2.anio) ? -1 : 1;
    }
    if (fecha1.mes != fecha2.mes) {
        return (fecha1.mes < fecha2.mes) ? -1 : 1;
    }
    if (fecha1.dia != fecha2.dia) {
        return (fecha1.dia < fecha2.dia) ? -1 : 1;
    }
    return 0;
}

int CalcularDias(Fecha fecha1, Fecha fecha2){

    struct tm tm1 = {0};
    struct tm tm2 = {0};

    tm1.tm_mday = fecha1.dia;
    tm1.tm_mon  = fecha1.mes - 1;     
    tm1.tm_year = fecha1.anio - 1900; 
    tm1.tm_hour = 12;

    tm2.tm_mday = fecha2.dia;
    tm2.tm_mon  = fecha2.mes - 1;
    tm2.tm_year = fecha2.anio - 1900;
    tm2.tm_hour = 12;

    time_t t1 = mktime(&tm1);
    time_t t2 = mktime(&tm2);

    double segundos = difftime(t2, t1);

    return (int)(segundos / 86400);
}

Fecha obtenerFechaActual(){

    time_t t = time(NULL);
    struct tm *ahora = localtime(&t);

    Fecha actual;
    actual.dia  = ahora->tm_mday;
    actual.mes  = ahora->tm_mon + 1;
    actual.anio = ahora->tm_year + 1900;

    return actual;
}