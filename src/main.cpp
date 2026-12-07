#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <chrono>
#include <sstream>
#include <stdexcept>
#include "grafo.hpp"
#include "verificador.hpp"
#include "heuristicas.hpp"
#include "saida.hpp"
using namespace std;

// Converte "0.05,0.10,0.20" em {0.05, 0.10, 0.20}
vector<double> lerAlfas(const string& texto) {

    vector<double> alfas;
    stringstream campos(texto);
    string alfa;
    while (getline(campos, alfa, ',')) {
        alfas.push_back(stod(alfa));
    }
    return alfas;
}

int main(int argc, char* argv[]) {

    if (argc < 3) {
        cout << "Uso: " << argv[0] << " <instancia> <guloso|randomizado|reativo> [parametros]\n";
        return 1;
    }

    string caminho = argv[1];
    string algoritmo = argv[2];

    if (algoritmo != "guloso" && algoritmo != "randomizado" && algoritmo != "reativo") {
        cout << "Algoritmo desconhecido: " << algoritmo << "\n";
        return 1;
    }
    if (algoritmo == "randomizado" && argc < 5) {
        cout << "Uso: " << argv[0] << " <instancia> randomizado <alfa> <iteracoes> [semente]\n";
        return 1;
    }
    if (algoritmo == "reativo" && argc < 6) {
        cout << "Uso: " << argv[0] << " <instancia> reativo <alfa1,alfa2,...> <iteracoes> <bloco> [semente]\n";
        return 1;
    }

    // Parametros dos algoritmos; os textos vao para o CSV (vazios no guloso)
    double alfa = 0.0;
    vector<double> alfas;
    int iteracoes = 0;
    int tamanhoBloco = 0;
    string textoAlfa = "";
    string textoIteracoes = "";
    string textoBloco = "";

    unsigned int semente = chrono::system_clock::now().time_since_epoch().count();
    // randomizado: semente em argv[5]; reativo: semente em argv[6] (depois dos alfas)
    int posicaoSemente = (algoritmo == "reativo") ? 6 : 5;

    try {
        if (algoritmo == "randomizado") {
            alfa = stod(argv[3]);
            alfas.push_back(alfa);   // so para a validacao de alfa logo abaixo
            iteracoes = stoi(argv[4]);
            textoAlfa = argv[3];
            textoIteracoes = argv[4];
        } else if (algoritmo == "reativo") {
            alfas = lerAlfas(argv[3]);
            iteracoes = stoi(argv[4]);
            tamanhoBloco = stoi(argv[5]);
            textoAlfa = argv[3];
            textoIteracoes = argv[4];
            textoBloco = argv[5];
        }
        if (algoritmo != "guloso" && argc > posicaoSemente) {
            semente = stoul(argv[posicaoSemente]);
        }
    } catch (const exception&) {
        cout << "Parametro invalido: use numeros (ex.: 0.1 30 ou 0.05,0.10,0.20 300 30)\n";
        return 1;
    }

    if (algoritmo != "guloso" && iteracoes < 1) {
        cout << "O numero de iteracoes precisa ser pelo menos 1\n";
        return 1;
    }
    if (algoritmo == "reativo" && tamanhoBloco < 1) {
        cout << "O tamanho do bloco precisa ser pelo menos 1\n";
        return 1;
    }
    if (algoritmo != "guloso" && alfas.empty()) {
        cout << "Informe pelo menos um alfa\n";
        return 1;
    }
    for (double valorAlfa : alfas) {
        if (valorAlfa < 0.0 || valorAlfa > 1.0) {
            cout << "Todo alfa precisa estar entre 0 e 1\n";
            return 1;
        }
    }

    Grafo grafo(0);
    try {
        grafo = lerInstancia(caminho);
    } catch (const exception& erro) {
        cout << erro.what() << "\n";
        return 1;
    }

    mt19937 gerador(semente);

    Solucao solucao;
    auto inicio = chrono::steady_clock::now();

    if (algoritmo == "guloso") {
        solucao = guloso(grafo);
    } else if (algoritmo == "randomizado") {
        solucao = gulosoRandomizado(grafo, alfa, iteracoes, gerador);
    } else {
        solucao = gulosoReativo(grafo, alfas, iteracoes, tamanhoBloco, gerador);
    }

    auto fim = chrono::steady_clock::now();
    double tempo = chrono::duration<double>(fim - inicio).count();

    // O verificador recalcula as folhas sem usar nada da heuristica
    int folhas;
    bool arvoreValida = verificarArvore(grafo, solucao.arvore, folhas);
    bool valorConfere = (folhas == solucao.folhas);
    bool valida = arvoreValida && valorConfere;

    cout << "Instancia: " << caminho << "\n";
    cout << "Algoritmo: " << algoritmo << "\n";
    cout << "Semente: " << semente << "\n";
    cout << "Folhas: " << folhas << "\n";
    cout << "Folhas reportadas pela heuristica: " << solucao.folhas << "\n";
    cout << "Valor confere: " << (valorConfere ? "sim" : "nao") << "\n";
    cout << "Tempo (s): " << tempo << "\n";
    cout << "Arvore valida: " << (valida ? "sim" : "nao") << "\n";

    cout << "Arvore (cole em csacademy.com/app/graph_editor):\n";
    imprimirArvore(solucao.arvore);

    salvarResultado("resultados/resultados.csv", caminho, algoritmo, textoAlfa, textoIteracoes, textoBloco, semente, folhas, tempo, valida);
    
    return 0;
}