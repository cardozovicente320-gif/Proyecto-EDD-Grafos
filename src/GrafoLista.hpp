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
     int obtenerGradoSalida(const T& dato) const {
        int idx = buscarIndice(dato);
        if (idx == -1) return -1;

        int grado = 0;
        Arista* actual = listaVertices[idx].cabezaAdyacencia;
        while (actual) {
            grado++;
            actual = actual->siguiente;
        }
        return grado;
    }

    // Grado de entrada
    int obtenerGradoEntrada(const T& dato) const {
        int idx = buscarIndice(dato);
        if (idx == -1) return -1;

        int grado = 0;
        for (size_t i = 0; i < numVertices; ++i) {
            Arista* actual = listaVertices[i].cabezaAdyacencia;
            while (actual) {
                if (actual->destinoIdx == static_cast<size_t>(idx)) grado++;
                actual = actual->siguiente;
            }
        }
        return grado;
    }

    // Recorrido en Anchura (BFS)
    void imprimirBFS(const T& inicio) const {
        int idxInicio = buscarIndice(inicio);
        if (idxInicio == -1 || numVertices == 0) {
            std::cout << "[Aviso] Vertice inicial no encontrado.\n";
            return;
        }

        bool* visitado = new (std::nothrow) bool[numVertices]();
        if (!visitado) return;

        Cola<size_t> cola;
        visitado[idxInicio] = true;
        cola.encolar(static_cast<size_t>(idxInicio));

        std::cout << "BFS (Lista): ";
        size_t actual;
        while (cola.obtenerFrente(actual)) {
            cola.desencolar();
            std::cout << listaVertices[actual].dato << " ";

            Arista* vecino = listaVertices[actual].cabezaAdyacencia;
            while (vecino) {
                if (!visitado[vecino->destinoIdx]) {
                    visitado[vecino->destinoIdx] = true;
                    cola.encolar(vecino->destinoIdx);
                }
                vecino = vecino->siguiente;
            }
        }
        std::cout << "\n";
        delete[] visitado;
    }

    // Recorrido en Profundidad (DFS Iterativo)
    void imprimirDFS(const T& inicio) const {
        int idxInicio = buscarIndice(inicio);
        if (idxInicio == -1 || numVertices == 0) {
            std::cout << "[Aviso] Vertice inicial no encontrado.\n";
            return;
        }

        bool* visitado = new (std::nothrow) bool[numVertices]();
        if (!visitado) return;

        Pila<size_t> pila;
        pila.apilar(static_cast<size_t>(idxInicio));

        std::cout << "DFS (Lista): ";
        size_t actual;
        while (pila.obtenerTope(actual)) {
            pila.desapilar();
            if (!visitado[actual]) {
                visitado[actual] = true;
                std::cout << listaVertices[actual].dato << " ";

                Arista* vecino = listaVertices[actual].cabezaAdyacencia;
                while (vecino) {
                    if (!visitado[vecino->destinoIdx]) {
                        pila.apilar(vecino->destinoIdx);
                    }
                    vecino = vecino->siguiente;
                }
            }
        }
        std::cout << "\n";
        delete[] visitado;
    }

    // Camino más corto (Dijkstra con prevención de overflow)
    double caminoMasCorto(const T& origen, const T& destino, bool imprimirRuta = true) const {
        int u = buscarIndice(origen);
        int v = buscarIndice(destino);
        if (u == -1 || v == -1) return -1.0;

        double* dist = new (std::nothrow) double[numVertices];
        int* padre = new (std::nothrow) int[numVertices];
        bool* visitado = new (std::nothrow) bool[numVertices]();

        if (!dist || !padre || !visitado) {
            delete[] dist;
            delete[] padre;
            delete[] visitado;
            return -1.0;
        }

        for (size_t i = 0; i < numVertices; ++i) {
            dist[i] = INF;
            padre[i] = -1;
        }
        dist[u] = 0.0;

        for (size_t count = 0; count < numVertices; ++count) {
            int minIdx = -1;
            double minVal = INF;

            for (size_t i = 0; i < numVertices; ++i) {
                if (!visitado[i] && dist[i] < minVal) {
                    minVal = dist[i];
                    minIdx = static_cast<int>(i);
                }
            }

            if (minIdx == -1 || minIdx == v) break;
            visitado[minIdx] = true;

            Arista* vecino = listaVertices[minIdx].cabezaAdyacencia;
            while (vecino) {
                size_t j = vecino->destinoIdx;
                if (!visitado[j] && dist[minIdx] != INF && vecino->peso < INF - dist[minIdx]) {
                    double nuevaDist = dist[minIdx] + vecino->peso;
                    if (nuevaDist < dist[j]) {
                        dist[j] = nuevaDist;
                        padre[j] = minIdx;
                    }
                }
                vecino = vecino->siguiente;
            }
        }

        double resultado = (dist[v] == INF) ? -1.0 : dist[v];

        if (imprimirRuta) {
            if (resultado < 0) {
                std::cout << "No existe camino entre " << origen << " y " << destino << ".\n";
            } else {
                Pila<int> ruta;
                for (int curr = v; curr != -1; curr = padre[curr]) {
                    ruta.apilar(curr);
                }
                std::cout << "Ruta mas corta (" << resultado << "): ";
                int paso;
                while (ruta.obtenerTope(paso)) {
                    ruta.desapilar();
                    std::cout << listaVertices[paso].dato << (ruta.estaVacia() ? "" : " -> ");
                }
                std::cout << "\n";
            }
        }

        delete[] dist;
        delete[] padre;
        delete[] visitado;
        return resultado;
    }

    // Detección de ciclos (soporta grafos dirigidos y no dirigidos)
    bool tieneCiclos() const {
        if (numVertices == 0) return false;

        int* estado = new (std::nothrow) int[numVertices](); // 0: no visitado, 1: visitando, 2: visitado
        int* padre = new (std::nothrow) int[numVertices];
        if (!estado || !padre) {
            delete[] estado;
            delete[] padre;
            return false;
        }
        for (size_t i = 0; i < numVertices; ++i) padre[i] = -1;

        for (size_t inicio = 0; inicio < numVertices; ++inicio) {
            if (estado[inicio] != 0) continue;

            Pila<size_t> pila;
            pila.apilar(inicio);

            size_t u;
            while (pila.obtenerTope(u)) {
                if (estado[u] == 0) {
                    estado[u] = 1;
                    Arista* vecino = listaVertices[u].cabezaAdyacencia;
                    while (vecino) {
                        size_t v = vecino->destinoIdx;
                        if (esDirigido) {
                            if (estado[v] == 1) {
                                delete[] estado;
                                delete[] padre;
                                return true;
                            }
                            if (estado[v] == 0) pila.apilar(v);
                        } else {
                            if (estado[v] == 0) {
                                padre[v] = static_cast<int>(u);
                                pila.apilar(v);
                            } else if (static_cast<int>(v) != padre[u]) {
                                delete[] estado;
                                delete[] padre;
                                return true;
                            }
                        }
                        vecino = vecino->siguiente;
                    }
                } else {
                    estado[u] = 2;
                    pila.desapilar();
                }
            }
        }

        delete[] estado;
        delete[] padre;
        return false;
    }

    void mostrarLista() const {
        std::cout << "\n--- Lista de Adyacencia ---\n";
        for (size_t i = 0; i < numVertices; ++i) {
            std::cout << "[" << listaVertices[i].dato << "] -> ";
            Arista* actual = listaVertices[i].cabezaAdyacencia;
            while (actual) {
                std::cout << "(" << listaVertices[actual->destinoIdx].dato
                          << ", peso: " << actual->peso << ") -> ";
                actual = actual->siguiente;
            }
            std::cout << "NULL\n";
        }
    }   

}; // namespace edd

#endif; // GRAFO_LISTA_HPP 
}