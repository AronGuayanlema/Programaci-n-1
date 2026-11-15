#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Opti (1).h"

void ingreso_productos(char nombres[5][50], int cantidades[], float tiempos[], int stocks[], int materiales_req[], int *canproductos){
    int repetido;
    if(*canproductos < 5){
        do{
            repetido = 0;
            printf("Ingrese nombre del producto %d: \n", *canproductos + 1);
            if(scanf(" %49[^\n]", nombres[*canproductos]) != 1){
                printf("Entrada no valida o fin de datos. El programa terminara.\n");
                exit(0);
            }
            for(int i = 0; i < *canproductos; i++){
                if(strcmp(nombres[i], nombres[*canproductos]) == 0){
                    printf("Error: El producto ya existe!\n");
                    repetido = 1;
                    break;
                }
            }
        } while(repetido == 1);
        
        do{
            printf("Ingrese la cantidad demandada (0 a 1000): ");
            if(scanf("%d", &cantidades[*canproductos]) != 1){
                printf("Entrada no valida o fin de datos. El programa terminara.\n");
                exit(0);
            }
            if(cantidades[*canproductos] < 0 || cantidades[*canproductos] > 1000){
                printf("Cantidad invalida!\n");
            }
        }while(cantidades[*canproductos] < 0 || cantidades[*canproductos] > 1000);

        tiempos[*canproductos] = 0;
        stocks[*canproductos] = 0;
        materiales_req[*canproductos] = 0;
        (*canproductos)++;
        printf("Producto ingresado correctamente: %s | cantidad: %d\n", nombres[*canproductos - 1], cantidades[*canproductos - 1]);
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
    if(scanf("%d", &op) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    while (op < 1 || op > canproductos){
        printf("Opcion invalida!\n");
        printf("Elija una opcion de producto valida\n");
        if(scanf("%d", &op) != 1){
            printf("Entrada no valida o fin de datos. El programa terminara.\n");
            exit(0);
        }
    }
    op--;
    printf("Ingrese el tiempo en minutos de fabricacion del producto seleccionado: %s\n", nombres[op]);
    if(scanf("%f", &tiempos[op]) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    while(!(tiempos[op] > 0 && tiempos[op] <= 1000)){
        printf("Tiempo invalido! Use un valor mayor que 0 y hasta 1000.\n");
        if(scanf("%f", &tiempos[op]) != 1){
            printf("Entrada no valida o fin de datos. El programa terminara.\n");
            exit(0);
        }
    }
    printf("Tiempo asignado: %s = %.2f min/unidad\n", nombres[op], tiempos[op]);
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
    if(scanf("%d", &op) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    while (op < 1 || op > canproductos){
        printf("Opcion invalida!\n");
        printf("Elija una opcion de producto valida\n");
        if(scanf("%d", &op) != 1){
            printf("Entrada no valida o fin de datos. El programa terminara.\n");
            exit(0);
        }
    }
    op--;
    printf("Ingrese el stock de materiales del producto seleccionado: %s\n", nombres[op]);
    if(scanf("%d", &stocks[op]) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    while(stocks[op] < 0 || stocks[op] > 1000000){
        printf("Stock invalido! Use un entero de 0 a 1000000.\n");
        if(scanf("%d", &stocks[op]) != 1){
            printf("Entrada no valida o fin de datos. El programa terminara.\n");
            exit(0);
        }
    }
    printf("Stock asignado: %s = %d\n", nombres[op], stocks[op]);
}

void editar_producto(char nombres[5][50], int canproductos){
    int repetido;
    if (canproductos == 0){
        printf("Error: No hay productos registrados para editar!\n");
        return;
    }

    char nombre_buscar[50];
    printf("Ingrese el nombre del producto: ");
    if(scanf(" %49[^\n]", nombre_buscar) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    int op = buscar_producto(nombres, canproductos, nombre_buscar);
    if(op == -1){
        printf("Producto no encontrado!\n");
        return;
    }
    char nuevo_nombre[50];
    do{
        repetido = 0;
        printf("Ingrese el nuevo nombre del producto seleccionado: %s\n", nombres[op]);
        if(scanf(" %49[^\n]", nuevo_nombre) != 1){
            printf("Entrada no valida o fin de datos. El programa terminara.\n");
            exit(0);
        }
        for(int i = 0; i < canproductos; i++){
            if(i != op && strcmp(nombres[i], nuevo_nombre) == 0){
                printf("Error: El producto ya existe!\n");
                repetido = 1;
                break;
            }
        }
    }while(repetido == 1);
    strcpy(nombres[op], nuevo_nombre);
    printf("Nombre editado exitosamente: %s\n", nombres[op]);
}

void editar_tiempo(char nombres[5][50], float tiempos[], int canproductos){
    if (canproductos == 0){
        printf("Error: No hay productos registrados para editar!\n");
        return;
    }

    char nombre_buscar[50];
    printf("Ingrese el nombre del producto: ");
    if(scanf(" %49[^\n]", nombre_buscar) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    int op = buscar_producto(nombres, canproductos, nombre_buscar);
    if(op == -1){
        printf("Producto no encontrado!\n");
        return;
    }
    printf("Ingrese el nuevo tiempo en minutos de fabricacion del producto seleccionado: %s\n", nombres[op]);
    if(scanf("%f", &tiempos[op]) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    while(!(tiempos[op] > 0 && tiempos[op] <= 1000)){
        printf("Tiempo invalido! Use un valor mayor que 0 y hasta 1000.\n");
        if(scanf("%f", &tiempos[op]) != 1){
            printf("Entrada no valida o fin de datos. El programa terminara.\n");
            exit(0);
        }
    }
    printf("Tiempo editado: %s = %.2f min/unidad\n", nombres[op], tiempos[op]);
}

void editar_material(char nombres[5][50], int stocks[], int canproductos){
    if (canproductos == 0){
        printf("Error: No hay productos registrados para editar!\n");
        return;
    }

    char nombre_buscar[50];
    printf("Ingrese el nombre del producto: ");
    if(scanf(" %49[^\n]", nombre_buscar) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    int op = buscar_producto(nombres, canproductos, nombre_buscar);
    if(op == -1){
        printf("Producto no encontrado!\n");
        return;
    }
    printf("Ingrese el nuevo stock de materiales del producto seleccionado: %s\n", nombres[op]);
    if(scanf("%d", &stocks[op]) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    while(stocks[op] < 0 || stocks[op] > 1000000){
        printf("Stock invalido! Use un entero de 0 a 1000000.\n");
        if(scanf("%d", &stocks[op]) != 1){
            printf("Entrada no valida o fin de datos. El programa terminara.\n");
            exit(0);
        }
    }
    printf("Stock editado: %s = %d\n", nombres[op], stocks[op]);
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
    if(scanf("%d", &op) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    while (op < 1 || op > canproductos){
        printf("Opcion invalida!\n");
        printf("Elija una opcion de producto valida\n");
        if(scanf("%d", &op) != 1){
            printf("Entrada no valida o fin de datos. El programa terminara.\n");
            exit(0);
        }
    }
    op--;
    printf("Ingrese la cantidad de material requerido para el producto %s: ", nombres[op]);
    if(scanf("%d", &materiales_req[op]) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    while(materiales_req[op] < 1 || materiales_req[op] > 1000){
        printf("Material invalido! Use un entero de 1 a 1000.\n");
        if(scanf("%d", &materiales_req[op]) != 1){
            printf("Entrada no valida o fin de datos. El programa terminara.\n");
            exit(0);
        }
    }
    printf("Material requerido asignado: %s = %d por unidad\n", nombres[op], materiales_req[op]);
}

void eliminar_producto(char nombres[5][50], int cantidades[], float tiempos[], int stocks[], int materiales_req[], int *canproductos){
    if (*canproductos == 0){
        printf("Error: No hay productos registrados para eliminar!\n");
        return;
    }
    char nombre_buscar[50];
    printf("Ingrese el nombre del producto: ");
    if(scanf(" %49[^\n]", nombre_buscar) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    int op = buscar_producto(nombres, *canproductos, nombre_buscar);
    if(op == -1){
        printf("Producto no encontrado!\n");
        return;
    }
    printf("Producto eliminado: %s\n", nombres[op]);
    for(int i = op; i < *canproductos - 1; i++){
        strcpy(nombres[i], nombres[i + 1]);
        cantidades[i] = cantidades[i + 1]; /* NUEVO: mover tambien la demanda. */
        tiempos[i] = tiempos[i + 1];
        stocks[i] = stocks[i + 1];
        materiales_req[i] = materiales_req[i + 1];
    }
    (*canproductos)--;
    printf("Producto eliminado exitosamente!\n");
}

float calcular_tiempo_total(int cantidades[], float tiempos[], int canproductos){
    float tiempo_total = 0;
    for(int i = 0; i < canproductos; i++){
        tiempo_total += cantidades[i] * tiempos[i]; /* NUEVO: cantidad por tiempo. */
    }
    return tiempo_total;
}

int calcular_material_total(int cantidades[], int materiales_req[], int canproductos){
    int material_total = 0;
    for(int i = 0; i < canproductos; i++){
        material_total += cantidades[i] * materiales_req[i]; /* NUEVO: cantidad por material. */
    }
    return material_total;
}

void optimizacion_productos(char nombres[5][50], int cantidades[], float tiempos[], int stocks[], int materiales_req[], int canproductos){
    if(datos_completos(cantidades, tiempos, materiales_req, canproductos) == 0){
        return;
    }
    float tiempo_total = calcular_tiempo_total(cantidades, tiempos, canproductos);
    int material_total = calcular_material_total(cantidades, materiales_req, canproductos);
    float tiempo_disponible;
    int material_suficiente = 1;

    printf("---Demanda considerando recursos y tiempo disponibles---\n");
    do{
        printf("Ingrese el tiempo disponible en minutos (0 a 5000000): ");
        if(scanf("%f", &tiempo_disponible) != 1){
            printf("Entrada no valida o fin de datos. El programa terminara.\n");
            exit(0);
        }
        if(!(tiempo_disponible >= 0 && tiempo_disponible <= 5000000)){
            printf("Tiempo disponible invalido!\n");
        }
    }while(!(tiempo_disponible >= 0 && tiempo_disponible <= 5000000));

    printf("Tiempo total requerido: %.2f minutos\n", tiempo_total);
    printf("Material total requerido: %d unidades\n", material_total);


    for(int i = 0; i < canproductos; i++){
        int material_necesario = cantidades[i] * materiales_req[i];
        if(material_necesario > stocks[i]){
            printf("Falta material para %s: %d unidades\n", nombres[i], material_necesario - stocks[i]);
            material_suficiente = 0;
        }
    }
    if(tiempo_total > tiempo_disponible){
        printf("Falta tiempo: %.2f minutos\n", tiempo_total - tiempo_disponible);
    }
    if(tiempo_total <= tiempo_disponible && material_suficiente == 1){
        printf("Si se puede cumplir con la demanda de produccion!\n");
    }else{
        printf("Los recursos o el tiempo disponibles son insuficientes para cumplir la demanda.\n");
    }
}

void editar_material_requerido(char nombres[5][50], int materiales_req[], int canproductos){
    if (canproductos == 0){
        printf("Error: No hay productos registrados para editar!\n");
        return;
    }
    char nombre_buscar[50];
    printf("Ingrese el nombre del producto: ");
    if(scanf(" %49[^\n]", nombre_buscar) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    int op = buscar_producto(nombres, canproductos, nombre_buscar);
    if(op == -1){
        printf("Producto no encontrado!\n");
        return;
    }
    printf("Ingrese la nueva cantidad de material requerido para el producto %s: ", nombres[op]);
    if(scanf("%d", &materiales_req[op]) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    while(materiales_req[op] < 1 || materiales_req[op] > 1000){
        printf("Material invalido! Use un entero de 1 a 1000.\n");
        if(scanf("%d", &materiales_req[op]) != 1){
            printf("Entrada no valida o fin de datos. El programa terminara.\n");
            exit(0);
        }
    }
    printf("Material requerido editado: %s = %d por unidad\n", nombres[op], materiales_req[op]);
}

int buscar_producto(char nombres[5][50], int canproductos, char nombre_buscar[50]){
    for(int i = 0; i < canproductos; i++){
        if(strcmp(nombres[i], nombre_buscar) == 0){
            return i;
        }
    }
    return -1;
}

void editar_cantidad(char nombres[5][50], int cantidades[], int canproductos){
    if(canproductos == 0){
        printf("No hay productos registrados!\n");
        return;
    }
    char nombre_buscar[50];
    printf("Ingrese el nombre del producto: ");
    if(scanf(" %49[^\n]", nombre_buscar) != 1){
        printf("Entrada no valida o fin de datos. El programa terminara.\n");
        exit(0);
    }
    int op = buscar_producto(nombres, canproductos, nombre_buscar);
    if(op == -1){
        printf("Producto no encontrado!\n");
        return;
    }
    do{
        printf("Ingrese la nueva cantidad demandada (0 a 1000): ");
        if(scanf("%d", &cantidades[op]) != 1){
            printf("Entrada no valida o fin de datos. El programa terminara.\n");
            exit(0);
        }
        if(cantidades[op] < 0 || cantidades[op] > 1000){
            printf("Cantidad invalida!\n");
        }
    }while(cantidades[op] < 0 || cantidades[op] > 1000);
    printf("Cantidad editada: %s = %d\n", nombres[op], cantidades[op]);
}

int datos_completos(int cantidades[], float tiempos[], int materiales_req[], int canproductos){
    if(canproductos == 0){
        printf("No hay productos registrados!\n");
        return 0;
    }
    for(int i = 0; i < canproductos; i++){
        if(cantidades[i] > 0 && (tiempos[i] == 0 || materiales_req[i] == 0)){
            printf("Faltan datos: registre tiempo y material del producto %d.\n", i + 1);
            return 0;
        }
    }
    return 1;
}
