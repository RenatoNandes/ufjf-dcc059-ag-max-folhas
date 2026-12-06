#ifndef GRAFO_HPP
#define GRAFO_HPP

#include <vector>
#include <string>
#include <utility>

class Grafo {
public:
    int numVertices;

    Grafo(int numVertices);
    void addAresta(int origem, int destino);
    const std::vector<int>& getVizinhos(int vertice) const;
    int grau(int vertice) const;
    bool arestaExiste(int origem, int destino) const;

private:
    std::vector<std::vector<int>> adjacencias;
};

using Arvore = std::vector<std::pair<int, int>>;

Grafo lerInstancia(const std::string& caminho);

#endif // !GRAFO_HPP