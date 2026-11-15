#ifndef OPTIMIZA_H
#define OPTIMIZA_H

void ingreso_productos(char nombres[5][50], int cantidades[], float tiempos[], int stocks[], int materiales_req[], int *canproductos);
void ingreso_tiempo(char nombres[5][50], float tiempos[], int canproductos);
void ingreso_material(char nombres[5][50], int stocks[], int canproductos);
void editar_producto(char nombres[5][50], int canproductos);
void editar_tiempo(char nombres[5][50], float tiempos[], int canproductos);
void editar_material(char nombres[5][50], int stocks[], int canproductos);
void cantidad_material_requerido(char nombres[5][50], int materiales_req[], int canproductos);
void eliminar_producto(char nombres[5][50], int cantidades[], float tiempos[], int stocks[], int materiales_req[], int *canproductos);
float calcular_tiempo_total(int cantidades[], float tiempos[], int canproductos);
int calcular_material_total(int cantidades[], int materiales_req[], int canproductos);
void optimizacion_productos(char nombres[5][50], int cantidades[], float tiempos[], int stocks[], int materiales_req[], int canproductos);
void editar_material_requerido(char nombres[5][50], int materiales_req[], int canproductos);
int buscar_producto(char nombres[5][50], int canproductos, char nombre_buscar[50]);
void editar_cantidad(char nombres[5][50], int cantidades[], int canproductos);
int datos_completos(int cantidades[], float tiempos[], int materiales_req[], int canproductos);

#endif
