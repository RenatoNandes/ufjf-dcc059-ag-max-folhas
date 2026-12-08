#include "saida.hpp"
#include <iostream>
#include <fstream>
#include <ctime>
using namespace std;

void imprimirArvore(const Arvore& arvore) {

    for (const pair<int, int>& aresta : arvore) {
        cout << aresta.first + 1 << " " << aresta.second + 1 << "\n";
    }
}

string dataHoraAtual() {

    time_t agora = time(nullptr);
    char texto[20];
    strftime(texto, sizeof(texto), "%Y-%m-%d %H:%M:%S", localtime(&agora));
    return string(texto);
}

void salvarResultado(const string& caminhoCsv, const string& instancia, const string& algoritmo, const string& alfa, const string& iteracoes, const string& bloco, unsigned int semente, int folhas, double tempo, bool valida) {

    ifstream existente(caminhoCsv);
    bool precisaCabecalho = !existente.is_open() || existente.peek() == EOF;
    existente.close();

    ofstream arquivo(caminhoCsv, ios::app);
    if (!arquivo.is_open()) {
        cout << "Erro ao abrir " << caminhoCsv << "\n";
        return;
    }

    if (precisaCabecalho) {
        arquivo << "data_hora,instancia,algoritmo,alfa,iteracoes,bloco,semente,folhas,tempo,valida\n";
    }

    arquivo << dataHoraAtual() << "," << instancia << "," << algoritmo << ","
            << "\"" << alfa << "\"," << iteracoes << "," << bloco << ","
            << semente << "," << folhas << "," << tempo << "," << (valida ? 1 : 0) << "\n";
}