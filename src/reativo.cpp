#include "heuristicas.hpp"
#include <cmath>
#include <vector>
using namespace std;

// Expoente que amplifica a diferenca entre os alfas na atualizacao das probabilidades
static const double DELTA = 10.0;

static int contarFolhas(int numVertices, const Arvore& arvore) {

    vector<int> grauArvore(numVertices, 0);
    for (const auto& aresta : arvore) {
        ++grauArvore[aresta.first];
        ++grauArvore[aresta.second];
    }

    int folhas = 0;
    for (int grau : grauArvore) {
        if (grau == 1) {
            ++folhas;
        }
    }
    return folhas;
}

// Sorteia um indice com chance proporcional a probabilidades[i] (roleta)
static int sortearAlfa(const vector<double>& probabilidades, mt19937& gerador) {

    discrete_distribution<int> roleta(probabilidades.begin(), probabilidades.end());
    return roleta(gerador);
}

// q_i = (media_i / melhor)^DELTA, depois normaliza para somar 1.
// Problema de maximizacao: quanto maior a media do alfa, maior a chance dele.
static void atualizarProbabilidades(vector<double>& probabilidades, const vector<double>& somaFolhas, const vector<int>& usos, int melhorFolhas) {

    int numAlfas = probabilidades.size();
    vector<double> q(numAlfas);
    double somaQ = 0.0;

    for (int i = 0; i < numAlfas; ++i) {
        // Alfa ainda nao usado recebe q = 1 para continuar sendo explorado
        double media = usos[i] > 0 ? somaFolhas[i] / usos[i] : melhorFolhas;
        q[i] = melhorFolhas > 0 ? pow(media / melhorFolhas, DELTA) : 1.0;
        somaQ += q[i];
    }

    for (int i = 0; i < numAlfas; ++i) {
        probabilidades[i] = q[i] / somaQ;
    }
}

Arvore gulosoReativo(const Grafo& grafo, const vector<double>& alfas, int iteracoes, int tamanhoBloco, mt19937& gerador) {

    int numAlfas = alfas.size();
    vector<double> probabilidades(numAlfas, 1.0 / numAlfas);
    vector<double> somaFolhas(numAlfas, 0.0);
    vector<int> usos(numAlfas, 0);

    Arvore melhorArvore;
    int melhorFolhas = -1;

    for (int iteracao = 1; iteracao <= iteracoes; ++iteracao) {

        int i = sortearAlfa(probabilidades, gerador);

        // Uma unica construcao do guloso randomizado com o alfa sorteado
        Arvore arvore = gulosoRandomizado(grafo, alfas[i], 1, gerador);
        int folhas = contarFolhas(grafo.numVertices, arvore);

        somaFolhas[i] += folhas;
        ++usos[i];

        if (folhas > melhorFolhas) {
            melhorFolhas = folhas;
            melhorArvore = arvore;
        }

        // Fim de bloco: alfas com media melhor ganham mais chance
        if (iteracao % tamanhoBloco == 0) {
            atualizarProbabilidades(probabilidades, somaFolhas, usos, melhorFolhas);
        }
    }

    return melhorArvore;
}
