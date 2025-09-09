
#include <string.h>
#include <stdio.h>
#include <time.h>

#include <stdlib.h>
#include <errno.h>
#include "tramites.h"
#include "movimientos.h"

struct Operacion Crear_Operacion(char tipo, float importe){
    struct Operacion op;
    //Asignación de datos
    op.tipo= tipo; //tipo es char
    op.importe= importe; //si *importe en argumento -*importe = valor de esa variable //importe=direcciones
    return op;
}
struct Cliente Crear_Cliente(char *nombre, char tipo, float importe){
    struct Cliente client;
    client.tipo= tipo; //hacemos copia de lo que le metemos
    client.importe= importe;
    client.nombre= strdup(nombre);
    return client;
}
//Operación no hay que eliminar nada
void Eliminar_Cliente(struct Cliente *client){
    free(client->nombre);

}
void imprimir_Operacion(struct Operacion *op){
    printf("\n");
    printf("El tipo es = %c",op->tipo);
    printf("\n");
    printf("El importe es =  %f", op->importe);
    printf("\n");

}
void imprimir_Cliente(struct Cliente *client){
    printf("\n");
    printf("El nombre es = %s", client->nombre);
     printf("\n");
    printf("El tipo es = %c", client->tipo);
    printf("\n");
    printf("El importe es = %f",client->importe );
    printf("\n");
}

//Inicalizar
struct coleccion Inicializar_Operacion_Col(struct coleccion col){
    struct coleccion *p_col = (struct coleccion *)malloc(sizeof(col));// Reservamos memoria y la guardamos en un puntero que vamos a devolver??
    p_col->tamano=0; //ojo que no me están pasando puntero
    p_col->ocupados=0;
    p_col->array=  malloc(sizeof(struct Operacion)*(p_col->ocupados +1));

    return *p_col;
}
struct coleccion Inicializar_Cliente_Col(struct coleccion col){
    struct coleccion *p_col = (struct coleccion *)malloc(sizeof(col));// Reservamos memoria y la guardamos en un puntero que vamos a devolver??
    p_col->tamano=0; //ojo que no me están pasando puntero
    p_col->ocupados=0;
    p_col->array= (void **) malloc(sizeof(struct Cliente)*(p_col->ocupados +1));

    return *p_col;
}

//Destruir/Eliminar = liberar la memoria
void Eliminar_Cliente_Col(struct coleccion col){
   //OJO! Comprobar que array !=null porque 
   //hay que eliminar elemento a elemento y liberar el espacio de memoria que ocupan
    if(col.array!= NULL){
        for(int i=0; i<col.ocupados; i++){
            Eliminar_Cliente(col.array[i]);
            memset(&(col.array[i]), 0, sizeof(struct Cliente));
        }
        free(col.array);
        memset(&col, 0, sizeof(struct coleccion));
      //devuelve el valor col, porque los incialzamos todo a la vez
    }
}

void Eliminar_Operacion_Col(struct coleccion col){
   //OJO! Comprobar que array !=null porque 
   //hay que eliminar elemento a elemento y liberar el espacio de memoria que ocupan
    if(col.array!= NULL){
        for(int i=0; i<col.ocupados; i++){
            memset(&(col.array[i]), 0, sizeof(struct Operacion));//hay que poner todo a 0 
        }
        free(col.array);
      memset(&col, 0, sizeof(struct coleccion)); //devuelve el valor col, porque los incialzamos todo a la vez
    }
}

//Colecciones

//Añadir elementos a una colección

void Añadir_Operacion_Col(struct coleccion *col ,struct Operacion *op){
    if( col->ocupados >= col->tamano){
        Aumentar_Operacion(col);
    }
        col->array[col->ocupados] = op; //le ponemos la dirección de memoria que apunta a esa operacion. Y estamos apuntando a la dirección de un array
        col->ocupados++; 

}


void Aumentar_Operacion(struct coleccion *col){
    //struct Operacion *p; //puntero de array punteros
    int t;
    t = (col->tamano == 0)
        ? 1 
        :col->tamano * 2 ; //entiendo que si es 0 es 1 y sino se multiplica por dos
    
    col->array= realloc(col->array, (sizeof(struct Operacion*)*t)); //array de punteros, que me apunta las operaciones, t punteros
    /*
    p = (struct Operacion *)malloc(t * sizeof (struct Operacion));
    for (int i = 0; i<col->ocupados; i++){
        //copiando. Redimensionar 1º resrrvar memorias, malloc y liberar memoria vieja--> todo con realloc
        p[i] = (struct Operacion*)col->array[i];
        free(col->array[i]);
    }
    free(col->array);
*/
    //col->array= p; //asignamos el
    col->tamano = t;
}

//imprimir toda la coleccion
void Print_Cliente_Col(struct coleccion *col){
   if((col->array== NULL)|| (col->tamano==0)){
          printf("No hay nada");
    }else{
        for(int i=0; i< col->tamano;i++){
            printf("\n");
            imprimir_Cliente(col->array[i]);
         }
         printf("\n");
         printf("Tamaño = %d",col->tamano );
         printf("\n");
         printf("Ocupados = %d", col->ocupados);
}
}
void Print_Operacion_Col(struct coleccion *col){
    //comprobar datos
    if((col->array== NULL)|| (col->tamano==0)){
          printf("No hay nada");
    }else{
        for(int i=0; i< col->tamano;i++){
            printf("\n");
            imprimir_Operacion(col->array[i]);
           
         }
         printf("\n");
         printf("Tamaño = %d",col->tamano );
         printf("\n");
         printf("Ocupados = %d", col->ocupados);
    }
}

void Añadir_Cliente_Col(struct coleccion *col,struct Cliente *cli ){
    if( col->ocupados >= col->tamano){
        Aumentar_Cliente(col);
    }
        col->array[col->ocupados] = cli; //le ponemos la dirección de memoria que apunta a esa operacion. Y estamos apuntando a la dirección de un array
        col->ocupados++; 
}
void Aumentar_Cliente(struct coleccion *col){
    int t;
    t = (col->tamano == 0)
        ? 1 
        :col->tamano * 2 ; //entiendo que si es 0 es 1 y sino se multiplica por dos
    
    col->array= realloc(col->array, (sizeof(struct Cliente *)*t)); //que se copie col->array en col->array y que se redimidensione
    col->tamano = t; 
}

