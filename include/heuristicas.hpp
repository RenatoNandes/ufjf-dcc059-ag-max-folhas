#ifndef HEURISTICAS_HPP
#define HEURISTICAS_HPP

#include <random>
#include <vector>
#include "grafo.hpp"

Arvore guloso(const Grafo& grafo);
Arvore gulosoRandomizado(const Grafo& grafo, double alfa, int iteracoes, std::mt19937& gerador);
Arvore gulosoReativo(const Grafo& grafo, const std::vector<double>& alfas, int iteracoes, int tamanhoBloco, std::mt19937& gerador);

#endif