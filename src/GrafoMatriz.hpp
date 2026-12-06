#ifndef GRAFO_MATRIZ_HPP
#define GRAFO_MATRIZ_HPP

#include <iostream>
#include <limits>
#include <new>
#include <utility>
#include "EstructurasAux.hpp"

namespace edd {

template <typename T>
class GrafoMatriz {
private:
    T* vertices;
    double** matriz;
    bool** existeArista;
    size_t numVertices;
    size_t capacidad;
    bool esDirigido;

    static constexpr double INF = std::numeric_limits<double>::infinity();
    static constexpr size_t MAX_CAPACIDAD_SEGURA = 10000;

    int buscarIndice(const T& dato) const {
        for (size_t i = 0; i < numVertices; ++i) {
            if (vertices[i] == dato) return static_cast<int>(i);
        }
        return -1;
    }

    bool redimensionar(size_t nuevaCapacidad) {
        if (nuevaCapacidad <= capacidad || nuevaCapacidad > MAX_CAPACIDAD_SEGURA) {
            return false;
        }

        T* nuevosVertices = new (std::nothrow) T[nuevaCapacidad];
        double** nuevaMatriz = new (std::nothrow) double*[nuevaCapacidad];
        bool** nuevaExiste = new (std::nothrow) bool*[nuevaCapacidad];

        if (!nuevosVertices || !nuevaMatriz || !nuevaExiste) {
            delete[] nuevosVertices;
            delete[] nuevaMatriz;
            delete[] nuevaExiste;
            return false;
        }

        for (size_t i = 0; i < nuevaCapacidad; ++i) {
            nuevaMatriz[i] = new (std::nothrow) double[nuevaCapacidad];
            nuevaExiste[i] = new (std::nothrow) bool[nuevaCapacidad];
            if (!nuevaMatriz[i] || !nuevaExiste[i]) {
                for (size_t k = 0; k <= i; ++k) {
                    delete[] nuevaMatriz[k];
                    delete[] nuevaExiste[k];
                }
                delete[] nuevosVertices;
                delete[] nuevaMatriz;
                delete[] nuevaExiste;
                return false;
            }
            for (size_t j = 0; j < nuevaCapacidad; ++j) {
                nuevaMatriz[i][j] = INF;
                nuevaExiste[i][j] = false;
            }
        }

        for (size_t i = 0; i < numVertices; ++i) {
            nuevosVertices[i] = vertices[i];
            for (size_t j = 0; j < numVertices; ++j) {
                nuevaMatriz[i][j] = matriz[i][j];
                nuevaExiste[i][j] = existeArista[i][j];
            }
        }

        liberarMemoria();
        vertices = nuevosVertices;
        matriz = nuevaMatriz;
        existeArista = nuevaExiste;
        capacidad = nuevaCapacidad;
        return true;
    }

    void liberarMemoria() {
        if (matriz) {
            for (size_t i = 0; i < capacidad; ++i) {
                delete[] matriz[i];
            }
            delete[] matriz;
            matriz = nullptr;
        }
        if (existeArista) {
            for (size_t i = 0; i < capacidad; ++i) {
                delete[] existeArista[i];
            }
            delete[] existeArista;
            existeArista = nullptr;
        }
        delete[] vertices;
        vertices = nullptr;
    }

public:
    GrafoMatriz(bool dirigido = false, size_t capacidadInicial = 10)
        : vertices(nullptr), matriz(nullptr), existeArista(nullptr),
          numVertices(0), capacidad(0), esDirigido(dirigido) {
        if (capacidadInicial == 0) capacidadInicial = 4;
        if (capacidadInicial > MAX_CAPACIDAD_SEGURA) capacidadInicial = MAX_CAPACIDAD_SEGURA;
        redimensionar(capacidadInicial);
    }

    // Constructor de copia (Regla de los Tres)
    GrafoMatriz(const GrafoMatriz& otro)
        : vertices(nullptr), matriz(nullptr), existeArista(nullptr),
          numVertices(0), capacidad(0), esDirigido(otro.esDirigido) {
        if (redimensionar(otro.capacidad)) {
            numVertices = otro.numVertices;
            for (size_t i = 0; i < numVertices; ++i) {
                vertices[i] = otro.vertices[i];
                for (size_t j = 0; j < numVertices; ++j) {
                    matriz[i][j] = otro.matriz[i][j];
                    existeArista[i][j] = otro.existeArista[i][j];
                }
            }
        }
    }

    // Operador de asignación seguro
    GrafoMatriz& operator=(const GrafoMatriz& otro) {
        if (this != &otro) {
            GrafoMatriz temp(otro);
            std::swap(vertices, temp.vertices);
            std::swap(matriz, temp.matriz);
            std::swap(existeArista, temp.existeArista);
            std::swap(numVertices, temp.numVertices);
            std::swap(capacidad, temp.capacidad);
            std::swap(esDirigido, temp.esDirigido);
        }
        return *this;
    }

    ~GrafoMatriz() {
        liberarMemoria();
    }

    bool agregarVertice(const T& dato) {
        if (buscarIndice(dato) != -1) return false;

        if (numVertices >= capacidad) {
            size_t nuevaCap = (capacidad > MAX_CAPACIDAD_SEGURA / 2)
                                  ? MAX_CAPACIDAD_SEGURA
                                  : capacidad * 2;
            if (!redimensionar(nuevaCap)) return false;
        }

        vertices[numVertices++] = dato;
        return true;
    }

    bool agregarArista(const T& origen, const T& destino, double peso = 1.0) {
        if (peso < 0 || peso == INF) return false;

        int idxOrigen = buscarIndice(origen);
        int idxDestino = buscarIndice(destino);
        if (idxOrigen == -1 || idxDestino == -1) return false;

        matriz[idxOrigen][idxDestino] = peso;
        existeArista[idxOrigen][idxDestino] = true;

        if (!esDirigido) {
            matriz[idxDestino][idxOrigen] = peso;
            existeArista[idxDestino][idxOrigen] = true;
        }
        return true;
    }

    bool eliminarArista(const T& origen, const T& destino) {
        int idxOrigen = buscarIndice(origen);
        int idxDestino = buscarIndice(destino);
        if (idxOrigen == -1 || idxDestino == -1) return false;

        matriz[idxOrigen][idxDestino] = INF;
        existeArista[idxOrigen][idxDestino] = false;

        if (!esDirigido) {
            matriz[idxDestino][idxOrigen] = INF;
            existeArista[idxDestino][idxOrigen] = false;
        }
        return true;
    }

    bool eliminarVertice(const T& dato) {
        int idx = buscarIndice(dato);
        if (idx == -1) return false;

        size_t pos = static_cast<size_t>(idx);
        for (size_t i = pos; i < numVertices - 1; ++i) {
            vertices[i] = vertices[i + 1];
        }

        for (size_t i = pos; i < numVertices - 1; ++i) {
            for (size_t j = 0; j < numVertices; ++j) {
                matriz[i][j] = matriz[i + 1][j];
                existeArista[i][j] = existeArista[i + 1][j];
            }
        }

        for (size_t i = 0; i < numVertices - 1; ++i) {
            for (size_t j = pos; j < numVertices - 1; ++j) {
                matriz[i][j] = matriz[i][j + 1];
                existeArista[i][j] = existeArista[i][j + 1];
            }
        }

        size_t ultimo = numVertices - 1;
        for (size_t k = 0; k < numVertices; ++k) {
            matriz[ultimo][k] = INF;
            existeArista[ultimo][k] = false;
            matriz[k][ultimo] = INF;
            existeArista[k][ultimo] = false;
        }

        numVertices--;
        return true;
    }

    bool existeVertice(const T& dato) const {
        return buscarIndice(dato) != -1;
    }

    bool hayArista(const T& origen, const T& destino) const {
        int u = buscarIndice(origen);
        int v = buscarIndice(destino);
        if (u == -1 || v == -1) return false;
        return existeArista[u][v];
    }

    size_t obtenerCantidadVertices() const { return numVertices; }

    // [Aquí se añadirán los algoritmos de recorrido y Dijkstra en el Commit 4]
    // Recorrido en Anchura (BFS)
    void imprimirBFS(const T& inicio) const {
        int idxInicio = buscarIndice(inicio);
        if (idxInicio == -1 || numVertices == 0) {
            std::cout << "[Aviso] Vertice inicial no encontrado.\n";
            return;
        }

        bool* visitado = new (std::nothrow) bool[numVertices]();
        if (!visitado) return;

        Cola<int> cola;
        visitado[idxInicio] = true;
        cola.encolar(idxInicio);

        std::cout << "BFS (Matriz): ";
        int actual;
        while (cola.obtenerFrente(actual)) {
            cola.desencolar();
            std::cout << vertices[actual] << " ";

            for (size_t i = 0; i < numVertices; ++i) {
                if (existeArista[actual][i] && !visitado[i]) {
                    visitado[i] = true;
                    cola.encolar(static_cast<int>(i));
                }
            }
        }
        std::cout << "\n";
        delete[] visitado;
    }

    // Recorrido en Profundidad (DFS Iterativo - evita desbordamiento de pila)
    void imprimirDFS(const T& inicio) const {
        int idxInicio = buscarIndice(inicio);
        if (idxInicio == -1 || numVertices == 0) {
            std::cout << "[Aviso] Vertice inicial no encontrado.\n";
            return;
        }

        bool* visitado = new (std::nothrow) bool[numVertices]();
        if (!visitado) return;

        Pila<int> pila;
        pila.apilar(idxInicio);

        std::cout << "DFS (Matriz): ";
        int actual;
        while (pila.obtenerTope(actual)) {
            pila.desapilar();
            if (!visitado[actual]) {
                visitado[actual] = true;
                std::cout << vertices[actual] << " ";

                for (int i = static_cast<int>(numVertices) - 1; i >= 0; --i) {
                    if (existeArista[actual][i] && !visitado[i]) {
                        pila.apilar(i);
                    }
                }
            }
        }
        std::cout << "\n";
        delete[] visitado;
    }

    // Camino más corto (Algoritmo de Dijkstra con prevención de overflow)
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

            for (size_t j = 0; j < numVertices; ++j) {
                if (!visitado[j] && existeArista[minIdx][j] && dist[minIdx] != INF) {
                    if (matriz[minIdx][j] < INF - dist[minIdx]) {
                        double nuevaDist = dist[minIdx] + matriz[minIdx][j];
                        if (nuevaDist < dist[j]) {
                            dist[j] = nuevaDist;
                            padre[j] = minIdx;
                        }
                    }
                }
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
                    std::cout << vertices[paso] << (ruta.estaVacia() ? "" : " -> ");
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

            Pila<int> pila;
            pila.apilar(static_cast<int>(inicio));

            int u;
            while (pila.obtenerTope(u)) {
                if (estado[u] == 0) {
                    estado[u] = 1;
                    for (size_t v = 0; v < numVertices; ++v) {
                        if (!existeArista[u][v]) continue;

                        if (esDirigido) {
                            if (estado[v] == 1) {
                                delete[] estado;
                                delete[] padre;
                                return true;
                            }
                            if (estado[v] == 0) pila.apilar(static_cast<int>(v));
                        } else {
                            if (estado[v] == 0) {
                                padre[v] = u;
                                pila.apilar(static_cast<int>(v));
                            } else if (static_cast<int>(v) != padre[u]) {
                                delete[] estado;
                                delete[] padre;
                                return true;
                            }
                        }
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

    void mostrarMatriz() const {
        std::cout << "\n--- Matriz de Adyacencia ---\n\t";
        for (size_t i = 0; i < numVertices; ++i) std::cout << vertices[i] << "\t";
        std::cout << "\n";
        for (size_t i = 0; i < numVertices; ++i) {
            std::cout << vertices[i] << "\t";
            for (size_t j = 0; j < numVertices; ++j) {
                if (existeArista[i][j]) std::cout << matriz[i][j] << "\t";
                else std::cout << "-\t";
            }
            std::cout << "\n";
        }
    }
};

} 


#endif // GRAFO_MATRIZ_HPP