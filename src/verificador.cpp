#include "verificador.hpp"
#include <queue>
#include <vector>
using namespace std;

bool verificarArvore(const Grafo& grafo, const Arvore& arvore, int& folhas) {

    int numVertices = grafo.numVertices;
    folhas = 0;

    if ((int) arvore.size() != numVertices - 1) {
        return false;
    }

    vector<vector<int>> adjacenciasArvore(numVertices);

    for (const pair<int, int>& aresta : arvore) {
        int origem = aresta.first;
        int destino = aresta.second;

        if (origem < 0 || origem >= numVertices || destino < 0 || destino >= numVertices) {
            return false;
        }
        if (!grafo.arestaExiste(origem, destino)) {
            return false;
        }

        adjacenciasArvore[origem].push_back(destino);
        adjacenciasArvore[destino].push_back(origem);
    }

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

    for (int vertice = 0; vertice < numVertices; ++vertice) {
        if (adjacenciasArvore[vertice].size() == 1) {
            ++folhas;
        }
    }

    return true;
}