#include "grafo.hpp"
#include <fstream>
#include <string>
#include <stdexcept>
#include <sstream>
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

Grafo lerInstancia(const string& caminho) {

    ifstream arquivo(caminho);
    if (!arquivo.is_open()) {
        throw runtime_error("Erro ao abrir o arquivo: " + caminho);
    }

    string rotulo, linha;
    int V, E;
    arquivo >> rotulo >> V; 
    arquivo >> rotulo >> E;
    arquivo >> rotulo >> rotulo >> rotulo;
    getline(arquivo, linha); // Termina a linha de cabeçalho

    Grafo grafo(V);
    for (int i = 0; i < E; ++i) {
        getline(arquivo, linha);
        string id = "e" + to_string(i + 1);
        istringstream campos(linha.substr(id.size()));
        int origem, destino;
        campos >> origem >> destino;
        grafo.addAresta(origem - 1, destino - 1);
    }
    return grafo;
}