"""Roda todos os experimentos e gera os CSVs de resultados.

Para cada instancia:
  - guloso: 10 execucoes
  - randomizado: 10 execucoes para cada alfa (30 iteracoes cada)
  - reativo: 10 execucoes (300 iteracoes, blocos de 30)

Cada execucao usa uma semente diferente, passada por parametro ao programa,
entao qualquer linha do CSV pode ser repetida depois.

Saidas (pasta resultados/):
  experimentos.csv  uma linha por execucao
  resumo.csv        melhor, media e tempo medio por instancia e algoritmo

Uso:
  python3 scripts/experimentos.py [--exe ./max_folhas] [--filtro V00] [--rodadas 10]
"""

import argparse
import csv
import glob
import os
import random
import subprocess
import sys
from collections import defaultdict
from datetime import datetime
from statistics import mean

# Alfas usados no randomizado e passados como parametro para o reativo
ALFAS = [0.05, 0.10, 0.20]
ITERACOES_RANDOMIZADO = 30
ITERACOES_REATIVO = 300
TAMANHO_BLOCO = 30

PASTAS_INSTANCIAS = [
    "instancias/Existing_Instances",
    "instancias/New_Large_Scale_Instances",
    "instancias/Arasbaran_Real_Case",
]

CAMPOS_EXECUCAO = ["data_hora", "instancia", "algoritmo", "alfa", "iteracoes", "bloco",
                   "semente", "folhas", "tempo", "valida"]


def listar_instancias(filtro):
    instancias = []
    for pasta in PASTAS_INSTANCIAS:
        instancias += sorted(glob.glob(os.path.join(pasta, "*.txt")))
    return [i for i in instancias if filtro in os.path.basename(i)]


def configuracoes():
    """Lista (rotulo, algoritmo, alfa, iteracoes, bloco) de cada configuracao testada."""
    lista = [("guloso", "guloso", "", "", "")]
    for alfa in ALFAS:
        lista.append((f"randomizado_{alfa:.2f}", "randomizado", alfa, ITERACOES_RANDOMIZADO, ""))
    lista.append(("reativo", "reativo", "", ITERACOES_REATIVO, TAMANHO_BLOCO))
    return lista


def montar_comando(exe, instancia, algoritmo, alfa, iteracoes, bloco, semente):
    if algoritmo == "guloso":
        return [exe, instancia, "guloso"]
    if algoritmo == "randomizado":
        return [exe, instancia, "randomizado", str(alfa), str(iteracoes), str(semente)]
    alfas = ",".join(str(a) for a in ALFAS)
    return [exe, instancia, "reativo", alfas, str(iteracoes), str(bloco), str(semente)]


def ler_saida(texto):
    """Pega os campos 'Chave: valor' que o programa imprime."""
    campos = {}
    for linha in texto.splitlines():
        if ":" in linha and not linha.startswith("Arvore ("):
            chave, valor = linha.split(":", 1)
            campos[chave.strip()] = valor.strip()
    return campos


def executar(exe, instancia, algoritmo, alfa, iteracoes, bloco, semente):
    comando = montar_comando(exe, instancia, algoritmo, alfa, iteracoes, bloco, semente)
    processo = subprocess.run(comando, capture_output=True, text=True)
    if processo.returncode != 0:
        raise RuntimeError(f"Falha em {' '.join(comando)}:\n{processo.stdout}{processo.stderr}")

    campos = ler_saida(processo.stdout)
    return {
        "data_hora": datetime.now().strftime("%Y-%m-%d %H:%M:%S"),
        "instancia": os.path.splitext(os.path.basename(instancia))[0],
        "algoritmo": algoritmo,
        "alfa": alfa,
        "iteracoes": iteracoes,
        "bloco": bloco,
        "semente": campos.get("Semente", ""),
        "folhas": int(campos["Folhas"]),
        "tempo": float(campos["Tempo (s)"]),
        "valida": 1 if campos.get("Arvore valida") == "sim" else 0,
    }


def resumir(execucoes):
    grupos = defaultdict(list)
    for e in execucoes:
        grupos[(e["instancia"], e["rotulo"])].append(e)

    resumo = []
    for (instancia, rotulo), lista in grupos.items():
        validas = [e for e in lista if e["valida"] == 1]
        folhas = [e["folhas"] for e in validas]
        resumo.append({
            "instancia": instancia,
            "configuracao": rotulo,
            "execucoes": len(lista),
            "validas": len(validas),
            "melhor": max(folhas) if folhas else "",
            "media": round(mean(folhas), 4) if folhas else "",
            "tempo_medio": round(mean(e["tempo"] for e in lista), 6),
        })
    return resumo


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--exe", default="./max_folhas", help="executavel compilado")
    parser.add_argument("--filtro", default="", help="so instancias cujo nome contem este texto")
    parser.add_argument("--rodadas", type=int, default=10, help="execucoes por configuracao")
    parser.add_argument("--semente", type=int, default=None, help="semente do script (gera as sementes de cada execucao)")
    parser.add_argument("--saida", default="resultados")
    args = parser.parse_args()

    instancias = listar_instancias(args.filtro)
    if not instancias:
        sys.exit("Nenhuma instancia encontrada.")

    semente_script = args.semente if args.semente is not None else int(datetime.now().timestamp())
    print(f"Semente do script: {semente_script}")
    sorteio = random.Random(semente_script)

    os.makedirs(args.saida, exist_ok=True)
    caminho_execucoes = os.path.join(args.saida, "experimentos.csv")
    novo = not os.path.exists(caminho_execucoes)

    execucoes = []
    with open(caminho_execucoes, "a", newline="") as arquivo:
        escritor = csv.DictWriter(arquivo, fieldnames=CAMPOS_EXECUCAO)
        if novo:
            escritor.writeheader()

        for instancia in instancias:
            for rotulo, algoritmo, alfa, iteracoes, bloco in configuracoes():
                for _ in range(args.rodadas):
                    semente = sorteio.randrange(1, 2**31)
                    e = executar(args.exe, instancia, algoritmo, alfa, iteracoes, bloco, semente)
                    escritor.writerow(e)
                    arquivo.flush()
                    e["rotulo"] = rotulo
                    execucoes.append(e)
                    if e["valida"] != 1:
                        print(f"  ATENCAO: solucao invalida em {e['instancia']} {rotulo} semente {e['semente']}")
                melhor = max(x["folhas"] for x in execucoes if x["instancia"] == e["instancia"] and x["rotulo"] == rotulo)
                print(f"{e['instancia']:>22} {rotulo:>18}  melhor = {melhor}")

    caminho_resumo = os.path.join(args.saida, "resumo.csv")
    resumo = resumir(execucoes)
    with open(caminho_resumo, "w", newline="") as arquivo:
        escritor = csv.DictWriter(arquivo, fieldnames=list(resumo[0].keys()))
        escritor.writeheader()
        escritor.writerows(resumo)

    print(f"\nExecucoes em {caminho_execucoes}")
    print(f"Resumo em {caminho_resumo}")


if __name__ == "__main__":
    main()
