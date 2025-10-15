#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTOS 6
#define MAX_CARRITO 10

// Estructuras
typedef struct {
    int id;
    char nombre[30];
    float precio;
} Producto;

typedef struct {
    Producto producto;
    int cantidad;
} ItemCarrito;

// Catálogo de productos
Producto catalogo[MAX_PRODUCTOS] = {
    {1, "Pizza", 25000},
    {2, "Hamburguesa", 18000},
    {3, "Perro caliente", 15000},
    {4, "Empanadas", 8000},
    {5, "Arepas", 6000},
    {6, "Jugos naturales", 7000}
};

// Carrito
ItemCarrito carrito[MAX_CARRITO];
int itemsCarrito = 0;

// Funciones
void verMenuProductos() {
    printf("\n--- MENU DE PRODUCTOS ---\n");
    for (int i = 0; i < MAX_PRODUCTOS; i++) {
        printf("%d. %s - $%.2f\n", catalogo[i].id, catalogo[i].nombre, catalogo[i].precio);
    }
}

void agregarAlCarrito() {
    int id, cantidad;
    printf("\nIngrese el ID del producto que desea agregar: ");
    scanf("%d", &id);

    int encontrado = 0;
    for (int i = 0; i < MAX_PRODUCTOS; i++) {
        if (catalogo[i].id == id) {
            encontrado = 1;
            printf("Ingrese la cantidad: ");
            scanf("%d", &cantidad);

            if (cantidad <= 0) {
                printf("Cantidad invalida.\n");
                return;
            }

            carrito[itemsCarrito].producto = catalogo[i];
            carrito[itemsCarrito].cantidad = cantidad;
            itemsCarrito++;
            printf("Producto agregado al carrito!\n");
            return;
        }
    }
    if (!encontrado) {
        printf("Producto no encontrado.\n");
    }
}

void verCarrito() {
    printf("\n--- CARRITO DE COMPRAS ---\n");
    float total = 0;
    for (int i = 0; i < itemsCarrito; i++) {
        float subtotal = carrito[i].producto.precio * carrito[i].cantidad;
        printf("%s x%d - $%.2f\n", carrito[i].producto.nombre, carrito[i].cantidad, subtotal);
        total += subtotal;
    }
    printf("Total: $%.2f\n", total);
}

void confirmarPedido() {
    printf("\nConfirmando pedido...\n");
    verCarrito();
    printf("Gracias por su compra!\n");
    itemsCarrito = 0; // Vacía el carrito
}

int main() {
    int opcion;
    do {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1. Ver menu de productos\n");
        printf("2. Agregar producto al carrito\n");
        printf("3. Ver carrito y total\n");
        printf("4. Confirmar pedido\n");
        printf("5. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1: verMenuProductos(); break;
            case 2: agregarAlCarrito(); break;
            case 3: verCarrito(); break;
            case 4: confirmarPedido(); break;
            case 5: printf("Saliendo...\n"); break;
            default: printf("Opcion no valida.\n");
        }
    } while (opcion != 5);

    return 0;
}
