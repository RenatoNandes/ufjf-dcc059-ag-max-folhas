#ifndef SAIDA_HPP
#define SAIDA_HPP

#include <string>
#include "grafo.hpp"

void imprimirArvore(const Arvore& arvore);

void salvarResultado(const std::string& caminhoCsv, const std::string& instancia, const std::string& algoritmo, unsigned int semente, int folhas, double tempo, bool valida);

#endif