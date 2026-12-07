#include "saida.hpp"
#include <iostream>
#include <fstream>
#include <ctime>
using namespace std;

void imprimirArvore(const Arvore& arvore) {

    for (const auto& aresta : arvore) {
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

    // Se o arquivo ainda nao existe (ou esta vazio), escreve o cabecalho antes
    ifstream existente(caminhoCsv);
    bool precisaCabecalho = !existente.is_open() || existente.peek() == EOF;
    existente.close();

    ofstream arquivo(caminhoCsv, ios::app);   // ios::app escreve no final, sem apagar
    if (!arquivo.is_open()) {
        cout << "Erro ao abrir " << caminhoCsv << "\n";
        return;
    }

    if (precisaCabecalho) {
        arquivo << "data_hora,instancia,algoritmo,alfa,iteracoes,bloco,semente,folhas,tempo,valida\n";
    }

    // alfa vai entre aspas porque no reativo ele tem virgulas ("0.05,0.10,0.20")
    arquivo << dataHoraAtual() << "," << instancia << "," << algoritmo << ","
            << "\"" << alfa << "\"," << iteracoes << "," << bloco << ","
            << semente << "," << folhas << "," << tempo << "," << (valida ? 1 : 0) << "\n";
}