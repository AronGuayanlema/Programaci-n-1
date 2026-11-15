#include <stdio.h>
#include <string.h>
#include "Opti (1).h"
#include <stdlib.h>

int main(){
    char nombres[5][50];
    int cantidades[5];
    float tiempos[5];
    int stocks[5];
    int materiales_req[5];
    int canproduct = 0;
    int opcion;
    do{
        system("cls");
        printf("===Programa de Optimizacion de Productos===\n");
        printf("(1) Ingresar productos\n");
        printf("(2) Ingreso de tiempo de fabricacion de producto\n");
        printf("(3) Ingreso de materiales en stock de producto\n");
        printf("(4) Ingreso de cantidad de material requerido de producto\n");
        printf("(5) Editar nombre de producto\n");
        printf("(6) Editar tiempo de producto\n");
        printf("(7) Editar materiales en stock de producto\n");
        printf("(8) Editar materiales requeridos\n");
        printf("(9) Eliminar producto\n");
        printf("(10) Calcular tiempo total de fabricacion\n");
        printf("(11) Calcular cantidad total de material requerido\n");
        printf("(12) Ver cumplimiento de demanda con recursos limitados\n");
        printf("(13) Salir del programa\n");
        printf("(14) Editar cantidad demandada\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
        
        switch(opcion){
            case 1:
                system("cls");
                printf("===Ingreso de productos===\n");
                ingreso_productos(nombres, cantidades, tiempos, stocks, materiales_req, &canproduct);
                system("pause");
                break;
            case 2:
                system("cls");
                printf("===Ingreso de tiempo de fabricacion===\n");
                ingreso_tiempo(nombres, tiempos, canproduct);
                system("pause");
                break;
            case 3:
                system("cls");
                printf("===Ingreso de materiales en stock===\n");
                ingreso_material(nombres, stocks, canproduct);
                system("pause");
                break;
            case 4:
                system("cls");
                printf("===Ingreso de cantidad de material requerido===\n");
                cantidad_material_requerido(nombres, materiales_req, canproduct);
                system("pause");
                break;
            case 5:
                system("cls");
                printf("===Edicion de nombre de producto===\n");
                editar_producto(nombres, canproduct);
                system("pause");
                break;
            case 6:
                system("cls");
                printf("===Edicion de tiempo de fabricacion===\n");
                editar_tiempo(nombres, tiempos, canproduct);
                system("pause");
                break;
            case 7:
                system("cls");
                printf("===Edicion de materiales en stock===\n");
                editar_material(nombres, stocks, canproduct);
                system("pause");
                break;
            case 8:
                system("cls");
                printf("===Edicion de cantidad de material requerido===\n");
                editar_material_requerido(nombres, materiales_req, canproduct);
                system("pause");
                break;
            case 9:
                system("cls");
                printf("===Eliminacion de producto===\n");
                eliminar_producto(nombres, cantidades, tiempos, stocks, materiales_req, &canproduct);
                system("pause");
                break;
            case 10: {
                if(datos_completos(cantidades, tiempos, materiales_req, canproduct) == 0){
                    system("pause");
                    break;
                }
                system("cls");
                printf("===Calculo de tiempo total de fabricacion===\n");
                float tiempo_total = calcular_tiempo_total(cantidades, tiempos, canproduct);
                printf("Tiempo total de fabricacion: %.2f minutos\n", tiempo_total);
                system("pause");
                break;
            }
            case 11: {
                if(datos_completos(cantidades, tiempos, materiales_req, canproduct) == 0){
                    system("pause");
                    break;
                }
                system("cls");
                printf("===Calculo de cantidad total de material requerido===\n");
                int material_total = calcular_material_total(cantidades, materiales_req, canproduct);
                printf("Cantidad total de material requerido: %d unidades\n", material_total);
                system("pause");
                break;
            }
            case 12: {
                system("cls");
                printf("===Verificacion de cumplimiento de demanda con recursos limitados===\n");
                optimizacion_productos(nombres, cantidades, tiempos, stocks, materiales_req, canproduct);
                system("pause");
                break;
            }
            case 13:
                printf("Saliendo del programa...\n");
                exit(0);
            case 14:
                system("cls");
                printf("===Edicion de cantidad demandada===\n");
                editar_cantidad(nombres, cantidades, canproduct);
                system("pause");
                break;
            default:
                printf("Opcion invalida! Por favor, seleccione una opcion valida.\n");
                system("pause");
                break;
            }
    } while(opcion != 13);

    return 0;
}
