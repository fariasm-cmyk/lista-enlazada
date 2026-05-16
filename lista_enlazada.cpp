// ============================================================
//  Lista Enlazada Dinamica en C++
//  Conceptos: punteros, nodos, new/delete, listas enlazadas
// ============================================================

#include <iostream>
#include <limits>
using namespace std;

// ──────────────────────────────────────────────────────────
// 1. Estructura del Nodo
//    - dato      : valor entero almacenado
//    - siguiente : puntero al proximo nodo
// ──────────────────────────────────────────────────────────
struct Nodo {
    int dato;
    Nodo* siguiente;
};

// ──────────────────────────────────────────────────────────
// 2. Agregar un nodo al final de la lista
// ──────────────────────────────────────────────────────────
void agregarNodo(Nodo*& cabeza, int valor) {
    // Reservar memoria dinamica para el nuevo nodo
    Nodo* nuevoNodo      = new Nodo();
    nuevoNodo->dato      = valor;
    nuevoNodo->siguiente = nullptr;  // El nuevo nodo es el ultimo

    if (cabeza == nullptr) {
        // Lista vacia: el nuevo nodo ES la cabeza
        cabeza = nuevoNodo;
    } else {
        // Recorrer hasta el ultimo nodo y enlazar
        Nodo* temp = cabeza;
        while (temp->siguiente != nullptr) {
            temp = temp->siguiente;
        }
        temp->siguiente = nuevoNodo;
    }
}

// ──────────────────────────────────────────────────────────
// 3. Mostrar la lista completa
// ──────────────────────────────────────────────────────────
void mostrarLista(Nodo* cabeza) {
    if (cabeza == nullptr) {
        cout << "  (La lista esta vacia)" << endl;
        return;
    }

    Nodo* temp = cabeza;
    while (temp != nullptr) {
        cout << "[" << temp->dato << " | ";
        if (temp->siguiente != nullptr) {
            cout << "*]  -->  ";
        } else {
            cout << "NULL]";
        }
        temp = temp->siguiente;
    }
    cout << endl;
}

// ──────────────────────────────────────────────────────────
// 4. Liberar toda la memoria dinamica reservada
// ──────────────────────────────────────────────────────────
void liberarMemoria(Nodo*& cabeza) {
    Nodo* temp = nullptr;
    while (cabeza != nullptr) {
        temp   = cabeza;             // Guardar nodo actual
        cabeza = cabeza->siguiente;  // Avanzar al siguiente
        delete temp;                 // Liberar nodo actual
    }
}

// ──────────────────────────────────────────────────────────
// Programa principal
// ──────────────────────────────────────────────────────────
int main() {
    Nodo* cabeza = nullptr;  // Lista inicialmente vacia
    char  opcion;
    int   valor;

    cout << "============================================" << endl;
    cout << "    LISTA ENLAZADA DINAMICA EN C++         " << endl;
    cout << "============================================" << endl;

    // ── Menu interactivo ──────────────────────────────────
    do {
        cout << "\n¿Desea ingresar un nuevo valor? (S/N): ";
        cin  >> opcion;
        // Limpiar el buffer para evitar lecturas fantasma en Windows/CLion
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        opcion = toupper(opcion);

        if (opcion == 'S') {
            cout << "  Ingrese el valor entero: ";
            cin  >> valor;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            agregarNodo(cabeza, valor);
            cout << "  >> Nodo agregado correctamente." << endl;
        } else if (opcion != 'N') {
            cout << "  Opcion no valida. Ingrese S o N." << endl;
        }

    } while (opcion != 'N');

    // ── Mostrar lista ─────────────────────────────────────
    cout << "\n============================================" << endl;
    cout << "        Contenido de la lista:             " << endl;
    cout << "============================================" << endl;
    mostrarLista(cabeza);

    // ── Liberar memoria ───────────────────────────────────
    liberarMemoria(cabeza);
    cout << "\n>> Memoria liberada correctamente." << endl;
    cout << "============================================" << endl;

    return 0;
}
