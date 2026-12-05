#include "grafo.hpp"
using namespace std;

Grafo::Grafo(int numVertices) {

    this->numVertices = numVertices;
    this->adjacencias.resize(numVertices);
}

void Grafo::addAresta(int origem, int destino) {

    this->adjacencias[origem].push_back(destino);
    this->adjacencias[destino].push_back(origem);
}

int Grafo::grau(int vertice) const {
    
    return this->adjacencias[vertice].size();
}

const vector<int>& Grafo::getVizinhos(int vertice) const {
    
    return this->adjacencias[vertice];
}

bool Grafo::arestaExiste(int origem, int destino) const {

    for (int vizinho : this->adjacencias[origem]) {
        if (vizinho == destino) {
            return true;
        }
    }
    return false;
}