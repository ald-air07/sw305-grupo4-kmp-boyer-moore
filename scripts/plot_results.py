#!/usr/bin/env python3
"""Genera tablas y gráficos a partir de results/bench.csv.

Uso: python3 scripts/plot_results.py results/bench.csv results/
Requiere: pandas, matplotlib  (pip install -r scripts/requirements.txt)
"""
import sys
from pathlib import Path

import matplotlib.pyplot as plt
import pandas as pd


def main() -> None:
    csv = Path(sys.argv[1] if len(sys.argv) > 1 else "results/bench.csv")
    out = Path(sys.argv[2] if len(sys.argv) > 2 else "results")
    out.mkdir(parents=True, exist_ok=True)

    df = pd.read_csv(csv)
    agg = (
        df.groupby(["escenario", "algoritmo", "n", "m"])
        .agg(tiempo_ms=("tiempo_ns", lambda s: s.median() / 1e6),
             comparaciones=("comparaciones", "first"))
        .reset_index()
    )
    agg["comparaciones_por_n"] = agg["comparaciones"] / agg["n"]
    agg.to_csv(out / "resumen.csv", index=False)

    for metric, label, fname in [
        ("tiempo_ms", "Tiempo mediano (ms)", "tiempo_vs_m.png"),
        ("comparaciones_por_n", "Comparaciones / n", "comparaciones_vs_m.png"),
    ]:
        scenarios = sorted(agg["escenario"].unique())
        fig, axes = plt.subplots(1, len(scenarios), figsize=(4.5 * len(scenarios), 4), sharey=False)
        for ax, sc in zip(axes, scenarios):
            sub = agg[agg["escenario"] == sc]
            for algo, g in sub.groupby("algoritmo"):
                ax.plot(g["m"], g[metric], marker="o", label=algo)
            ax.set_xscale("log", base=2)
            ax.set_yscale("log")
            ax.set_title(sc)
            ax.set_xlabel("Longitud del patrón m")
            ax.grid(True, which="both", alpha=0.3)
        axes[0].set_ylabel(label)
        axes[-1].legend()
        fig.tight_layout()
        fig.savefig(out / fname, dpi=200)
        plt.close(fig)

    print(f"Gráficos y resumen escritos en {out}/")


if __name__ == "__main__":
    main()
