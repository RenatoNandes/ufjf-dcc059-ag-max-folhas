#include "verificador.hpp"
#include <queue>
#include <vector>
using namespace std;

bool verificarArvore(const Grafo& grafo, const Arvore& arvore, int& folhas) {

    int numVertices = grafo.numVertices;
    folhas = 0;

    // 1) Uma árvore com n vértices tem n-1 arestas
    if ((int) arvore.size() != numVertices - 1) {
        return false;
    }

    // Lista de adjacência só com as arestas da árvore
    vector<vector<int>> adjacenciasArvore(numVertices);

    for (const auto& aresta : arvore) {
        int origem = aresta.first;
        int destino = aresta.second;

        // 2) Vértices válidos e aresta existente no grafo original
        if (origem < 0 || origem >= numVertices || destino < 0 || destino >= numVertices) {
            return false;
        }
        if (!grafo.arestaExiste(origem, destino)) {
            return false;
        }

        adjacenciasArvore[origem].push_back(destino);
        adjacenciasArvore[destino].push_back(origem);
    }

    // 3) Conexa: a BFS a partir do vértice 0 precisa visitar todos
    vector<bool> visitado(numVertices, false);
    queue<int> fila;
    fila.push(0);
    visitado[0] = true;
    int totalVisitados = 1;

    while (!fila.empty()) {
        int vertice = fila.front();
        fila.pop();

        for (int vizinho : adjacenciasArvore[vertice]) {
            if (!visitado[vizinho]) {
                visitado[vizinho] = true;
                ++totalVisitados;
                fila.push(vizinho);
            }
        }
    }

    if (totalVisitados != numVertices) {
        return false;
    }

    // 4) Folhas = vértices com grau 1 na árvore
    for (int vertice = 0; vertice < numVertices; ++vertice) {
        if (adjacenciasArvore[vertice].size() == 1) {
            ++folhas;
        }
    }

    return true;
}