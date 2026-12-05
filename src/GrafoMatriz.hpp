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
};

} // namespace edd

#endif // GRAFO_MATRIZ_HPP