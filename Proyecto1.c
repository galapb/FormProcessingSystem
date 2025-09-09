#include <string.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <errno.h>
#include "tramites.h"
#include "Formularios.h"
#include "movimientos.h"


//Declaramos variables
struct tm *local;
time_t now;

int main (int ac, char**av){ 
    FILE *f = fopen("DM.txt", "w");
    //SOLO f??
    f= Ventanillero(f);
    fclose(f);
    return (0);

}

void Generar(){
    FILE *f = fopen("Form.txt","w"); //abre
    //struct Formulario_dm *p_form = Nuevo_DM();
    
    if (f==NULL){
        printf("%s\n\t%s linea %d\n", strerror(errno),
         __FILE__,__LINE__);
        exit(EXIT_FAILURE);
    } 
    fclose(f);
}


