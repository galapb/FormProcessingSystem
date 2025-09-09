#ifndef TRAMITES_H
#define TRAMITES_H

// extern char** operacion_Valida; público
//top -> tipo operacion
char* operacion_valida[] = {
    "GASTO_PROPIO",
    "TRANSPORTE",
    "ENERGIA",
    "ALIMENTACION", 
    "OTROS",
}; //el compilador le da valor

char* cliente_validos[] = {
    "ONG",
    "PF",
    "PYME",
    "ADMON",
    "OTRO",
}; //el compilador le da valor

char* temas_validos[] = {
	"GENERAL",
	"CESION",
	"PERMISO",
	"RETRIBUCION",
};

struct Sello{
	int ano;
	int mes;
	int dia ;
	int hora; 
	int minuto;
	int segundo;
};
struct Formulario_ls {
	char *nombre; 
	char *nif;
	char *tramite; 
	char *tema;
	float importe;
    float total;
	struct Sello entrada; //Ventanillero 1º 
    struct Sello inicio ; //Jefe 2º 
	struct Sello fin ; //Jefe 3º
	struct Sello salida ; //Ventanillero 4º
    char* firma;
};

struct Formulario_lc{
	char *razon;
	char *cif;
    char *tipoLC;
    float importe_A;
	float importe_B;
	float importe_C;
	struct Sello entrada; //Ventanillero 1º 
    struct Sello inicio ; //Jefe 2º 
	struct Sello fin ; //Jefe 3º
	struct Sello salida ; //Ventanillero 4º
	char *firma; 
};
struct Operacion{
	char tipo; //form.operaciones.tipo
	float importe;
};

struct Cliente{
	char *nombre;
	char tipo;
	float importe;
};
struct coleccion{
	int tamano;
	int ocupados;
	void ** array;
};

struct Formulario_dp{
	char *tipoDP;
	char *nombre;
	char *nif;
	struct Sello entrada; //Ventanillero 1º 
    struct Sello inicio ; //Jefe 2º 
	struct Sello fin ; //Jefe 3º
	struct Sello salida ; //Ventanillero 4º
	float total;
	char *firma; 
};

struct Formulario_dm{
	char *tipoDM;
	char *razon;
	char *cif;
   	struct coleccion clientes;
	struct Sello entrada; //Ventanillero 1º 
    struct Sello inicio ; //Jefe 2º 
	struct Sello fin ; //Jefe 3º
	struct Sello salida ; //Ventanillero 4º
	float total;
	char *firma; //no es puntero char firma[]=direccion variable, es un array la direccion fija
};


#endif