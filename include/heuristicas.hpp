#ifndef HEURISTICAS_HPP
#define HEURISTICAS_HPP

#include <random>
#include <vector>
#include "grafo.hpp"

struct Solucao {
    Arvore arvore;
    int folhas;
};

Solucao guloso(const Grafo& grafo);
Solucao gulosoRandomizado(const Grafo& grafo, double alfa, int iteracoes, std::mt19937& gerador);
Solucao gulosoReativo(const Grafo& grafo, const std::vector<double>& alfas, int iteracoes, int tamanhoBloco, std::mt19937& gerador);

#endif