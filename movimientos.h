
#ifndef MOVIMIENTOS_H
#define MOVIMIENTOS_H
void Generar();
//EN VENTANILLERO NO ES VOID -> Declarar
FILE* Ventanillero(FILE *f);
FILE* Jefe(FILE * f);


void To_upper(char *string);

void Init();
void Free();
struct Formulario_dm * leer_fichero_dm(FILE* f);
int Adivinar_TipoFormulario(FILE * f);


//void Print_LS(struct Formulario_ls *p_form);
//void Print_LC(struct Formulario_lc *p_form);
//void Print_DP(struct Formulario_dp *p_form);
void Print_DM(struct Formulario_dm *p_form);

//void Rellenar_ls(struct Formulario_ls *p_ls);
//void Rellenar_lc(struct Formulario_lc *p_lc);
//void Rellenar_dp(struct Formulario_dp *p_dp);
void Rellenar_dm(struct Formulario_dm *p_dm);
void Sellar(struct Sello *p_sello);
void Imprimir_Sello();

//RELLENAR FICHEROS
void Rellenar_fichero_dm(FILE* f, struct Formulario_dm* pm);

//Item
void  Eliminar_Cliente(struct Cliente *client);
struct Cliente Crear_Cliente(char *nombre, char tipo, float importe);
struct Operacion Crear_Operacion(char tipo, float importe);
void imprimir_Operacion(struct Operacion *op);
void imprimir_Cliente(struct Cliente *client);

//Coleccion
struct coleccion Inicializar_Cliente_Col(struct coleccion col);
struct coleccion Inicializar_Operacion_Col(struct coleccion col);
void Eliminar_Operacion_Col(struct coleccion col);
void Eliminar_Cliente_Col(struct coleccion col);

void Print_Operacion_Col(struct coleccion *col);
void Print_Cliente_Col(struct coleccion *col);

void Anadir_Cliente_Col(struct coleccion *col ,struct Cliente *client);
void Anadir_Operacion_Col(struct coleccion *col ,struct Operacion *op);

void Aumentar_Operacion(struct coleccion *col);
void Aumentar_Cliente(struct coleccion *col);


#endif