#ifndef GRAFO_LISTA_HPP
#define GRAFO_LISTA_HPP

#include <iostream>
#include <limits>
#include <new>
#include <utility>
#include "EstructurasAux.hpp"

namespace edd {

template <typename T>
class GrafoLista {
private:
    struct Arista {
        size_t destinoIdx;
        double peso;
        Arista* siguiente;
        Arista(size_t dest, double p) : destinoIdx(dest), peso(p), siguiente(nullptr) {}
    };

    struct Vertice {
        T dato;
        Arista* cabezaAdyacencia;
        Vertice() : cabezaAdyacencia(nullptr) {}
    };

    Vertice* listaVertices;
    size_t numVertices;
    size_t capacidad;
    bool esDirigido;

    static constexpr double INF = std::numeric_limits<double>::infinity();
    static constexpr size_t MAX_CAPACIDAD_SEGURA = 50000;

    int buscarIndice(const T& dato) const {
        for (size_t i = 0; i < numVertices; ++i) {
            if (listaVertices[i].dato == dato) return static_cast<int>(i);
        }
        return -1;
    }

    bool redimensionar(size_t nuevaCapacidad) {
        if (nuevaCapacidad <= capacidad || nuevaCapacidad > MAX_CAPACIDAD_SEGURA) {
            return false;
        }
        Vertice* nuevaLista = new (std::nothrow) Vertice[nuevaCapacidad];
        if (!nuevaLista) return false;

        for (size_t i = 0; i < numVertices; ++i) {
            nuevaLista[i].dato = listaVertices[i].dato;
            nuevaLista[i].cabezaAdyacencia = listaVertices[i].cabezaAdyacencia;
        }

        delete[] listaVertices;
        listaVertices = nuevaLista;
        capacidad = nuevaCapacidad;
        return true;
    }

    void limpiarAdyacencias(Arista* cabeza) {
        while (cabeza) {
            Arista* temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
        }
    }

    void liberarTodo() {
        if (listaVertices) {
            for (size_t i = 0; i < numVertices; ++i) {
                limpiarAdyacencias(listaVertices[i].cabezaAdyacencia);
            }
            delete[] listaVertices;
            listaVertices = nullptr;
        }
        numVertices = 0;
        capacidad = 0;
    }

public:
    GrafoLista(bool dirigido = false, size_t capacidadInicial = 10)
        : listaVertices(nullptr), numVertices(0), capacidad(0), esDirigido(dirigido) {
        if (capacidadInicial == 0) capacidadInicial = 4;
        if (capacidadInicial > MAX_CAPACIDAD_SEGURA) capacidadInicial = MAX_CAPACIDAD_SEGURA;
        redimensionar(capacidadInicial);
    }

    // Constructor de copia profundo (Regla de los Tres)
    GrafoLista(const GrafoLista& otro)
        : listaVertices(nullptr), numVertices(0), capacidad(0), esDirigido(otro.esDirigido) {
        if (redimensionar(otro.capacidad)) {
            numVertices = otro.numVertices;
            for (size_t i = 0; i < numVertices; ++i) {
                listaVertices[i].dato = otro.listaVertices[i].dato;
                Arista* actual = otro.listaVertices[i].cabezaAdyacencia;
                Arista** colaPtr = &(listaVertices[i].cabezaAdyacencia);
                while (actual) {
                    *colaPtr = new (std::nothrow) Arista(actual->destinoIdx, actual->peso);
                    if (*colaPtr) colaPtr = &((*colaPtr)->siguiente);
                    actual = actual->siguiente;
                }
            }
        }
    }

    // Operador de asignación seguro
    GrafoLista& operator=(const GrafoLista& otro) {
        if (this != &otro) {
            GrafoLista temp(otro);
            std::swap(listaVertices, temp.listaVertices);
            std::swap(numVertices, temp.numVertices);
            std::swap(capacidad, temp.capacidad);
            std::swap(esDirigido, temp.esDirigido);
        }
        return *this;
    }

    ~GrafoLista() {
        liberarTodo();
    }

    bool agregarVertice(const T& dato) {
        if (buscarIndice(dato) != -1) return false;

        if (numVertices >= capacidad) {
            size_t nuevaCap = (capacidad > MAX_CAPACIDAD_SEGURA / 2)
                                  ? MAX_CAPACIDAD_SEGURA
                                  : capacidad * 2;
            if (!redimensionar(nuevaCap)) return false;
        }

        listaVertices[numVertices].dato = dato;
        listaVertices[numVertices].cabezaAdyacencia = nullptr;
        numVertices++;
        return true;
    }

    bool agregarArista(const T& origen, const T& destino, double peso = 1.0) {
        if (peso < 0 || peso == INF) return false;

        int u = buscarIndice(origen);
        int v = buscarIndice(destino);
        if (u == -1 || v == -1) return false;

        auto insertarOActualizar = [&](size_t idxU, size_t idxV) -> bool {
            Arista* actual = listaVertices[idxU].cabezaAdyacencia;
            while (actual) {
                if (actual->destinoIdx == idxV) {
                    actual->peso = peso;
                    return true;
                }
                actual = actual->siguiente;
            }
            Arista* nueva = new (std::nothrow) Arista(idxV, peso);
            if (!nueva) return false;
            nueva->siguiente = listaVertices[idxU].cabezaAdyacencia;
            listaVertices[idxU].cabezaAdyacencia = nueva;
            return true;
        };

        if (!insertarOActualizar(static_cast<size_t>(u), static_cast<size_t>(v))) return false;
        if (!esDirigido && u != v) {
            return insertarOActualizar(static_cast<size_t>(v), static_cast<size_t>(u));
        }
        return true;
    }

    bool eliminarArista(const T& origen, const T& destino) {
        int u = buscarIndice(origen);
        int v = buscarIndice(destino);
        if (u == -1 || v == -1) return false;

        auto borrarDeLista = [&](size_t idxU, size_t idxV) -> bool {
            Arista* actual = listaVertices[idxU].cabezaAdyacencia;
            Arista* anterior = nullptr;
            while (actual) {
                if (actual->destinoIdx == idxV) {
                    if (anterior) anterior->siguiente = actual->siguiente;
                    else listaVertices[idxU].cabezaAdyacencia = actual->siguiente;
                    delete actual;
                    return true;
                }
                anterior = actual;
                actual = actual->siguiente;
            }
            return false;
        };

        bool ok = borrarDeLista(static_cast<size_t>(u), static_cast<size_t>(v));
        if (!esDirigido && u != v) {
            borrarDeLista(static_cast<size_t>(v), static_cast<size_t>(u));
        }
        return ok;
    }

    bool eliminarVertice(const T& dato) {
        int idx = buscarIndice(dato);
        if (idx == -1) return false;

        size_t pos = static_cast<size_t>(idx);
        limpiarAdyacencias(listaVertices[pos].cabezaAdyacencia);

        for (size_t i = pos; i < numVertices - 1; ++i) {
            listaVertices[i] = listaVertices[i + 1];
        }
        numVertices--;

        // Limpiar referencias al vértice eliminado y reajustar índices mayores
        for (size_t i = 0; i < numVertices; ++i) {
            Arista* actual = listaVertices[i].cabezaAdyacencia;
            Arista* anterior = nullptr;
            while (actual) {
                if (actual->destinoIdx == pos) {
                    Arista* aBorrar = actual;
                    if (anterior) anterior->siguiente = actual->siguiente;
                    else listaVertices[i].cabezaAdyacencia = actual->siguiente;
                    actual = actual->siguiente;
                    delete aBorrar;
                } else {
                    if (actual->destinoIdx > pos) {
                        actual->destinoIdx--;
                    }
                    anterior = actual;
                    actual = actual->siguiente;
                }
            }
        }
        return true;
    }

    bool existeVertice(const T& dato) const {
        return buscarIndice(dato) != -1;
    }

    bool hayArista(const T& origen, const T& destino) const {
        int u = buscarIndice(origen);
        int v = buscarIndice(destino);
        if (u == -1 || v == -1) return false;

        Arista* actual = listaVertices[u].cabezaAdyacencia;
        while (actual) {
            if (actual->destinoIdx == static_cast<size_t>(v)) return true;
            actual = actual->siguiente;
        }
        return false;
    }

    size_t obtenerCantidadVertices() const { return numVertices; }

    // [Aquí se añadirán los algoritmos de recorrido, Dijkstra y utilidades en el Commit 6]
};

} // namespace edd

#endif // GRAFO_LISTA_HPP