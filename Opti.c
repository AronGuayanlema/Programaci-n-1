#include <stdio.h>
#include <string.h>
#include "Opti.h"

void ingreso_productos(char nombres[5][50], float tiempos[], int stocks[], int materiales_req[], int *canproductos){
    int repetido;
    if(*canproductos < 5){
        do{
            repetido = 0;
            printf("Ingrese nombre del producto %d: \n", *canproductos + 1);
            scanf(" %49[^\n]", nombres[*canproductos]);
            for(int i = 0; i < *canproductos; i++){
                if(strcmp(nombres[i], nombres[*canproductos]) == 0){
                    printf("Error: El producto ya existe!\n");
                    repetido = 1;
                    break;
                }
            }
        } while(repetido == 1);
        
        tiempos[*canproductos] = 0;
        stocks[*canproductos] = 0;
        materiales_req[*canproductos] = 0;
        (*canproductos)++;
        printf("Producto ingresado correctamente!\n");
    }
    else{
        printf("Se ha alcanzado el limite de productos!\n");
    }
}

void ingreso_tiempo(char nombres[5][50], float tiempos[], int canproductos){
    if (canproductos == 0){
        printf("No hay productos registrados!\n");
        return;
    }
    printf("---Lista de productos disponibles---\n");
    for(int i = 0; i < canproductos; i++){
        printf("Producto (%d): %s\n", i + 1, nombres[i]);
    }
    printf("==Elija el producto que desea asignar un tiempo de fabricacion==\n");
    int op;
    scanf("%d", &op);
    while (op < 1 || op > canproductos){
        printf("Opcion invalida!\n");
        printf("Elija una opcion de producto valida\n");
        scanf("%d", &op);
    }
    op--;
    printf("Ingrese el tiempo en minutos de fabricacion del producto seleccionado: %s\n", nombres[op]);
    scanf("%f", &tiempos[op]);
    printf("Tiempo de fabricacion asignado exitosamente!\n");
}

void ingreso_material(char nombres[5][50], int stocks[], int canproductos){
    if (canproductos == 0){
        printf("No hay productos registrados!\n");
        return;
    }
    printf("---Lista de productos disponibles---\n");
    for(int i = 0; i < canproductos; i++){
        printf("Producto (%d): %s\n", i + 1, nombres[i]);
    }
    printf("==Elija el producto que desea asignar un stock de materiales==\n");
    int op;
    scanf("%d", &op);
    while (op < 1 || op > canproductos){
        printf("Opcion invalida!\n");
        printf("Elija una opcion de producto valida\n");
        scanf("%d", &op);
    }
    op--;
    printf("Ingrese el stock de materiales del producto seleccionado: %s\n", nombres[op]);
    scanf("%d", &stocks[op]);
    printf("Stock de materiales asignado exitosamente!\n");
}

void editar_producto(char nombres[5][50], int canproductos){
    int repetido;
    if (canproductos == 0){
        printf("Error: No hay productos registrados para editar!\n");
        return;
    }
    printf("---Lista de productos disponibles---\n");
    for(int i = 0; i < canproductos; i++){
        printf("Producto (%d): %s\n", i + 1, nombres[i]);
    }
    printf("==Elija el producto que desea editar==\n");
    int op;
    scanf("%d", &op);
    while (op < 1 || op > canproductos){
        printf("Opcion invalida!\n");
        printf("Elija una opcion de producto valida\n");
        scanf("%d", &op);
    }
    op--;
    char nuevo_nombre[50];
    do{
        repetido = 0;
        printf("Ingrese el nuevo nombre del producto seleccionado: %s\n", nombres[op]);
        scanf(" %49[^\n]", nuevo_nombre);
        for(int i = 0; i < canproductos; i++){
            if(strcmp(nombres[i], nuevo_nombre) == 0){
                printf("Error: El producto ya existe!\n");
                repetido = 1;
                break;
            }
        }
    }while(repetido == 1);
    strcpy(nombres[op], nuevo_nombre);
    printf("Nombre editado exitosamente!\n");
}

void editar_tiempo(char nombres[5][50], float tiempos[], int canproductos){
    if (canproductos == 0){
        printf("Error: No hay productos registrados para editar!\n");
        return;
    }
    printf("---Lista de productos disponibles---\n");
    for(int i = 0; i < canproductos; i++){
        printf("Producto (%d): %s\n", i + 1, nombres[i]);
    }
    printf("==Elija el producto que desea editar el tiempo de fabricacion==\n");
    int op;
    scanf("%d", &op);
    while (op < 1 || op > canproductos){
        printf("Opcion invalida!\n");
        printf("Elija una opcion de producto valida\n");
        scanf("%d", &op);
    }
    op--;
    printf("Ingrese el nuevo tiempo en minutos de fabricacion del producto seleccionado: %s\n", nombres[op]);
    scanf("%f", &tiempos[op]);
    printf("Tiempo de fabricacion editado exitosamente!\n");
}

void editar_material(char nombres[5][50], int stocks[], int canproductos){
    if (canproductos == 0){
        printf("Error: No hay productos registrados para editar!\n");
        return;
    }
    printf("---Lista de productos disponibles---\n");
    for(int i = 0; i < canproductos; i++){
        printf("Producto (%d): %s\n", i + 1, nombres[i]);
    }
    printf("==Elija el producto que desea editar el stock de materiales==\n");
    int op;
    scanf("%d", &op);
    while (op < 1 || op > canproductos){
        printf("Opcion invalida!\n");
        printf("Elija una opcion de producto valida\n");
        scanf("%d", &op);
    }
    op--;
    printf("Ingrese el nuevo stock de materiales del producto seleccionado: %s\n", nombres[op]);
    scanf("%d", &stocks[op]);
    printf("Stock de materiales editado exitosamente!\n");
}

void cantidad_material_requerido(char nombres[5][50], int materiales_req[], int canproductos){
    if (canproductos == 0){
        printf("Error: No hay productos registrados!\n");
        return;
    }
    printf("---Lista de productos disponibles---\n");
    for(int i = 0; i < canproductos; i++){
        printf("Producto (%d): %s\n", i + 1, nombres[i]);
    }
    printf("==Elija el producto que desea ingresar la cantidad de material requerido para su fabricacion==\n");
    int op;
    scanf("%d", &op);
    while (op < 1 || op > canproductos){
        printf("Opcion invalida!\n");
        printf("Elija una opcion de producto valida\n");
        scanf("%d", &op);
    }
    op--;
    printf("Ingrese la cantidad de material requerido para el producto %s: ", nombres[op]);
    scanf("%d", &materiales_req[op]);
    printf("Cantidad de material requerido ingresada exitosamente!\n");
}

void eliminar_producto(char nombres[5][50], float tiempos[], int stocks[], int materiales_req[], int *canproductos){
    if (*canproductos == 0){
        printf("Error: No hay productos registrados para eliminar!\n");
        return;
    }
    printf("---Lista de productos disponibles---\n");
    for(int i = 0; i < *canproductos; i++){
        printf("Producto (%d): %s\n", i + 1, nombres[i]);
    }
    printf("==Elija el producto que desea eliminar==\n");
    int op;
    scanf("%d", &op);
    while (op < 1 || op > *canproductos){
        printf("Opcion invalida!\n");
        printf("Elija una opcion de producto valida\n");
        scanf("%d", &op);
    }
    op--;
    for(int i = op; i < *canproductos - 1; i++){
        strcpy(nombres[i], nombres[i + 1]);
        tiempos[i] = tiempos[i + 1];
        stocks[i] = stocks[i + 1];
        materiales_req[i] = materiales_req[i + 1];
    }
    (*canproductos)--;
    printf("Producto eliminado exitosamente!\n");
}

float calcular_tiempo_total(float tiempos[], int canproductos){
    float tiempo_total = 0;
    for(int i = 0; i < canproductos; i++){
        tiempo_total += tiempos[i];
    }
    return tiempo_total;
}

int calcular_material_total(int materiales_req[], int canproductos){
    int material_total = 0;
    for(int i = 0; i < canproductos; i++){
        material_total += materiales_req[i];
    }
    return material_total;
}

void optimizacion_productos(char nombres[5][50], float tiempos[], int materiales_req[], int canproductos){
    if (canproductos == 0){
        printf("Error: No hay productos registrados para optimizar!\n");
        return;
    }
    float tiempo_total = calcular_tiempo_total(tiempos, canproductos);
    int material_total = calcular_material_total(materiales_req, canproductos);
    float tiempo_disponible;
    int material_disponible;
    
    printf("---Demanda considerando recursos y tiempo disponibles---\n");
    printf("Ingrese el tiempo disponible en minutos: ");
    scanf("%f", &tiempo_disponible);
    printf("Ingrese la cantidad de material disponible: ");
    scanf("%d", &material_disponible);

    printf("\nTiempo total requerido: %.2f minutos\n", tiempo_total);
    printf("Material total requerido: %d unidades\n", material_total);

    if(tiempo_total <= tiempo_disponible && material_total <= material_disponible){
        printf("Si se puede cumplir con la demanda de produccion!\n");
    } else {
        printf("Los recursos o el tiempo disponibles son insuficientes para cumplir la demanda.\n");
    }
}

void editar_material_requerido(char nombres[5][50], int materiales_req[], int canproductos){
    if (canproductos == 0){
        printf("Error: No hay productos registrados para editar!\n");
        return;
    }
    printf("---Lista de productos disponibles---\n");
    for(int i = 0; i < canproductos; i++){
        printf("Producto (%d): %s\n", i + 1, nombres[i]);
    }
    printf("==Elija el producto que desea editar la cantidad de material requerido==\n");
    int op;
    scanf("%d", &op);
    while (op < 1 || op > canproductos){
        printf("Opcion invalida!\n");
        printf("Elija una opcion de producto valida\n");
        scanf("%d", &op);
    }
    op--;
    printf("Ingrese la nueva cantidad de material requerido para el producto %s: ", nombres[op]);
    scanf("%d", &materiales_req[op]);
    printf("Cantidad de material requerido editada exitosamente!\n");
}