#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <chrono>
#include "grafo.hpp"
#include "verificador.hpp"
#include "heuristicas.hpp"
#include "saida.hpp"
using namespace std;

int main(int argc, char* argv[]) {

    if (argc < 3) {
        cout << "Uso: " << argv[0] << " <instancia> <guloso|randomizado|reativo> [parametros]\n";
        return 1;
    }

    string caminho = argv[1];
    string algoritmo = argv[2];
    Grafo grafo = lerInstancia(caminho);

    unsigned int semente = chrono::system_clock::now().time_since_epoch().count();
    if (algoritmo != "guloso" && argc >= 6) {
        semente = stoul(argv[5]);
    }
    mt19937 gerador(semente);

    Solucao solucao;
    auto inicio = chrono::steady_clock::now();

    if (algoritmo == "guloso") {
        solucao = guloso(grafo);
    } else if (algoritmo == "randomizado") {
        double alfa = stod(argv[3]);
        int iteracoes = stoi(argv[4]);
        solucao = gulosoRandomizado(grafo, alfa, iteracoes, gerador);
    } else if (algoritmo == "reativo") {
        vector<double> alfas = {0.05, 0.10, 0.20};
        int iteracoes = stoi(argv[3]);
        int tamanhoBloco = stoi(argv[4]);
        solucao = gulosoReativo(grafo, alfas, iteracoes, tamanhoBloco, gerador);
    } else {
        cout << "Algoritmo desconhecido: " << algoritmo << "\n";
        return 1;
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

    salvarResultado("resultados/resultados.csv", caminho, algoritmo, semente, folhas, tempo, valida);
    
    return 0;
}