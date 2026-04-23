import sys
import os
import csv
from collections import defaultdict

import numpy as np
import matplotlib.pyplot as plt


MODELOS = {
    "O(1)":        lambda n: np.ones_like(n, dtype=float),
    "O(log n)":    lambda n: np.log2(np.clip(n, 2, None)),
    "O(n)":        lambda n: n.astype(float),
    "O(n log n)":  lambda n: n * np.log2(np.clip(n, 2, None)),
    "O(n^2)":      lambda n: n.astype(float) ** 2,
    "O(n^3)":      lambda n: n.astype(float) ** 3,
}


def ajustar(n, t, f):
    fn = f(n)
    denom = np.sum(fn * fn)
    if denom == 0:
        return 0.0, -np.inf
    a = np.sum(t * fn) / denom

    pred = a * fn
    ss_res = np.sum((t - pred) ** 2)
    ss_tot = np.sum((t - np.mean(t)) ** 2)
    if ss_tot == 0:
        r2 = 1.0 if ss_res == 0 else 0.0
    else:
        r2 = 1.0 - ss_res / ss_tot
    return a, r2


def melhor_modelo(n, t):
    resultados = []
    for nome, f in MODELOS.items():
        a, r2 = ajustar(n, t, f)
        resultados.append((nome, a, r2))
    resultados.sort(key=lambda x: x[2], reverse=True)
    return resultados


def carregar(caminho):
    bruto = defaultdict(list)
    with open(caminho, newline="") as f:
        leitor = csv.DictReader(f)
        for linha in leitor:
            alg = linha["algoritmo"]
            n = int(linha["n"])
            t = float(linha["tempo_ms"])
            bruto[alg].append((n, t))

    series = {}
    for alg, pares in bruto.items():
        pares.sort()
        ns = np.array([p[0] for p in pares])
        ts = np.array([p[1] for p in pares])
        series[alg] = (ns, ts)
    return series


def plotar(alg, n, t, ranking, pasta_saida):
    fig, ax = plt.subplots(figsize=(8, 5))
    ax.plot(n, t, "o-", color="black", label="medido", linewidth=2, markersize=6)

    cores = ["tab:red", "tab:blue", "tab:green"]
    usa_log_x = (n.max() / max(n.min(), 1)) > 1000
    if usa_log_x:
        n_denso = np.logspace(np.log10(n.min()), np.log10(n.max()), 200)
    else:
        n_denso = np.linspace(n.min(), n.max(), 200)

    for i, (nome, a, r2) in enumerate(ranking[:3]):
        f = MODELOS[nome]
        ax.plot(n_denso, a * f(n_denso),
                "--", color=cores[i],
                label=f"{nome}  (R^2={r2:.4f})")

    if usa_log_x:
        ax.set_xscale("log")
    ax.set_xlabel("tamanho da entrada (n)")
    ax.set_ylabel("tempo (ms)")
    ax.set_title(f"{alg} - melhor ajuste: {ranking[0][0]}")
    ax.legend()
    ax.grid(True, alpha=0.3)

    fig.tight_layout()
    caminho = os.path.join(pasta_saida, f"{alg}.png")
    fig.savefig(caminho, dpi=120)
    plt.close(fig)
    print(f"  grafico salvo em {caminho}")


def main():
    if len(sys.argv) < 2:
        csv_path = "dados/resultados.csv"
    else:
        csv_path = sys.argv[1]

    pasta_saida = "graficos"
    os.makedirs(pasta_saida, exist_ok=True)

    series = carregar(csv_path)

    print("=" * 60)
    print("ANALISE DE COMPLEXIDADE - melhor ajuste por algoritmo")
    print("=" * 60)

    for alg, (n, t) in series.items():
        ranking = melhor_modelo(n, t)
        print(f"\n>> {alg}")
        for nome, a, r2 in ranking:
            print(f"   {nome:<12}  a = {a: .6e}   R^2 = {r2:.4f}")
        print(f"   --> melhor ajuste: {ranking[0][0]}")
        plotar(alg, n, t, ranking, pasta_saida)

    print("\nok.")


if __name__ == "__main__":
    main()
