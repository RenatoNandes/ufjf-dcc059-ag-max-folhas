"""Preenche a planilha de desvio percentual com os resultados do resumo.csv.

A planilha original foi feita para minimizacao (best = MIN e desvio = (z - best)/best).
O Tema A e de maximizacao, entao aqui as formulas sao trocadas por:
  best   = MAX(Literatura, algoritmos)   -> melhor solucao conhecida
  desvio = (best - z) / best             -> positivo = pior que a referencia

Gera, para cada grupo de ate 30 instancias (limite de linhas da planilha):
  resultados/planilha_melhor[_parteN].xlsx   Tabela 2 (melhor das 10 execucoes)
  resultados/planilha_media[_parteN].xlsx    Tabela 3 (media das 10 execucoes)
E tambem:
  resultados/tabela_tempo.tex                linhas LaTeX do tempo medio

Uso:
  python3 scripts/planilha.py [--modelo contexto/TabelaDesvioPercentual_Trabalho2.xlsx]
"""

import argparse
import csv
import os
import sys
from collections import defaultdict

try:
    import openpyxl
except ImportError:
    sys.exit("Instale o openpyxl: pip install openpyxl")

from experimentos import ALFAS

LINHA_INICIAL = 6
MAX_LINHAS = 30
COLUNAS = ["guloso"] + [f"randomizado_{a:.2f}" for a in ALFAS] + ["reativo"]
LETRAS = ["E", "F", "G", "H", "I"]


def virgula(valor):
    return f"{valor:g}".replace(".", ",")


def ler_resumo(caminho):
    dados = defaultdict(dict)
    ordem = []
    with open(caminho, newline="") as arquivo:
        for linha in csv.DictReader(arquivo):
            if linha["instancia"] not in dados:
                ordem.append(linha["instancia"])
            dados[linha["instancia"]][linha["configuracao"]] = linha
    return ordem, dados


def ler_literatura(caminho):
    if not os.path.exists(caminho):
        print(f"Aviso: {caminho} nao existe, a coluna Literatura fica vazia.")
        return {}
    with open(caminho, newline="") as arquivo:
        return {l["instancia"]: float(l["max"]) for l in csv.DictReader(arquivo) if l.get("max", "").strip()}


def ajustar_formulas(wb):
    """Troca as formulas de minimizacao pelas de maximizacao."""
    resultados = wb["ResultadosObtidos"]
    desvio = wb["DesvioPercentual"]
    for r in range(LINHA_INICIAL, LINHA_INICIAL + MAX_LINHAS):
        # best = valor da literatura; sem literatura (Arasbaran), o melhor entre os algoritmos
        resultados[f"C{r}"] = f"=IF(ISBLANK(D{r}),MAX(E{r}:I{r}),D{r})"
        # desvio ja em pontos percentuais (x100), porque a aba Desvio_Latex so formata o numero e escreve "\\%" depois
        desvio[f"D{r}"] = f'=IF(ISBLANK(ResultadosObtidos!D{r}),"-",($C{r}-ResultadosObtidos!D{r})/$C{r}*100)'
        desvio[f"D{r}"].number_format = "0.00"
        for letra in LETRAS:
            desvio[f"{letra}{r}"] = f"=($C{r}-ResultadosObtidos!{letra}{r})/$C{r}*100"
            desvio[f"{letra}{r}"].number_format = "0.00"

    rotulo_reativo = "Reativo\n{" + "; ".join(virgula(a) for a in ALFAS) + "}"
    for aba in (resultados, desvio):
        for letra, alfa in zip(["F", "G", "H"], ALFAS):
            aba[f"{letra}5"] = f"alfa = {virgula(alfa)}"
        aba["I4"] = rotulo_reativo
    for letra, alfa in zip(["P", "Q", "R"], ALFAS):
        desvio[f"{letra}5"] = f"alfa = {virgula(alfa)}"
    desvio["S4"] = rotulo_reativo
    desvio["K2"] = None  # texto de exemplo da planilha original


def preencher(modelo, instancias, dados, literatura, campo, destino):
    wb = openpyxl.load_workbook(modelo)
    ajustar_formulas(wb)
    aba = wb["ResultadosObtidos"]

    for i in range(MAX_LINHAS):
        r = LINHA_INICIAL + i
        for letra in ["B", "D"] + LETRAS:
            aba[f"{letra}{r}"] = None
        if i >= len(instancias):
            continue
        nome = instancias[i]
        aba[f"B{r}"] = nome
        aba[f"D{r}"] = literatura.get(nome)
        for letra, configuracao in zip(LETRAS, COLUNAS):
            linha = dados[nome].get(configuracao)
            if linha and linha[campo] != "":
                aba[f"{letra}{r}"] = float(linha[campo])

    wb.save(destino)
    print(f"Planilha salva em {destino}")


def salvar_tempos(instancias, dados, destino):
    with open(destino, "w") as arquivo:
        for nome in instancias:
            tempos = []
            for configuracao in COLUNAS:
                linha = dados[nome].get(configuracao)
                tempos.append(f"{float(linha['tempo_medio']):.6f}".replace(".", ",") if linha else "-")
            nome_tex = nome.replace("_", "\\_")
            arquivo.write(f"{nome_tex} & " + " & ".join(tempos) + " \\\\\n")
    print(f"Tempos medios em {destino}")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--modelo", default="contexto/TabelaDesvioPercentual_Trabalho2.xlsx")
    parser.add_argument("--resumo", default="resultados/resumo.csv")
    parser.add_argument("--literatura", default="resultados/literatura.csv")
    parser.add_argument("--saida", default="resultados")
    args = parser.parse_args()

    ordem, dados = ler_resumo(args.resumo)
    literatura = ler_literatura(args.literatura)

    partes = [ordem[i:i + MAX_LINHAS] for i in range(0, len(ordem), MAX_LINHAS)]
    for n, parte in enumerate(partes, start=1):
        sufixo = f"_parte{n}" if len(partes) > 1 else ""
        preencher(args.modelo, parte, dados, literatura, "melhor", os.path.join(args.saida, f"planilha_melhor{sufixo}.xlsx"))
        preencher(args.modelo, parte, dados, literatura, "media", os.path.join(args.saida, f"planilha_media{sufixo}.xlsx"))

    salvar_tempos(ordem, dados, os.path.join(args.saida, "tabela_tempo.tex"))


if __name__ == "__main__":
    main()
