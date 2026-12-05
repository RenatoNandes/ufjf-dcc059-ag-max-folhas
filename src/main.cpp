#include <iostream>
#include "grafo.hpp"
using namespace std;

int main(int argc, char* argv[]) {
    
    Grafo g = lerInstancia(argv[1]);
    cout << "Vertices: " << g.numVertices << "\n";
    cout << "Grau do vertice 2: " << g.grau(1) << "\n";   // esperado: 5
    cout << "Aresta 2-30 existe? " << g.arestaExiste(1, 29) << "\n";   // esperado: 1
}