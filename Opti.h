#ifndef OPTI_H
#define OPTI_H


void ingreso_productos(char nombres[5][50], float tiempos[], int stocks[], int materiales_req[], int *canproductos);
void ingreso_tiempo(char nombres[5][50], float tiempos[], int canproductos);
void ingreso_material(char nombres[5][50], int stocks[], int canproductos);
void editar_producto(char nombres[5][50], int canproductos);
void editar_tiempo(char nombres[5][50], float tiempos[], int canproductos);
void editar_material(char nombres[5][50], int stocks[], int canproductos);
void cantidad_material_requerido(char nombres[5][50], int materiales_req[], int canproductos);
void eliminar_producto(char nombres[5][50], float tiempos[], int stocks[], int materiales_req[], int *canproductos);
float calcular_tiempo_total(float tiempos[], int canproductos);
int calcular_material_total(int materiales_req[], int canproductos);
void optimizacion_productos(char nombres[5][50], float tiempos[], int materiales_req[], int canproductos);
void editar_material_requerido(char nombres[5][50], int materiales_req[], int canproductos);


#endif