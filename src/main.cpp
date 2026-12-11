#include <iostream>
#include <string>
#include "Grafos.hpp"

// Tipo de dato personalizado para demostrar soporte genérico total
struct Ciudad {
    int codigo;
    std::string nombre;

    // Requerido para identificar y comparar vértices
    bool operator==(const Ciudad& otra) const {
        return codigo == otra.codigo;
    }
};

// Requerido para imprimir recorridos y rutas en consola
std::ostream& operator<<(std::ostream& os, const Ciudad& c) {
    os << c.nombre << " (#" << c.codigo << ")";
    return os;
}

int main() {
    std::cout << "=== PRUEBA 1: GRAFO CON MATRIZ DE ADYACENCIA (std::string) ===\n";
    // Capacidad inicial de 2 para forzar redimensionamiento dinámico sin desbordamiento
    edd::GrafoMatriz<std::string> redAerea(true, 2);

    redAerea.agregarVertice("Maracaibo");
    redAerea.agregarVertice("Valencia");
    redAerea.agregarVertice("Caracas");
    redAerea.agregarVertice("Merida");

    redAerea.agregarArista("Maracaibo", "Valencia", 550.0);
    redAerea.agregarArista("Valencia", "Caracas", 170.0);
    redAerea.agregarArista("Maracaibo", "Caracas", 750.0);
    redAerea.agregarArista("Maracaibo", "Merida", 420.0);

    redAerea.mostrarMatriz();
    redAerea.imprimirBFS("Maracaibo");
    redAerea.imprimirDFS("Maracaibo");
    redAerea.caminoMasCorto("Maracaibo", "Caracas");

    std::cout << "\n=== PRUEBA 2: GRAFO CON LISTA DE ADYACENCIA (struct Ciudad) ===\n";
    edd::GrafoLista<Ciudad> mapaZulia(false);

    Ciudad mcbo{1, "Maracaibo"};
    Ciudad cab{2, "Cabimas"};
    Ciudad ojeda{3, "Ciudad Ojeda"};
    Ciudad mach{4, "Machiques"};

    mapaZulia.agregarVertice(mcbo);
    mapaZulia.agregarVertice(cab);
    mapaZulia.agregarVertice(ojeda);
    mapaZulia.agregarVertice(mach);

    mapaZulia.agregarArista(mcbo, cab, 45.5);
    mapaZulia.agregarArista(cab, ojeda, 32.0);
    mapaZulia.agregarArista(mcbo, mach, 130.0);

    mapaZulia.mostrarLista();
    mapaZulia.imprimirBFS(mcbo);
    mapaZulia.imprimirDFS(mcbo);
    mapaZulia.caminoMasCorto(mcbo, ojeda);

    std::cout << "\n=== PRUEBA 3: RESISTENCIA A FALLOS Y GESTION DE MEMORIA ===\n";
    Ciudad fantasma{999, "Inexistente"};

    std::cout << "1. Arista hacia nodo inexistente: "
              << (mapaZulia.agregarArista(mcbo, fantasma, 10.0) ? "ERROR" : "Bloqueado con exito") << "\n";
    std::cout << "2. Arista con peso negativo: "
              << (mapaZulia.agregarArista(mcbo, cab, -25.0) ? "ERROR" : "Bloqueado con exito") << "\n";
    std::cout << "3. Vertice duplicado: "
              << (mapaZulia.agregarVertice(mcbo) ? "ERROR" : "Bloqueado con exito") << "\n";

    // Prueba de constructor de copia (Regla de los Tres - evita double free)
    edd::GrafoLista<Ciudad> copiaMapa = mapaZulia;
    copiaMapa.eliminarVertice(cab);
    std::cout << "4. Vertices en original tras borrar en copia: "
              << mapaZulia.obtenerCantidadVertices() << " (esperado: 4)\n";
    std::cout << "5. Vertices en copia tras eliminar Cabimas: "
              << copiaMapa.obtenerCantidadVertices() << " (esperado: 3)\n";
    copiaMapa.caminoMasCorto(mcbo, ojeda);

    return 0;
}