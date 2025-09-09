#include <string.h>
#include <stdio.h>
#include <stdlib.h> //funciones crear valores aletaorios
#include <unistd.h> //fork
#include <errno.h>
#include <time.h>
#include <sys/types.h> 
#include <sys/wait.h>

#include "tramites.h"
#include "movimientos.h"
#include "Formularios.h"

//ssize_t bytes_leidos
    size_t bytes_leidos;
	size_t numero_bytes;
	static char* linea;
	
    //int n=0;
    char* Get(FILE * f);
 
    //void Init();
    //void Free();
    time_t now;

//pid
    pid_t pid_Vent;
    pid_t pid_Jefe;
    pid_t pid_fin;
    int status;

FILE* Ventanillero(FILE *f){

    printf("¿Qué tipo de trámite deseas utilizar?\n");
        char* respuesta;//direccion de un segmento de memoria. 
         //consecutivo, apunta a la primera direccion. Char 1 byte -> 6-quiero + final de cadena
         respuesta = Get(stdin);
        printf("repuesta: %s\n", respuesta);
    //Convertir a mayúsculas y quitar espacios:
        To_upper(respuesta);
    //Comparación
        if(!strcmp(respuesta, "LS")){ //strcmp devuelve nº caracteres. if(0) false
            printf("Ha seleccionado LS");  
            //Creamos un formulario 
            //struct Formulario_ls ls;
            //Rellenamos meter por pantalla y lo que no por automático
            //Rellenar_ls(&ls);
            //HAY QUE METERLO EN EL FICHERO
            //Sellar --> Todo a 0 excepto la entrada?
            //Sellar(entrada);

        }else if(!strcmp(respuesta, "LC")){
            printf("Ha seleccionado LC");
            //Creamos un formulario 
            //struct Formulario_lc lc;
            //Rellenamos meter por pantalla y lo que no por automático
            //Rellenar_lc(&lc);
            //HAY QUE METERLO EN EL FICHERO
            //Sellar --> Todo a 0 excepto la Apertura
            //Sellar();
        }else if(!strcmp(respuesta, "DP")){
            printf("Ha seleccionado DP");
            //Creamos un formulario 
            struct Formulario_dp dp;
            //Rellenamos meter por pantalla y lo que no por automático
            Rellenar_dp(&dp);
            //HAY QUE METERLO EN EL FICHERO
            //Sellar --> Todo a 0 excepto la Apertura
            //Sellar();
        }else if(!strcmp(respuesta, "DM")){
            printf("Ha seleccionado DM \n");
            struct Formulario_dm *dm=(struct Formulario_dm *)malloc(sizeof(struct Formulario_dm));
            //NO SÉ SI ES &!!!
            Rellenar_dm(dm);
            printf("ANTES DE RELLENAR");
            Print_DM(dm);

			Rellenar_fichero_dm(f, dm);
			fclose(f);
			f = fopen("DM.txt", "r");
            struct Formulario_dm *p = leer_fichero_dm(f);
            Print_DM(p);
		
        }else if(!strcmp(respuesta, "QUIT")){
            printf("Ha seleccionado QUIT");
            printf("Saliendo del programa");
            exit(EXIT_SUCCESS); 
        }else{
             exit(EXIT_FAILURE); 
        }

 //Tema Pid
 /*
    pid_Vent = getpid(); 
    printf("El proceso PADRE comienza y tiene un pid=%d", pid_Vent);

    //fork crea un nuevo proceso hijo, que es copia del padre y devuelve valor
    pid_Jefe= fork(); 
    printf("El proceso HIJO comienza y tiene un pid=%d", pid_Jefe);
    //A partir de aquí cossas que serán ejecutadas por el hijo y tb por el padre:
    f= Jefe(f);
    
    if(pid_Jefe<0){ //pid<0 error ==-1
        perror("Fork Failed\n");
        exit(EXIT_FAILURE);
    } else if(pid_Jefe==0){ //fork éxito y se cree un hijo
        printf("El pid es %i\n", getpid());
        _exit(EXIT_FAILURE);
    } else{ // Parent will wait for the child to complete
        pid_fin = wait(&status);
        printf("Finaliza proceso HIJO y su pid=%d", pid_fin);
        if (pid_fin == -1)
            perror(strerror(errno));
        else{ //p>0 ejecutándose el padre
            printf("Child %d Completed\n", pid_fin);
            printf("with status: %d\n", WEXITSTATUS(status)); 
        }
        exit(EXIT_SUCCESS);
    }
*/
return f;
    
}
void To_upper(char *string){
    for(int i=0; i<sizeof(string); i++){
        if((string[i]>=97)&(string[i]<=122)){
            string[i]= string[i]-32;
        }
    }
}

void Rellenar_dm(struct Formulario_dm *dm) {
    
    printf("Ingrese la razon para el formulario: \n");
        char* razon = Get(stdin);        
        dm->razon=strdup(razon);
    printf("Ingrese la cif para el formulario: \n");
        char* cif= Get(stdin);
        dm->cif=strdup(cif);
        //printf("%s",p->cif);
    //linea definir local
    char *temp= "firma_p_dm";
    dm->firma= strdup(temp);
    printf("%s", dm->firma);
    //Falta clientes e importe
    Sellar(&(dm->entrada));
    Inicializar_Sello(&(dm->inicio));
    Inicializar_Sello(&(dm->fin));
    Inicializar_Sello(&(dm->salida));

    
    printf("AQUI");
    Print_DM(dm);
}

char* Get(FILE * f){
	numero_bytes=0;
	linea=NULL;
    bytes_leidos = getline(&linea,&numero_bytes,f);
	
	if(bytes_leidos==-1){
		printf("Error el numero de bytes es -1");	
		exit(EXIT_FAILURE);
	}

    linea[strlen(linea)-1] = '\0'; //te quita el \n del final

    return linea;
}

//YA ESTÁN EN PROYECTO1 DEFINIDAS
/*void Free(){
    free(linea);
}
void Init(){
    tamano=0;
    linea=NULL;
    longitud=0;
}*/

//COMPROBAR TIPOS OPERACION Y CLIENTE Y TEMAS
void check_operacion_valida(char* tipo, int* ok){
	*ok = -1;
	for(int i = 0; i <5; i++)
		if(strcmp(operacion_valida[i], tipo) == 0){
			*ok = 0;
			return;
		}
}
void check_tipo_cliente(char* tipo, int* ok){
	*ok = -1;
	for(int i = 0; i <5; i++)
		if(strcmp(cliente_validos[i], tipo) == 0){
			*ok = 0;
			return;
		}
}
void check_tema(char* tema, int* ok){
	*ok = -1;
	for(int i = 0; i<4; i++)
		if(strcmp(temas_validos[i], tema) == 0){
			*ok = 0;
			return;
		}
}

//FUNCIONES APLICAR TASAS
//¿Qué le meto de parámetro?
/*void aplicar_tasa_tema(char* tema){
    double tasa;
    for(int i=0;i<4;i++){
        if(strcmp(temas_validos[i], tema) == 0){
            if(i==0){
                tasa=0.035;
            }else if(i==1 || i==2){
                tasa=0.077;
            }else{
                tasa=0.025;
            }
        }
    }
}
void aplicar_tasa_epigrafe(){
    //total=importe_A*(1+tasaA)+importe_B*(1+tasaB)+importe_C*(1+tasaC);
}
void aplicar_tasa_top(char* tipo){
    double tasa;
    for(int i=0;i<5;i++){
        if(strcmp(operacion_valida[i], tipo) == 0){
            if(i==0){
                tasa=0.17;
            }else if(i==1){
                tasa=0.21;
            }else if(i==2){
                tasa=0.08;
            }else if(i==3){
                tasa=0.04;
            }else{
                tasa=0.1;
            }
        }
    }
    //APLICAR TASA COMO SEA
}
void aplicar_tasa_tclte(char* tipo){
    double tasa;
    for(int i=0;i<5;i++){
        if(strcmp(cliente_validos[i], tipo) == 0){
            if(i==0){
                tasa=0.07;
            }else if(i==1){
                tasa=0.1;
            }else if(i==2){
                tasa=0.15;
            }else if(i==3){
                tasa=0.2;
            }else{
                tasa=0.25;
            }
        }
    }
    //APLICAR TASA COMO SEA
}*/

//RELLENAR FICHERO A TRAVÉS DEL FORMULARIO
void Rellenar_fichero_ls(FILE* f, struct Formulario_ls* ls){
    
	char aux = '\0';
	
	fwrite(ls->nombre, sizeof(char), strlen(ls->nombre), f);
	fwrite(&aux, sizeof(char), 1, f);
	
	fwrite(ls->nif, sizeof(char), strlen(ls->nif), f);
	fwrite(&aux, sizeof(char), 1, f);

    fwrite(ls->tramite, sizeof(char), strlen(ls->tramite), f);
	fwrite(&aux, sizeof(char), 1, f);

    fwrite(ls->tema, sizeof(char), strlen(ls->tema), f);
	fwrite(&aux, sizeof(char), 1, f);

    //resultado =  fwrite(ls->importe, sizeof(float), strlen(ls->importe), f);

    fwrite("LS", sizeof(char), strlen(ls->firma), f);
	//manejo de errores
	/*if(resultado != strlen(ls->firma)){
		//no se indica qué hacer
	}	*/
    fwrite(&aux, sizeof(char), 1, f);
	
}

void Rellenar_fichero_dm(FILE* f, struct Formulario_dm* dm){
    fprintf(f, "Razon=%s\n", dm->razon);
    fprintf(f, "CIF=%s\n", dm->cif);
	//fprintf(f, "Entrada=\n", dm->entrada->ano);
	//fprintf(f, "Inicio=\n", dm->inicio);
	//fprintf(f, "Fin=\n", dm->fin);
	//fprintf(f, "Salida=\n", dm->salida);
    //printf("AHORA AQUI");
}

struct Formulario_dm *leer_fichero_dm(FILE* f){
    struct Formulario_dm *p=(struct Formulario_dm *)malloc(sizeof(struct Formulario_dm));
    //int sum=0;
    //int num;
    const char del1='=';
    const char del2='\n';
    char* cadena;
    char* token;
    //size_t resultado;

    if(f==NULL){
        perror("Error al abrir el fichero, fichero vacio");
        exit(EXIT_FAILURE);
    }

    while(!feof(f)){
        Get(f);
        cadena= (char*) malloc((30)*sizeof(char)); //no??
        printf("Cadena= %s\n", cadena);
        strtok(cadena, &del1);
        token=strtok(NULL, &del2);
        printf("token= %s\n", token);
        if(!strcmp(cadena, "TipoDM=")){
            p->tipoDM= token;
        }
        if(!strcmp(cadena, "Razon=")){
            p->razon= token;
        }
        if(!strcmp(cadena, "Cif=")){
            p->cif= token;
        }
        if(!strcmp(cadena, "Firma=")){
            p->firma= token;
        }
    //Comparación de clientes
        if(!strcmp(cadena, "Total=")){
            p->total= atof(token);
        }
/*
    char *tipoDM;
	char *razon;
	char *cif;
   	struct coleccion clientes;
	struct Sello entrada; //Ventanillero 1º 
    struct Sello inicio ; //Jefe 2º 
	struct Sello fin ; //Jefe 3º
	struct Sello salida ; //Ventanillero 4º
	float total;
	char *firma;
*/
       
    }
	free(linea);

    Print_DM(p);
    return p;
}


