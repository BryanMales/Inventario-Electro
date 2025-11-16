#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "funciones.h"

/* --- funciones de lectura y validacion --- */

int leerEnteroPositivoMax(int maximo) {
    char buf[64];
    int valido;
    int val;
    do {
        valido = 1;
        if (fgets(buf, sizeof(buf), stdin) == NULL) return 0;
        buf[strcspn(buf, "\n")] = 0;
        if (strlen(buf) == 0) { valido = 0; }
        for (size_t i = 0; i < strlen(buf) && valido; i++) {
            if (buf[i] < '0' || buf[i] > '9') valido = 0;
        }
        if (!valido) {
            printf("Error: ingrese un numero entero positivo: ");
            continue;
        }
        val = atoi(buf);
        if (val < 0 || (maximo > 0 && val > maximo)) {
            printf("Error: valor fuera de rango (max %d). Intente de nuevo: ", maximo);
            valido = 0;
        }
    } while (!valido);
    return val;
}

float leerFlotantePositivo() {
    char buf[64];
    int valido;
    float val;
    do {
        valido = 1;
        if (fgets(buf, sizeof(buf), stdin) == NULL) return 0;
        buf[strcspn(buf, "\n")] = 0;
        if (strlen(buf) == 0) { valido = 0; }
        int puntos = 0;
        for (size_t i = 0; i < strlen(buf) && valido; i++) {
            if (buf[i] == '.') puntos++;
            else if (buf[i] < '0' || buf[i] > '9') valido = 0;
            if (puntos > 1) valido = 0;
        }
        if (!valido) {
            printf("Error: ingrese un numero valido (positivo): ");
            continue;
        }
        val = (float) atof(buf);
        if (val < 0.0f) { printf("Error: negativo no permitido. Intente: "); valido = 0; }
    } while (!valido);
    return val;
}

void leerCadena(char destino[], int limite) {
    if (fgets(destino, limite, stdin) == NULL) {
        destino[0] = 0;
        return;
    }
    destino[strcspn(destino, "\n")] = 0;
    if (strlen(destino) == 0) {
        /* permitir cadena vacia no recomendado; pedir otra vez */
        printf("Error: campo vacio. Ingrese de nuevo: ");
        leerCadena(destino, limite);
    }
}

/* --- recursos --- */

void inicializarRecursos(char recursosNames[][NAME_LEN], int stock[], int *numRecursos) {
    printf("Cuantos tipos de recursos desea manejar? (max %d): ", MAX_RESOURCES);
    int n = leerEnteroPositivoMax(MAX_RESOURCES);
    *numRecursos = n;
    for (int i = 0; i < n; i++) {
        printf("Nombre del recurso %d: ", i + 1);
        leerCadena(recursosNames[i], NAME_LEN);
        printf("Stock inicial de %s: ", recursosNames[i]);
        stock[i] = leerEnteroPositivoMax(1000000); /* limite alto */
    }
    printf("Recursos inicializados.\n");
}

void reabastecerRecurso(char recursosNames[][NAME_LEN], int stock[], int numRecursos) {
    printf("Listado de recursos:\n");
    for (int i = 0; i < numRecursos; i++) {
        printf("%d. %s (stock %d)\n", i + 1, recursosNames[i], stock[i]);
    }
    printf("Ingrese numero del recurso a reabastecer: ");
    int idx = leerEnteroPositivoMax(numRecursos);
    if (idx < 1 || idx > numRecursos) {
        printf("Recurso invalido.\n");
        return;
    }
    idx--;
    printf("Cantidad a sumar a %s: ", recursosNames[idx]);
    int add = leerEnteroPositivoMax(1000000);
    stock[idx] += add;
    printf("Stock actualizado: %s = %d\n", recursosNames[idx], stock[idx]);
}

/* --- productos --- */

void ingresarProductos(char prodNames[][NAME_LEN], float tiempos[], int cantidades[], int consumo[][MAX_RESOURCES], char recursosNames[][NAME_LEN], int numRecursos, int *numProductos) {
    printf("Cuantos productos desea registrar? (max %d): ", MAX_PRODUCTS);
    int n = leerEnteroPositivoMax(MAX_PRODUCTS);
    *numProductos = n;
    
    for (int p = 0; p < n; p++) {
        printf("\nProducto %d:\n", p + 1);
        printf("Nombre del producto: ");
        leerCadena(prodNames[p], NAME_LEN);
        printf("Tiempo de fabricacion por unidad (horas): ");
        tiempos[p] = leerFlotantePositivo();
        printf("Cantidad demandada (unidades): ");
        cantidades[p] = leerEnteroPositivoMax(1000000);
        /* consumo por recurso */
        for (int r = 0; r < numRecursos; r++) {
            printf("Consumo de %s para 1 unidad (entero): ", recursosNames[r]);
            consumo[p][r] = leerEnteroPositivoMax(1000000);
        }
    }
    printf("Productos registrados.\n");
}

void mostrarTablaProductos(char prodNames[][NAME_LEN], float tiempos[], int cantidades[], int consumo[][MAX_RESOURCES], char recursosNames[][NAME_LEN], int stock[], int numProducts, int numRecursos, int ensamblados[]) {
    if (numProducts <= 0) {
        printf("No hay productos registrados.\n");
        return;
    }
    /* cabecera */
    printf("\n");
    printf("================================================================================\n");
    printf("                           TABLA DE PRODUCTOS\n");
    printf("================================================================================\n");
    printf("| No | %-18s | Tiempo  | Demanda | Ensamblados |", "Producto");
    for (int r = 0; r < numRecursos; r++) {
        printf(" %-10s |", recursosNames[r]);
    }
    printf("\n");
    printf("================================================================================\n");
    for (int p = 0; p < numProducts; p++) {
        char tiempoStr[20];
        formatearTiempo(tiempos[p], tiempoStr, sizeof(tiempoStr));
        printf("| %2d | %-18s | %s |  %6d |     %6d |", p+1, prodNames[p], tiempoStr, cantidades[p], ensamblados[p]);
        for (int r = 0; r < numRecursos; r++) {
            printf(" %10d |", consumo[p][r]);
        }
        printf("\n");
    }
    printf("================================================================================\n");
    /* mostrar stock */
    printf("STOCK DISPONIBLE:\n");
    for (int r = 0; r < numRecursos; r++) {
        printf("  - %s : %d\n", recursosNames[r], stock[r]);
    }
    printf("\n");
}

/* --- calculos y comprobaciones --- */

float calcularTiempoTotal(float tiempos[], int cantidades[], int numProducts) {
    float total = 0.0f;
    for (int p = 0; p < numProducts; p++) {
        total += tiempos[p] * (float)cantidades[p];
    }
    return total;
}

void calcularRecursosRequeridos(int consumo[][MAX_RESOURCES], int cantidades[], int numProducts, int req[], int numRecursos) {
    /* inicializar req a 0 */
    for (int r = 0; r < numRecursos; r++) req[r] = 0;
    for (int p = 0; p < numProducts; p++) {
        for (int r = 0; r < numRecursos; r++) {
            long long add = (long long) consumo[p][r] * (long long) cantidades[p];
            req[r] += (int) add;
        }
    }
}

int puedeProducirConStock(int req[], int stock[], int numRecursos) {
    for (int r = 0; r < numRecursos; r++) {
        if (req[r] > stock[r]) return 0;
    }
    return 1;
}

/* ensamblar unidades de un producto: revisa stock y descuenta si alcanza.
   retorna 1 si exito, 0 si no alcanza */
int ensamblarUnidades(int prodIndex, int unidades, int consumo[][MAX_RESOURCES], int stock[], int numRecursos, int cantidades[]) {
    if (unidades <= 0) return 0;
    /* comprobar si hay suficientes para unidades solicitadas */
    for (int r = 0; r < numRecursos; r++) {
        long long need = (long long) consumo[prodIndex][r] * (long long) unidades;
        if (need > stock[r]) return 0;
    }
    /* descontar */
    for (int r = 0; r < numRecursos; r++) {
        int need = consumo[prodIndex][r] * unidades;
        stock[r] -= need;
    }
    /* reducir demanda (si se considera producido) */
    if (cantidades[prodIndex] >= unidades) cantidades[prodIndex] -= unidades;
    else cantidades[prodIndex] = 0;
    return 1;
}

void imprimirLinea(int width) {
    for (int i = 0; i < width; i++) putchar('-');
    putchar('\n');
}

void formatearTiempo(float horas, char destino[], int limite) {
    int h = (int)horas;
    int m = (int)((horas - h) * 60.0f);
    snprintf(destino, limite, "%02d:%02d", h, m);
}