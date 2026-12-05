#ifndef ESTRUCTURAS_AUX_HPP
#define ESTRUCTURAS_AUX_HPP

#include <iostream>
#include <new> // std::nothrow

namespace edd {

// Nodo genérico para Cola y Pila
template <typename T>
struct NodoAux {
    T dato;
    NodoAux<T>* siguiente;
    NodoAux(const T& val) : dato(val), siguiente(nullptr) {}
};

// Cola Dinámica (FIFO) - Para recorrido BFS
template <typename T>
class Cola {
private:
    NodoAux<T>* frente;
    NodoAux<T>* final;
    size_t tamano;

public:
    Cola() : frente(nullptr), final(nullptr), tamano(0) {}

    ~Cola() {
        while (!estaVacia()) {
            desencolar();
        }
    }

    bool estaVacia() const { return frente == nullptr; }
    size_t obtenerTamano() const { return tamano; }

    bool encolar(const T& valor) {
        NodoAux<T>* nuevo = new (std::nothrow) NodoAux<T>(valor);
        if (!nuevo) return false; // Protección contra falta de RAM

        if (estaVacia()) {
            frente = final = nuevo;
        } else {
            final->siguiente = nuevo;
            final = nuevo;
        }
        tamano++;
        return true;
    }

    bool desencolar() {
        if (estaVacia()) return false;
        NodoAux<T>* temp = frente;
        frente = frente->siguiente;
        if (!frente) final = nullptr;
        delete temp;
        tamano--;
        return true;
    }

    bool obtenerFrente(T& destino) const {
        if (estaVacia()) return false;
        destino = frente->dato;
        return true;
    }
};

// Pila Dinámica (LIFO) - Para recorrido DFS iterativo (evita Stack Overflow)
template <typename T>
class Pila {
private:
    NodoAux<T>* tope;
    size_t tamano;

public:
    Pila() : tope(nullptr), tamano(0) {}

    ~Pila() {
        while (!estaVacia()) {
            desapilar();
        }
    }

    bool estaVacia() const { return tope == nullptr; }
    size_t obtenerTamano() const { return tamano; }

    bool apilar(const T& valor) {
        NodoAux<T>* nuevo = new (std::nothrow) NodoAux<T>(valor);
        if (!nuevo) return false;

        nuevo->siguiente = tope;
        tope = nuevo;
        tamano++;
        return true;
    }

    bool desapilar() {
        if (estaVacia()) return false;
        NodoAux<T>* temp = tope;
        tope = tope->siguiente;
        delete temp;
        tamano--;
        return true;
    }

    bool obtenerTope(T& destino) const {
        if (estaVacia()) return false;
        destino = tope->dato;
        return true;
    }
};

} // namespace edd

#endif // ESTRUCTURAS_AUX_HPP