#include "heuristicas.hpp"
#include <algorithm>
using namespace std;

namespace {

int contarFolhas(const Grafo& grafo, const Arvore& arvore) {

    vector<int> grauNaArvore(grafo.numVertices, 0);
    for (const pair<int, int>& aresta : arvore) {
        ++grauNaArvore[aresta.first];
        ++grauNaArvore[aresta.second];
    }
    int folhas = 0;
    for (int v = 0; v < grafo.numVertices; ++v) {
        if (grauNaArvore[v] == 1) {
            ++folhas;
        }
    }
    return folhas;
}

Arvore construir(const Grafo& grafo, double alfa, mt19937* gerador) {

    const int n = grafo.numVertices;
    Arvore arvore;
    if (n <= 0) {
        return arvore;
    }
    arvore.reserve(n - 1);

    vector<char> naArvore(n, 0);
    vector<int> ganho(n);
    for (int v = 0; v < n; ++v) {
        ganho[v] = grafo.grau(v);
    }

    auto inserir = [&](int u) {
        naArvore[u] = 1;
        for (int w : grafo.getVizinhos(u)) {
            --ganho[w];
        }
    };

    int qtdNaArvore = 0;
    bool primeiroPasso = true;

    while (qtdNaArvore < n) {
        vector<int> candidatos;
        int ganhoMax = -1;
        int ganhoMin = n + 1;
        for (int v = 0; v < n; ++v) {
            bool candidato = primeiroPasso || (naArvore[v] && ganho[v] > 0);
            if (!candidato) {
                continue;
            }
            candidatos.push_back(v);
            ganhoMax = max(ganhoMax, ganho[v]);
            ganhoMin = min(ganhoMin, ganho[v]);
        }
        if (candidatos.empty()) {
            break;
        }

        int escolhido = -1;
        if (gerador == nullptr || alfa <= 0.0) {
            for (int v : candidatos) {
                if (ganho[v] == ganhoMax) {
                    escolhido = v;
                    break;
                }
            }
        } else {
            double limite = ganhoMax - alfa * (ganhoMax - ganhoMin);
            vector<int> lrc;
            for (int v : candidatos) {
                if (ganho[v] >= limite) {
                    lrc.push_back(v);
                }
            }
            uniform_int_distribution<int> sorteio(0, (int) lrc.size() - 1);
            escolhido = lrc[sorteio(*gerador)];
        }

        if (primeiroPasso) {
            inserir(escolhido);
            ++qtdNaArvore;
            primeiroPasso = false;
        }
        for (int w : grafo.getVizinhos(escolhido)) {
            if (!naArvore[w]) {
                arvore.push_back({escolhido, w});
                inserir(w);
                ++qtdNaArvore;
            }
        }
    }
    return arvore;
}

}

Solucao guloso(const Grafo& grafo) {

    Solucao solucao;
    solucao.arvore = construir(grafo, 0.0, nullptr);
    solucao.folhas = contarFolhas(grafo, solucao.arvore);
    return solucao;
}

Solucao gulosoRandomizado(const Grafo& grafo, double alfa, int iteracoes, mt19937& gerador) {

    Solucao melhor;
    melhor.arvore = construir(grafo, alfa, &gerador);
    melhor.folhas = contarFolhas(grafo, melhor.arvore);
    for (int i = 1; i < iteracoes; ++i) {
        Solucao atual;
        atual.arvore = construir(grafo, alfa, &gerador);
        atual.folhas = contarFolhas(grafo, atual.arvore);
        if (atual.folhas > melhor.folhas) {
            melhor = move(atual);
        }
    }
    return melhor;
}