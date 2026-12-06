#include "saida.hpp"
#include <iostream>
#include <fstream>
using namespace std;

void imprimirArvore(const Arvore& arvore) {

    for (const auto& aresta : arvore) {
        cout << aresta.first + 1 << " " << aresta.second + 1 << "\n";
    }
}

void salvarResultado(const string& caminhoCsv, const string& instancia, const string& algoritmo, unsigned int semente, int folhas, double tempo, bool valida) {

    ofstream arquivo(caminhoCsv, ios::app);   // ios::app escreve no final, sem apagar
    if (!arquivo.is_open()) {
        cout << "Erro ao abrir " << caminhoCsv << "\n";
        return;
    }

    arquivo << instancia << "," << algoritmo << "," << semente << ","
            << folhas << "," << tempo << "," << (valida ? 1 : 0) << "\n";
}