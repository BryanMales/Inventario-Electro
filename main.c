#include <stdio.h>
#include <string.h>
#include "funciones.h"

int main() {
    /* recursos dinamicos en el sentido de que el usuario decide cuantos (limitado por MAX_RESOURCES) */
    char recursosNames[MAX_RESOURCES][NAME_LEN];
    int stock[MAX_RESOURCES];
    int numRecursos = 0;

    /* productos (dinamico hasta MAX_PRODUCTS) */
    char prodNames[MAX_PRODUCTS][NAME_LEN];
    float tiempos[MAX_PRODUCTS];
    int cantidades[MAX_PRODUCTS];
    int ensamblados[MAX_PRODUCTS]; /* cantidad de unidades ensambladas */
    int consumo[MAX_PRODUCTS][MAX_RESOURCES]; /* consumo por producto por recurso */

    /* inicializacion basica */
    for (int p = 0; p < MAX_PRODUCTS; p++) {
        strcpy(prodNames[p], "");
        tiempos[p] = 0.0f;
        cantidades[p] = 0;
        ensamblados[p] = 0;
        for (int r = 0; r < MAX_RESOURCES; r++) consumo[p][r] = 0;
    }
    for (int r = 0; r < MAX_RESOURCES; r++) stock[r] = 0;

    printf("Bienvenido. Primero defina los recursos disponibles.\n");
    inicializarRecursos(recursosNames, stock, &numRecursos);

    int opcion = -1;
    int productosRegistrados = 0;
    int numProductos = 0; /* cantidad de productos registrados */

    do {
        printf("\nMenu Principal\n");
        printf("1. Ingresar o actualizar productos\n");
        printf("2. Reabastecer stock de un recurso\n");
        printf("3. Mostrar tabla de productos y stock\n");
        printf("4. Calcular tiempo total requerido para demanda\n");
        printf("5. Calcular recursos totales requeridos para demanda\n");
        printf("6. Verificar si se puede cumplir con tiempo y stock disponibles\n");
        printf("7. Ensamblar unidades de un producto (consume stock)\n");
        printf("8. Salir\n");
        printf("Opcion: ");

        opcion = leerEnteroPositivoMax(8);

        switch (opcion) {
            case 1:
                ingresarProductos(prodNames, tiempos, cantidades, consumo, recursosNames, numRecursos, &numProductos);
                productosRegistrados = 1;
                break;

            case 2:
                reabastecerRecurso(recursosNames, stock, numRecursos);
                break;

            case 3:
                mostrarTablaProductos(prodNames, tiempos, cantidades, consumo, recursosNames, stock, numProductos, numRecursos, ensamblados);
                break;

            case 4:
                if (!productosRegistrados) { printf("Primero registre los productos (opcion 1).\n"); break; }
                {
                    float t = calcularTiempoTotal(tiempos, cantidades, numProductos);
                    char tiempo_fmt[20];
                    formatearTiempo(t, tiempo_fmt, sizeof(tiempo_fmt));
                    printf("Tiempo total requerido para la demanda actual: %s (%.2f horas)\n", tiempo_fmt, t);
                }
                break;

            case 5:
                if (!productosRegistrados) { printf("Primero registre los productos (opcion 1).\n"); break; }
                {
                    int req[MAX_RESOURCES];
                    calcularRecursosRequeridos(consumo, cantidades, numProductos, req, numRecursos);
                    printf("Recursos totales requeridos para la demanda actual:\n");
                    for (int r = 0; r < numRecursos; r++) {
                        printf("%s : %d\n", recursosNames[r], req[r]);
                    }
                }
                break;

            case 6:
                if (!productosRegistrados) { printf("Primero registre los productos (opcion 1).\n"); break; }
                {
                    float tiempoDisp;
                    printf("Ingrese tiempo disponible (horas): ");
                    tiempoDisp = leerFlotantePositivo();

                    int req[MAX_RESOURCES];
                    calcularRecursosRequeridos(consumo, cantidades, numProductos, req, numRecursos);

                    printf("Recursos necesarios:\n");
                    for (int r = 0; r < numRecursos; r++) {
                        printf("%s : %d (stock %d)\n", recursosNames[r], req[r], stock[r]);
                    }
                    float tiempoReq = calcularTiempoTotal(tiempos, cantidades, numProductos);
                    if (tiempoReq <= tiempoDisp && puedeProducirConStock(req, stock, numRecursos))
                        printf("La fabrica puede cumplir con la demanda.\n");
                    else
                        printf("La fabrica NO puede cumplir con la demanda.\n");
                }
                break;

            case 7:
                if (!productosRegistrados) { printf("Primero registre los productos (opcion 1).\n"); break; }
                {
                    printf("Ingrese numero de producto a ensamblar (1-%d): ", numProductos);
                    int p = leerEnteroPositivoMax(numProductos);
                    if (p < 1 || p > numProductos) { printf("Producto invalido.\n"); break; }
                    p--;
                    printf("Ingrese unidades a ensamblar: ");
                    int u = leerEnteroPositivoMax(1000000);
                    if (u <= 0) { printf("Unidades invalidas.\n"); break; }
                    int ok = ensamblarUnidades(p, u, consumo, stock, numRecursos, cantidades);
                    if (ok) {
                        ensamblados[p] += u; /* rastrear ensamblados */
                        printf("Ensamblado exitoso. Stock actualizado.\n");
                    }
                    else printf("No hay suficiente stock para ensamblar %d unidades del producto %d.\n", u, p+1);
                }
                break;

            case 8:
                printf("Saliendo...\n");
                break;

            default:
                printf("Opcion no valida\n");
        }

    } while (opcion != 8);

    return 0;
}