# Árvore geradora com máximo de folhas

Trabalho 2 de DCC059 - Teoria dos Grafos (UFJF).

Grupo: Renato Nandes, Bernardo Grijó e Lucas Dahbar.

Dado um grafo conexo e não ponderado, o objetivo é encontrar uma árvore geradora com o maior número possível de folhas. O problema é NP-difícil, então usamos três heurísticas:

- guloso
- guloso randomizado (parâmetros: alfa e número de iterações)
- guloso randomizado reativo (parâmetros: lista de alfas, número de iterações e tamanho do bloco)

Toda solução passa por um verificador independente, que confere se é uma árvore geradora do grafo e recalcula o número de folhas.

As instruções de compilação e execução estão em [COMO_EXECUTAR.txt](COMO_EXECUTAR.txt).

## Estrutura

- `include/` e `src/`: código em C++ (grafo, heurísticas, verificador e saída)
- `instancias/`: instâncias da literatura (Hosseinmardi e Farvaresh) e `pequenas/`, criadas pelo grupo com ótimo calculado à mão
- `scripts/`: scripts em Python que rodam os experimentos e preenchem a planilha de desvio
- `resultados/`: valores de referência da literatura e resultados dos experimentos