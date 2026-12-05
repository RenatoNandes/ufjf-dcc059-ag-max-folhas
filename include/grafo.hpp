#ifndef GRAFO_HPP
#define GRAFO_HPP

#include <vector>
#include <string>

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

Grafo lerInstancia(const std::string& caminho);

#endif // !GRAFO_HPP