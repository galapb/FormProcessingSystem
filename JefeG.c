#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <time.h>
#include <time.h>
#include <unistd.h>


#include "tramites.h"
#include "movimientos.h"
#include "Formularios.h"
    size_t bytes_leidos;
    char* Get(/*FILE * f*/);
    time_t now;
    
//Tabulación Nivel 6 


FILE* Jefe(FILE * f){ //como sabe jefe que tipo de formulario le llega
    //Se identifica
    printf("Soy el Jefe");
    printf("He recibido:");
    //Imprimir Form  y Leer Form 
    int a= Adivinar_TipoFormulario(f);
        //vaya triple creo
    if(a ==1){
        struct Formulario_dm *p_dm= leer_fichero_dm(f);
        //Esperar 2 segundos
        sleep(2); 
        //Sellar Inicio
        Sellar(&(p->inicio));
        //Salvar en formulario
        Rellenar_fichero_dm(f,p_dm);
        //Imprimir formulario
        struct Formulario_dm *p= leer_fichero_dm(f);
        Print_DM(p);
    } else if(a ==2){
//same arriba
    }else if(a ==3){
        
    }else if(a ==4){
        
    }

   
    

return f;
}

//Saber que es tipo de formulario es:
int Adivinar_TipoFormulario(FILE * f){
    const char del1='=';
    int i=0;
    const char del2='\n';
    char* cadena;
    char* token;
    if(f==NULL){
        perror("Error al abrir el fichero, fichero vacio");
        exit(EXIT_FAILURE);
    }
//cadena distinto de Tipo
    while(!feof(f)){
        cadena=Get(f);
       
        printf("Cadena= %s\n", cadena);
        strtok(cadena, &del1);
        token=strtok(NULL, &del2);
        printf("token= %s\n", token);
        if(!strcmp(cadena, "TipoDM=")){
            i=1;
        }
        else if(!strcmp(cadena, "TipoDP=")){
            i=2;
        }
        else if(!strcmp(cadena, "TipoLS=")){
            i=3;
        }
        else if(!strcmp(cadena, "TipoLD=")){
            i=4;
        }else{
            perror("Error Tipo");
            exit(EXIT_FAILURE);
        }
    printf("Tipo=%s\n", token);
	free(linea);
    return i;
}