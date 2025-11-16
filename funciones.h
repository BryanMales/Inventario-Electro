#ifndef FUNCIONES_H
#define FUNCIONES_H

#define MAX_PRODUCTS 5
#define MAX_RESOURCES 20
#define NAME_LEN 50

/* lectura y validacion */
int leerEnteroPositivoMax(int maximo);
float leerFlotantePositivo();
void leerCadena(char destino[], int limite);

/* recursos */
void inicializarRecursos(char recursosNames[][NAME_LEN], int stock[], int *numRecursos);
void reabastecerRecurso(char recursosNames[][NAME_LEN], int stock[], int numRecursos);

/* productos */
void ingresarProductos(char prodNames[][NAME_LEN], float tiempos[], int cantidades[], int consumo[][MAX_RESOURCES], char recursosNames[][NAME_LEN], int numRecursos, int *numProductos);
void mostrarTablaProductos(char prodNames[][NAME_LEN], float tiempos[], int cantidades[], int consumo[][MAX_RESOURCES], char recursosNames[][NAME_LEN], int stock[], int numProducts, int numRecursos, int ensamblados[]);

/* calculos y comprobaciones */
float calcularTiempoTotal(float tiempos[], int cantidades[], int numProducts);
void calcularRecursosRequeridos(int consumo[][MAX_RESOURCES], int cantidades[], int numProducts, int req[] , int numRecursos);
int puedeProducirConStock(int req[], int stock[], int numRecursos);
int ensamblarUnidades(int prodIndex, int unidades, int consumo[][MAX_RESOURCES], int stock[], int numRecursos, int cantidades[]);

/* util */
void imprimirLinea(int width);
void formatearTiempo(float horas, char destino[], int limite);

#endif