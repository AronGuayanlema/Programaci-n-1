#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <float.h>
#include "Opti.h"

/* Lee una linea completa y descarta excesos para no contaminar otra entrada. */
static int leer_linea(const char *mensaje, char texto[], int capacidad) {
    printf("%s", mensaje);
    fflush(stdout);
    if (fgets(texto, capacidad, stdin) == NULL) {
        puts("\nFin de entrada. Los datos no se conservan.");
        exit(EXIT_SUCCESS);
    }
    int longitud = (int)strlen(texto);
    if (longitud > 0 && texto[longitud - 1] == '\n') {
        texto[--longitud] = '\0';
    } else if (!feof(stdin)) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
        puts("Entrada demasiado larga. Repita el dato.");
        return 0;
    }
    while (longitud > 0 && isspace((unsigned char)texto[longitud - 1]))
        texto[--longitud] = '\0';
    int inicio = 0;
    while (isspace((unsigned char)texto[inicio])) inicio++;
    for (int i = 0; i <= longitud - inicio; i++) texto[i] = texto[i + inicio];
    return 1;
}

long long leer_entero(const char *mensaje, long long minimo, long long maximo) {
    char texto[256], *fin;
    for (;;) {
        if (!leer_linea(mensaje, texto, sizeof texto)) continue;
        errno = 0;
        long long valor = strtoll(texto, &fin, 10);
        if (fin != texto && *fin == '\0' && errno != ERANGE &&
            valor >= minimo && valor <= maximo) return valor;
        printf("Entrada invalida: entero entre %lld y %lld.\n", minimo, maximo);
    }
}

double leer_real(const char *mensaje, double minimo, double maximo) {
    char texto[256], *fin;
    for (;;) {
        if (!leer_linea(mensaje, texto, sizeof texto)) continue;
        errno = 0;
        double valor = strtod(texto, &fin);
        if (fin != texto && *fin == '\0' && errno != ERANGE && isfinite(valor) &&
            valor >= minimo && valor <= maximo) return valor;
        printf("Entrada invalida: numero entre %.3f y %.3f; use punto decimal.\n",
            minimo, maximo);
    }
}

static void leer_nombre(const char *mensaje, char nombre[]) {
    char texto[256];
    for (;;) {
        if (!leer_linea(mensaje, texto, sizeof texto)) continue;
        if (strlen(texto) > 0 && strlen(texto) < LARGO_NOMBRE) {
            strcpy(nombre, texto);
            return;
        }
        puts("Nombre invalido: use entre 1 y 49 bytes.");
    }
}

/* Busqueda propia secuencial; strcmp solo compara dos cadenas. */
int buscar_producto(char nombres[][LARGO_NOMBRE], int n, const char *nombre) {
    for (int i = 0; i < n; i++) {
        if (strcmp(nombres[i], nombre) == 0) return i;
    }
    return -1;
}

static int seleccionar_producto(char nombres[][LARGO_NOMBRE], int n) {
    if (n == 0) {
        puts("No hay productos registrados.");
        return -1;
    }
    char nombre[LARGO_NOMBRE];
    leer_nombre("Nombre exacto del producto: ", nombre);
    int posicion = buscar_producto(nombres, n, nombre);
    if (posicion == -1) puts("Producto no encontrado.");
    return posicion;
}

void ingreso_productos(char nombres[][LARGO_NOMBRE], long long cantidades[],
    double tiempos[], long long stocks[], long long materiales_req[], int *n) {
    if (*n == MAX_PRODUCTOS) {
        puts("Se ha alcanzado el limite de 5 productos.");
        return;
    }
    char nombre[LARGO_NOMBRE];
    leer_nombre("Nombre del producto: ", nombre);
    if (buscar_producto(nombres, *n, nombre) != -1) {
        puts("Error: el producto ya existe.");
        return;
    }
    long long demanda = leer_entero("Cantidad demandada: ", 0, MAX_CANTIDAD);
    strcpy(nombres[*n], nombre);
    cantidades[*n] = demanda;
    tiempos[*n] = -1.0;       /* -1 significa dato aun no registrado. */
    stocks[*n] = 0;
    materiales_req[*n] = -1;
    (*n)++;
    printf("Producto ingresado: %s | demanda: %lld\n", nombre, demanda);
}

void editar_producto(char nombres[][LARGO_NOMBRE], int n) {
    int posicion = seleccionar_producto(nombres, n);
    if (posicion == -1) return;
    char nuevo[LARGO_NOMBRE];
    leer_nombre("Nuevo nombre: ", nuevo);
    int existente = buscar_producto(nombres, n, nuevo);
    if (existente != -1 && existente != posicion) {
        puts("Error: el producto ya existe.");
        return;
    }
    strcpy(nombres[posicion], nuevo);
    printf("Nombre actualizado: %s\n", nuevo);
}

void editar_cantidad(char nombres[][LARGO_NOMBRE], long long cantidades[], int n) {
    int posicion = seleccionar_producto(nombres, n);
    if (posicion == -1) return;
    cantidades[posicion] = leer_entero("Nueva cantidad demandada: ", 0, MAX_CANTIDAD);
    printf("Demanda actualizada: %s = %lld\n", nombres[posicion], cantidades[posicion]);
}

void ingreso_tiempo(char nombres[][LARGO_NOMBRE], double tiempos[], int n) {
    int posicion = seleccionar_producto(nombres, n);
    if (posicion == -1) return;
    tiempos[posicion] = leer_real("Tiempo unitario en minutos: ", 0.001, 1000000.0);
    printf("Tiempo actualizado: %s = %.3f min/unidad\n", nombres[posicion], tiempos[posicion]);
}

void ingreso_material(char nombres[][LARGO_NOMBRE], long long stocks[], int n) {
    int posicion = seleccionar_producto(nombres, n);
    if (posicion == -1) return;
    stocks[posicion] = leer_entero("Stock de material reservado: ", 0, MAX_STOCK);
    printf("Stock actualizado: %s = %lld\n", nombres[posicion], stocks[posicion]);
}

void cantidad_material_requerido(char nombres[][LARGO_NOMBRE],
    long long materiales_req[], int n) {
    int posicion = seleccionar_producto(nombres, n);
    if (posicion == -1) return;
    materiales_req[posicion] = leer_entero("Material requerido por unidad: ", 1, MAX_CANTIDAD);
    printf("Material unitario actualizado: %s = %lld\n", nombres[posicion], materiales_req[posicion]);
}

void eliminar_producto(char nombres[][LARGO_NOMBRE], long long cantidades[],
    double tiempos[], long long stocks[], long long materiales_req[], int *n) {
    int posicion = seleccionar_producto(nombres, *n);
    if (posicion == -1) return;
    printf("Producto eliminado: %s\n", nombres[posicion]);
    /* Mantiene la relacion entre las cinco columnas de cada producto. */
    for (int i = posicion; i < *n - 1; i++) {
        strcpy(nombres[i], nombres[i + 1]);
        cantidades[i] = cantidades[i + 1];
        tiempos[i] = tiempos[i + 1];
        stocks[i] = stocks[i + 1];
        materiales_req[i] = materiales_req[i + 1];
    }
    (*n)--;
    nombres[*n][0] = '\0';
    cantidades[*n] = 0;
    tiempos[*n] = -1.0;
    stocks[*n] = 0;
    materiales_req[*n] = -1;
}

double calcular_tiempo_total(const long long cantidades[],
    const double tiempos[], int n) {
    double total = 0.0;
    for (int i = 0; i < n; i++) {
        if (cantidades[i] > 0) total += cantidades[i] * tiempos[i];
    }
    return total;
}

long long calcular_material_total(const long long cantidades[],
    const long long materiales_req[], int n) {
    long long total = 0;
    for (int i = 0; i < n; i++) {
        if (cantidades[i] > 0) total += cantidades[i] * materiales_req[i];
    }
    return total;
}

int datos_completos(const long long cantidades[], const double tiempos[],
    const long long materiales_req[], int n) {
    if (n == 0) {
        puts("No hay productos registrados.");
        return 0;
    }
    for (int i = 0; i < n; i++) {
        if (cantidades[i] > 0 && (tiempos[i] <= 0 || materiales_req[i] <= 0)) {
            puts("Datos incompletos: registre tiempo y material de cada demanda activa.");
            return 0;
        }
    }
    return 1;
}

void mostrar_productos(char nombres[][LARGO_NOMBRE], const long long cantidades[],
    const double tiempos[], const long long stocks[],
    const long long materiales_req[], int n) {
    if (n == 0) { puts("No hay productos registrados."); return; }
    puts("--- Productos registrados ---");
    for (int i = 0; i < n; i++) {
        printf("%d. %s | demanda=%lld | tiempo=%.3f | material=%lld | stock=%lld\n",
            i + 1, nombres[i], cantidades[i], tiempos[i], materiales_req[i], stocks[i]);
    }
    puts("Tiempo: min/unidad; material: unidades/unidad; -1: pendiente.");
}

void optimizacion_productos(char nombres[][LARGO_NOMBRE],
    const long long cantidades[], const double tiempos[],
    const long long stocks[], const long long materiales_req[], int n) {
    if (!datos_completos(cantidades, tiempos, materiales_req, n)) return;
    long long demanda_total = 0;
    for (int i = 0; i < n; i++) demanda_total += cantidades[i];
    if (demanda_total == 0) { puts("No hay demanda activa."); return; }
    double disponible = leer_real("Tiempo disponible en minutos: ", 0.0, 10000000000000.0);
    double tiempo_total = calcular_tiempo_total(cantidades, tiempos, n);
    long long material_total = calcular_material_total(cantidades, materiales_req, n);
    int material_suficiente = 1;
    printf("Tiempo total requerido: %.3f minutos\n", tiempo_total);
    printf("Material total requerido: %lld unidades\n", material_total);
    for (int i = 0; i < n; i++) {
        if (cantidades[i] == 0) continue;
        long long requerido = cantidades[i] * materiales_req[i];
        if (requerido > stocks[i]) {
            printf("Faltante de %s: %lld unidades de material\n",
                nombres[i], requerido - stocks[i]);
            material_suficiente = 0;
        }
    }
    /* Tolerancia solo para el redondeo binario del tipo double. */
    double tolerancia = 8.0 * DBL_EPSILON * fmax(1.0, fabs(tiempo_total));
    int tiempo_suficiente = tiempo_total <= disponible + tolerancia;
    if (!tiempo_suficiente)
        printf("Faltante de tiempo: %.3f minutos\n", tiempo_total - disponible);
    if (tiempo_suficiente && material_suficiente)
        puts("RESULTADO: SI se puede cumplir la demanda.");
    else
        puts("RESULTADO: NO se puede cumplir la demanda.");
}
