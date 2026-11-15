#include <stdio.h>
#include "Opti.h"

int main(void) {
    char nombres[MAX_PRODUCTOS][LARGO_NOMBRE] = {{0}};
    long long cantidades[MAX_PRODUCTOS] = {0};
    double tiempos[MAX_PRODUCTOS] = {0};
    long long stocks[MAX_PRODUCTOS] = {0};
    long long materiales_req[MAX_PRODUCTOS] = {0};
    int canproduct = 0;
    int opcion;

    do {
        puts("\n=== OPTI | Planificacion de produccion ===");
        puts("1 Ingresar producto y demanda");
        puts("2 Ingresar tiempo unitario");
        puts("3 Ingresar stock reservado");
        puts("4 Ingresar material requerido por unidad");
        puts("5 Editar nombre por busqueda");
        puts("6 Editar tiempo unitario");
        puts("7 Editar stock reservado");
        puts("8 Editar material requerido por unidad");
        puts("9 Eliminar producto por busqueda");
        puts("10 Calcular tiempo total");
        puts("11 Calcular material total");
        puts("12 Verificar cumplimiento de demanda");
        puts("13 Editar cantidad demandada");
        puts("14 Mostrar productos");
        puts("15 Salir");
        opcion = (int)leer_entero("Opcion: ", 1, 15);
        switch (opcion) {
            case 1:
                ingreso_productos(nombres, cantidades, tiempos, stocks,
                    materiales_req, &canproduct);
                break;
            case 2: case 6:
                ingreso_tiempo(nombres, tiempos, canproduct);
                break;
            case 3: case 7:
                ingreso_material(nombres, stocks, canproduct);
                break;
            case 4: case 8:
                cantidad_material_requerido(nombres, materiales_req, canproduct);
                break;
            case 5:
                editar_producto(nombres, canproduct);
                break;
            case 9:
                eliminar_producto(nombres, cantidades, tiempos, stocks,
                    materiales_req, &canproduct);
                break;
            case 10:
                if (datos_completos(cantidades, tiempos, materiales_req, canproduct))
                    printf("Tiempo total: %.3f minutos\n",
                        calcular_tiempo_total(cantidades, tiempos, canproduct));
                break;
            case 11:
                if (datos_completos(cantidades, tiempos, materiales_req, canproduct))
                    printf("Material total: %lld unidades\n",
                        calcular_material_total(cantidades, materiales_req, canproduct));
                break;
            case 12:
                optimizacion_productos(nombres, cantidades, tiempos, stocks,
                    materiales_req, canproduct);
                break;
            case 13:
                editar_cantidad(nombres, cantidades, canproduct);
                break;
            case 14:
                mostrar_productos(nombres, cantidades, tiempos, stocks,
                    materiales_req, canproduct);
                break;
            case 15:
                puts("Saliendo del programa. Los datos no se conservan.");
                break;
        }
    } while (opcion != 15);
    return 0;
}
