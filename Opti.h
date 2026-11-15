#ifndef OPTI_H
#define OPTI_H

#define MAX_PRODUCTOS 5
#define LARGO_NOMBRE 50
#define MAX_CANTIDAD 1000000LL
#define MAX_STOCK 1000000000000LL

long long leer_entero(const char *mensaje, long long minimo, long long maximo);
double leer_real(const char *mensaje, double minimo, double maximo);
int buscar_producto(char nombres[][LARGO_NOMBRE], int n, const char *nombre);
void ingreso_productos(char nombres[][LARGO_NOMBRE], long long cantidades[],
    double tiempos[], long long stocks[], long long materiales_req[], int *n);
void editar_producto(char nombres[][LARGO_NOMBRE], int n);
void editar_cantidad(char nombres[][LARGO_NOMBRE], long long cantidades[], int n);
void ingreso_tiempo(char nombres[][LARGO_NOMBRE], double tiempos[], int n);
void ingreso_material(char nombres[][LARGO_NOMBRE], long long stocks[], int n);
void cantidad_material_requerido(char nombres[][LARGO_NOMBRE],
    long long materiales_req[], int n);
void eliminar_producto(char nombres[][LARGO_NOMBRE], long long cantidades[],
    double tiempos[], long long stocks[], long long materiales_req[], int *n);
double calcular_tiempo_total(const long long cantidades[],
    const double tiempos[], int n);
long long calcular_material_total(const long long cantidades[],
    const long long materiales_req[], int n);
int datos_completos(const long long cantidades[], const double tiempos[],
    const long long materiales_req[], int n);
void mostrar_productos(char nombres[][LARGO_NOMBRE], const long long cantidades[],
    const double tiempos[], const long long stocks[],
    const long long materiales_req[], int n);
void optimizacion_productos(char nombres[][LARGO_NOMBRE],
    const long long cantidades[], const double tiempos[],
    const long long stocks[], const long long materiales_req[], int n);

#endif
