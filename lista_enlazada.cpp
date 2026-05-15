#include <iostream>
using namespace std;

// ============================================================
// 1. ESTRUCTURA DEL NODO
// Cada nodo guarda un dato entero y un puntero al siguiente
// ============================================================
struct Nodo {
    int dato;        // El valor que almacena el nodo
    Nodo* siguiente; // Puntero al próximo nodo (o NULL si es el último)
};

// ============================================================
// 2. FUNCIÓN: AGREGAR NODO AL FINAL DE LA LISTA
// Recibe el valor a guardar y el puntero al último nodo
// ============================================================
Nodo* agregarNodo(Nodo* ultimo, int valor) {
    // Creamos un nuevo nodo en memoria dinámica con "new"
    Nodo* nuevo = new Nodo();

    // Guardamos el valor en el nodo
    nuevo->dato = valor;

    // El nuevo nodo no apunta a ninguno más (es el último)
    nuevo->siguiente = NULL;

    // Si ya existía un nodo anterior, lo enlazamos con el nuevo
    if (ultimo != NULL) {
        ultimo->siguiente = nuevo;
    }

    // Devolvemos el puntero al nuevo nodo (ahora es el último)
    return nuevo;
}

// ============================================================
// 3. FUNCIÓN: MOSTRAR TODOS LOS NODOS DE LA LISTA
// Recorre desde el primero hasta el NULL del final
// ============================================================
void mostrarLista(Nodo* primero) {
    // Si la lista está vacía, avisamos
    if (primero == NULL) {
        cout << "La lista está vacía." << endl;
        return;
    }

    cout << "\nContenido de la lista:\n" << endl;

    // Usamos un puntero auxiliar para recorrer sin perder el primero
    Nodo* actual = primero;

    while (actual != NULL) {
        cout << "[" << actual->dato << " | ";

        // Si hay un siguiente nodo, mostramos *; si es el último, NULL
        if (actual->siguiente != NULL) {
            cout << "*]  -->  ";
        } else {
            cout << "NULL]";
        }

        // Avanzamos al siguiente nodo
        actual = actual->siguiente;
    }

    cout << endl;
}

// ============================================================
// 4. FUNCIÓN: LIBERAR TODA LA MEMORIA DE LA LISTA
// Recorre la lista y hace delete nodo por nodo
// ============================================================
void liberarMemoria(Nodo* primero) {
    Nodo* actual = primero;

    while (actual != NULL) {
        Nodo* siguiente = actual->siguiente; // Guardamos el siguiente ANTES de borrar
        delete actual;                        // Liberamos el nodo actual
        actual = siguiente;                  // Avanzamos al siguiente
    }

    cout << "\nMemoria liberada correctamente." << endl;
}

// ============================================================
// PROGRAMA PRINCIPAL
// ============================================================
int main() {

    Nodo* primero = NULL; // Puntero al primer nodo (la lista empieza vacía)
    Nodo* ultimo  = NULL; // Puntero al último nodo (para enlazar fácilmente)

    char respuesta; // Guardará la respuesta S o N del usuario
    int  valor;     // Guardará el número ingresado

    cout << "==========================================" << endl;
    cout << "     LISTA ENLAZADA DINAMICA     " << endl;
    cout << "==========================================" << endl;

    // Menu
    do {
        cout << "\nDesea ingresar un nuevo valor? (S/N): ";
        cin >> respuesta;

        // Convertimos a mayúscula por si el usuario escribe 's' o 'n'
        respuesta = toupper(respuesta);

        if (respuesta == 'S') {
            cout << "Ingrese el valor: ";
            cin >> valor;

            // Llamamos a la función que crea y enlaza el nuevo nodo
            ultimo = agregarNodo(ultimo, valor);

            // Si es el primer nodo, lo guardamos también como primero
            if (primero == NULL) {
                primero = ultimo;
            }

            cout << "✓ Nodo con valor " << valor << " agregado." << endl;

        } else if (respuesta != 'N') {
            // El usuario escribió algo que no es S ni N
            cout << "Opcion no valida. Por favor ingrese S o N." << endl;
        }

    } while (respuesta != 'N');
    // Mostrando la lista completa
    mostrarLista(primero);
    // Liberando memoria
    liberarMemoria(primero);

    return 0;
}
