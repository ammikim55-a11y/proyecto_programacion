#include <stdio.h>

#define MAX_PRODUCTOS 5
#define MAX_LONGITUD_NOMBRE 50

// ---------------------------------------------------------
// FUNCIONES AUXILIARES PROPIAS (Sustituyen librerias estandar)
// ---------------------------------------------------------

// Compara dos cadenas. Retorna 1 si son iguales, 0 si son distintas.
int comparar_cadenas(char *str1, char *str2) {
    while (*str1 != '\0' && *str2 != '\0') {
        if (*str1 != *str2) return 0;
        str1++;
        str2++;
    }
    return (*str1 == *str2);
}

// Limpia el buffer del teclado para evitar desbordamientos y bucles infinitos
void limpiar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// ---------------------------------------------------------
// FUNCIONES DE VALIDACION (Pruebas de Errores Aplicadas)
// ---------------------------------------------------------

// Obliga al usuario a ingresar un entero positivo valido
void leer_entero_positivo(int *variable, const char *mensaje) {
    int valido = 0;
    do {
        printf("%s", mensaje);
        if (scanf("%d", variable) != 1) { // Verifica si se leyo un numero
            printf(">> ERROR: Entrada invalida. Ingrese solo numeros.\n");
            limpiar_buffer();
        } else if (*variable < 0) {
            printf(">> ERROR: El valor no puede ser negativo.\n");
        } else {
            valido = 1;
        }
    } while (!valido);
    limpiar_buffer();
}

// Obliga al usuario a ingresar un flotante positivo valido
void leer_flotante_positivo(float *variable, const char *mensaje) {
    int valido = 0;
    do {
        printf("%s", mensaje);
        if (scanf("%f", variable) != 1) {
            printf(">> ERROR: Entrada invalida. Ingrese solo numeros.\n");
            limpiar_buffer();
        } else if (*variable < 0) {
            printf(">> ERROR: El valor no puede ser negativo.\n");
        } else {
            valido = 1;
        }
    } while (!valido);
    limpiar_buffer();
}

// ---------------------------------------------------------
// MODULOS PRINCIPALES DEL SISTEMA
// ---------------------------------------------------------

void ingresar_productos(char nombres[][MAX_LONGITUD_NOMBRE], int *demanda, float *tiempo, int *recursos) {
    int indice_libre = -1;
    
    // Buscar un espacio libre en el arreglo (soporta espacios dejados por eliminaciones)
    for (int i = 0; i < MAX_PRODUCTOS; i++) {
        if (**(nombres + i) == '\0') { // Si el primer caracter es nulo, esta libre
            indice_libre = i;
            break;
        }
    }
    
    if (indice_libre == -1) {
        printf("\n>> ERROR: Limite maximo de %d productos alcanzado. Elimine uno para hacer espacio.\n", MAX_PRODUCTOS);
        return;
    }
    
    printf("\n--- INGRESO DE PRODUCTO ---\n");
    printf("Nombre del producto (Evite espacios, use '_' ej. Placa_Base): ");
    scanf("%49s", *(nombres + indice_libre));
    limpiar_buffer();
    
    leer_entero_positivo((demanda + indice_libre), "Cantidad demandada: ");
    leer_flotante_positivo((tiempo + indice_libre), "Tiempo de fabricacion por unidad (horas): ");
    leer_entero_positivo((recursos + indice_libre), "Recursos por unidad: ");
    
    printf(">> Producto registrado con exito.\n");
}

void editar_producto(char nombres[][MAX_LONGITUD_NOMBRE], int *demanda, float *tiempo, int *recursos) {
    char nombre_buscar[MAX_LONGITUD_NOMBRE];
    int encontrado = 0;
    
    printf("\n--- EDITAR PRODUCTO ---\n");
    printf("Ingrese el nombre exacto del producto a editar: ");
    scanf("%49s", nombre_buscar);
    limpiar_buffer();
    
    for (int i = 0; i < MAX_PRODUCTOS; i++) {
        // Solo compara si el espacio no esta vacio
        if (**(nombres + i) != '\0' && comparar_cadenas(*(nombres + i), nombre_buscar)) {
            printf(">> Producto encontrado. Ingrese los nuevos datos:\n");
            
            leer_entero_positivo((demanda + i), "Nueva cantidad demandada: ");
            leer_flotante_positivo((tiempo + i), "Nuevo tiempo de fabricacion por unidad: ");
            leer_entero_positivo((recursos + i), "Nuevos recursos por unidad: ");
            
            encontrado = 1;
            printf(">> Producto editado con exito.\n");
            break;
        }
    }
    
    if (!encontrado) {
        printf(">> ERROR: Producto no encontrado en el sistema.\n");
    }
}

void eliminar_producto(char nombres[][MAX_LONGITUD_NOMBRE], int *demanda, float *tiempo, int *recursos) {
    char nombre_buscar[MAX_LONGITUD_NOMBRE];
    int encontrado = 0;
    
    printf("\n--- ELIMINAR PRODUCTO ---\n");
    printf("Ingrese el nombre del producto a eliminar: ");
    scanf("%49s", nombre_buscar);
    limpiar_buffer();
    
    for (int i = 0; i < MAX_PRODUCTOS; i++) {
        if (**(nombres + i) != '\0' && comparar_cadenas(*(nombres + i), nombre_buscar)) {
            // Eliminacion logica: vaciamos la cadena y reseteamos valores
            **(nombres + i) = '\0'; 
            *(demanda + i) = 0;
            *(tiempo + i) = 0.0;
            *(recursos + i) = 0;
            
            encontrado = 1;
            printf(">> Producto eliminado con exito. Espacio liberado.\n");
            break;
        }
    }
    
    if (!encontrado) {
        printf(">> ERROR: Producto no encontrado en el sistema.\n");
    }
}

void calcular_produccion(char nombres[][MAX_LONGITUD_NOMBRE], int *demanda, float *tiempo, int *recursos, float max_tiempo, int max_recursos) {
    float tiempo_total = 0.0;
    int recursos_totales = 0;
    int productos_activos = 0;
    
    for(int i = 0; i < MAX_PRODUCTOS; i++) {
        if (**(nombres + i) != '\0') { // Solo contabilizar productos existentes
            tiempo_total += (*(demanda + i)) * (*(tiempo + i));
            recursos_totales += (*(demanda + i)) * (*(recursos + i));
            productos_activos++;
        }
    }
    
    if (productos_activos == 0) {
        printf("\n>> No hay productos registrados para calcular.\n");
        return;
    }
    
    printf("\n--- RESULTADOS DE PRODUCCION ---\n");
    printf("Productos analizados: %d\n", productos_activos);
    printf("Tiempo Total Requerido: %.2f\n", tiempo_total);
    printf("Recursos Totales Requeridos: %d\n", recursos_totales);
    
    // Evaluacion de viabilidad
    if(tiempo_total <= max_tiempo && recursos_totales <= max_recursos) {
        printf("\n[ V I A B L E ] -> La fabrica PUEDE cumplir con la demanda actual.\n");
    } else {
        printf("\n[ I N V I A B L E ] -> La fabrica NO PUEDE cumplir con la demanda.\n");
        if (tiempo_total > max_tiempo) printf("   - Deficit: Se excede el limite de tiempo por %.2f.\n", tiempo_total - max_tiempo);
        if (recursos_totales > max_recursos) printf("   - Deficit: Se excede el limite de recursos por %d.\n", recursos_totales - max_recursos);
    }
}

// ---------------------------------------------------------
// FUNCION PRINCIPAL
// ---------------------------------------------------------

int main() {
    // Inicializacion de arreglos paralelos (vacios por defecto)
    char nombres[MAX_PRODUCTOS][MAX_LONGITUD_NOMBRE] = {0};
    int demanda[MAX_PRODUCTOS] = {0};
    float tiempo[MAX_PRODUCTOS] = {0.0};
    int recursos[MAX_PRODUCTOS] = {0};
    
    float max_tiempo_fabrica;
    int max_recursos_fabrica;
    int opcion;
    
    printf("=========================================\n");
    printf(" CONFIGURACION INICIAL DE LA FABRICA\n");
    printf("=========================================\n");
    leer_flotante_positivo(&max_tiempo_fabrica, "Ingrese el limite de tiempo total disponible: ");
    leer_entero_positivo(&max_recursos_fabrica, "Ingrese el limite de recursos totales disponibles: ");
    
    do {
        printf("\n=========================================\n");
        printf(" SISTEMA DE OPTIMIZACION DE PRODUCCION\n");
        printf("=========================================\n");
        printf("1. Ingresar producto\n");
        printf("2. Editar producto\n");
        printf("3. Eliminar producto\n");
        printf("4. Calcular viabilidad de produccion\n");
        printf("5. Salir\n");
        
        leer_entero_positivo(&opcion, "Seleccione una opcion: ");
        
        switch(opcion) {
            case 1:
                ingresar_productos(nombres, demanda, tiempo, recursos);
                break;
            case 2:
                editar_producto(nombres, demanda, tiempo, recursos);
                break;
            case 3:
                eliminar_producto(nombres, demanda, tiempo, recursos);
                break;
            case 4:
                calcular_produccion(nombres, demanda, tiempo, recursos, max_tiempo_fabrica, max_recursos_fabrica);
                break;
            case 5:
                printf("\nSaliendo del sistema de optimizacion...\n");
                break;
            default:
                printf("\n>> ERROR: Opcion invalida. Intente de 1 a 5.\n");
        }
    } while(opcion != 5);
    
    return 0;
}
