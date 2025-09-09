#ifndef FORMULARIOS_H
#define FORMULARIOS_H

#include <string.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <errno.h>
#include "tramites.h"
#include "movimientos.h"

#define TRAZAR printf(“%s:%d\n”, __FILE__, __LINE__)
    static size_t tamano;
    static char* linea; //privada pdentro del módulo, nadie fuera lo puede ver
    static size_t longitud; //cuanto ocupa de su tamaño
    int n=0;
    //char* Get(FILE * f);
    void Init();
    void Free();
    time_t now;

void Sellar(struct Sello *p_sello){
    struct tm *local;
    time(&now);
    local = localtime(&now);
    p_sello->ano = local-> tm_year+1900;
    p_sello->mes =local->tm_mon+1;
    p_sello->dia=local->tm_mday;
    p_sello->hora =local->tm_hour;
    p_sello->minuto=local->tm_min;
    p_sello->segundo=local->tm_sec;
}
/*void Rellenar_ls(struct Formulario_ls *p) {
    char *temp= "firma_p_ls";
    p->firma= strdup(temp);
    struct Formulario_ls *p=(struct Formulario_ls *)malloc(sizeof(struct Formulario_ls));
    printf("Ingrese el nombre para el formulario: \n");
        linea = Get(stdin);
        p->nombre= strdup(linea);
        printf("%s\n",linea);
    printf("Ingrese el cif para el formulario: \n");
        linea = Get(stdin);
        p->nif= strdup(linea);
        printf("%s\n",linea);
    printf("Ingrese el tema para el formulario: \n");
        linea = Get(stdin);
        //comprobación datos de que linea es alguno de los temas

                                //poner en este .h los check:
        //check_tema(linea);
        //Mirar bien qué hace check_tema
        p->tema= strdup(linea);
        printf("%s\n",linea);
    
}*/
void Rellenar_lc(struct Formulario_lc *p_lc) {
    char *temp= "firma_p_lc";
    p_lc->firma= strdup(temp);
}
void Rellenar_dp(struct Formulario_dp *p_dp) {
    //p_dp->nombre="Marie Curie";
    //p_dp->nif="01234567Z";
    p_dp->total=0;
    char *temp= "firma_p_dp";
    p_dp->firma= strdup(temp);
    //operaciones

}

void Imprimir_Sello(struct Sello *p_sello){
        printf( "Ano (%d), ",p_sello->ano);
        printf( "mes (%d), ",p_sello->mes);
        printf( "dia (%d), ",p_sello->dia);
        printf( "hora (%d), ",p_sello->hora);
        printf( "minuto (%d), ",p_sello->minuto);
        printf( "segundo (%d) ",p_sello->segundo);
        printf("\n");
	}
void Inicializar_Sello (struct Sello *p_sello){
        p_sello->ano=0;
        p_sello->mes=0;
        p_sello->dia=0;
        p_sello->hora=0;
        p_sello->minuto=0;
        p_sello->segundo=0;  
}

void Print_LS(struct Formulario_ls *p_form){
    printf("Tipo = %s\n", /*tipoLS*/ "LS");
    printf("Nombre = %s\n",p_form->nombre);
    printf("Nif = %s\n",p_form->nif);
    printf("Importe = %f\n",p_form->importe);
    printf("Entrada = ");
    Imprimir_Sello(&(p_form->entrada));
    printf("Inicio = ");
    Imprimir_Sello(&(p_form->inicio));
    //NO HAY CIERRE
    /*printf("Cierre = ");
    Imprimir_Sello(&(p_form->cierre));*/
    printf("Fin = ");
    Imprimir_Sello(&(p_form->fin));
    printf("Salida = ");
    Imprimir_Sello(&(p_form->salida));
    printf("Firma = %s\n",p_form->firma);
    printf("\n");
}

void Print_LC(struct Formulario_lc *p_form){
    printf("Tipo = %s\n", /*tipoLC*/ "LC");
    printf("Razon = %s\n",p_form->razon);
    printf("Cif = %s\n",p_form->cif);
    printf("Importe A= %f\n",p_form->importe_A);
    printf("Importe B= %f\n",p_form->importe_B);
    printf("Importe C= %f\n",p_form->importe_C);
    printf("Entrada = ");
    Imprimir_Sello(&(p_form->entrada));
    printf("Inicio = ");
    Imprimir_Sello(&(p_form->inicio));
    //NO HAY CIERRE
    /*printf("Cierre = ");
    Imprimir_Sello(&(p_form->cierre));*/
    printf("Fin = ");
    Imprimir_Sello(&(p_form->fin));
    printf("Salida = ");
    Imprimir_Sello(&(p_form->salida));
    printf("Firma = %s\n",p_form->firma);
    printf("\n");
}


void Print_DP(struct Formulario_dp *p_form){
    printf("Tipo = %s\n", /*tipoDP*/ "DP");
    printf("Nombre = %s\n",p_form->nombre);
    printf("Nif = %s\n",p_form->nif);
    printf("Total = %f\n",p_form->total);

    printf("Entrada = ");
    Imprimir_Sello(&(p_form->entrada));
    printf("Inicio = ");
    Imprimir_Sello(&(p_form->inicio));
    printf("Fin = ");
    Imprimir_Sello(&(p_form->fin));
    printf("Salida = ");
    Imprimir_Sello(&(p_form->salida));
    

    printf("Firma = %s\n",p_form->firma);

    //operaciones

    printf("\n");
}


void Print_DM(struct Formulario_dm *p_form){
    printf("Tipo = %s\n", /*tipoDM*/ "DM");
    printf("Razon = %s\n",p_form->razon);
    printf("Cif = %s\n",p_form->cif);
    printf("Total = %f\n",p_form->total);

    printf("Entrada = ");
    Imprimir_Sello(&(p_form->entrada));
    printf("Inicio = ");
    Imprimir_Sello(&(p_form->inicio));
    printf("Fin = ");
    Imprimir_Sello(&(p_form->fin));
    printf("Salida = ");
    Imprimir_Sello(&(p_form->salida));

    printf("Firma = %s\n",p_form->firma);

    //clientes
    
    printf("\n");
}

//modulo conjunto funciones
/*char * Get(FILE * f){
    longitud = getline(&linea,&tamano,f);
    return linea;
}*/

void Free(){
    free(linea);
}
void Init(){
    tamano=0;
    linea=NULL;
    longitud=0;
   
}

#endif