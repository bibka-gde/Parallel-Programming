#!/usr/bin/env python3
"""make_plots.py — парсит results/out.txt, строит графики, CSV и markdown-таблицы для отчёта lab3."""
import csv
from pathlib import Path
from typing import Dict, List, Tuple

import matplotlib.pyplot as plt

BASE = Path(__file__).resolve().parent
OUT_TXT = BASE / "results" / "out.txt"
PLOTS_DIR = BASE / "plots"
CSV_PATH = BASE / "results" / "results.csv"


def parse_results(path: Path) -> List[Tuple[int, int, float, float]]:
    """Извлекает строки вида: N P time speedup."""
    rows: List[Tuple[int, int, float, float]] = []
    for line in path.read_text(encoding="utf-8").splitlines():
        parts = line.split()
        if len(parts) != 4:
            continue
        try:
            n, p = int(parts[0]), int(parts[1])
            t, s = float(parts[2]), float(parts[3])
        except ValueError:
            continue
        rows.append((n, p, t, s))
    return rows


def save_plot(fig: plt.Figure, name: str) -> None:
    fig.tight_layout()
    fig.savefig(PLOTS_DIR / name, dpi=150)
    plt.close(fig)


def main() -> None:
    rows = parse_results(OUT_TXT)
    if not rows:
        raise SystemExit("В out.txt не найдено строк результатов")
    data: Dict[Tuple[int, int], Tuple[float, float]] = {(n, p): (t, s) for n, p, t, s in rows}
    sizes: List[int] = sorted({r[0] for r in rows})
    procs: List[int] = sorted({r[1] for r in rows})
    PLOTS_DIR.mkdir(exist_ok=True)
    CSV_PATH.parent.mkdir(exist_ok=True)

    with CSV_PATH.open("w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["N", "P", "time_s", "speedup", "efficiency_pct", "gflops"])
        for n, p, t, s in rows:
            w.writerow([n, p, f"{t:.9f}", f"{s:.6f}",
                        f"{100.0 * s / p:.2f}", f"{2.0 * n**3 / t / 1e9:.4f}"])

    # 1) Время вычислений от N (log-log), кривые по P
    fig, ax = plt.subplots(figsize=(8, 5))
    for p in procs:
        ax.loglog(sizes, [data[(n, p)][0] for n in sizes], marker="o", label=f"P={p}")
    ax.set_xticks(sizes); ax.set_xticklabels([str(n) for n in sizes])
    ax.set_xlabel("Размер матрицы N"); ax.set_ylabel("Время вычислений, с")
    ax.set_title("Время вычислительной фазы vs N"); ax.grid(True, which="both", alpha=0.3); ax.legend()
    save_plot(fig, "time_vs_N.png")

    # 2) Ускорение от P, кривые по N + идеал
    fig, ax = plt.subplots(figsize=(8, 5))
    for n in sizes:
        ax.plot(procs, [data[(n, p)][1] for p in procs], marker="o", label=f"N={n}")
    ax.plot(procs, procs, "k--", alpha=0.5, label="Идеал S=P")
    ax.set_xlabel("Число процессов P"); ax.set_ylabel("Ускорение S")
    ax.set_title("Ускорение vs P"); ax.grid(alpha=0.3); ax.legend()
    save_plot(fig, "speedup_vs_P.png")

    # 3) Эффективность от P
    fig, ax = plt.subplots(figsize=(8, 5))
    for n in sizes:
        ax.plot(procs, [100.0 * data[(n, p)][1] / p for p in procs], marker="o", label=f"N={n}")
    ax.axhline(100, color="k", linestyle="--", alpha=0.5)
    ax.set_ylim(0, 110); ax.set_xlabel("Число процессов P"); ax.set_ylabel("Эффективность, %")
    ax.set_title("Эффективность vs P"); ax.grid(alpha=0.3); ax.legend()
    save_plot(fig, "efficiency_vs_P.png")

    # 4) Производительность GFLOPS от P
    fig, ax = plt.subplots(figsize=(8, 5))
    for n in sizes:
        ax.plot(procs, [2.0 * n**3 / data[(n, p)][0] / 1e9 for p in procs], marker="o", label=f"N={n}")
    ax.set_xlabel("Число процессов P"); ax.set_ylabel("Производительность, GFLOPS")
    ax.set_title("Производительность (2N³/T) vs P"); ax.grid(alpha=0.3); ax.legend()
    save_plot(fig, "gflops_vs_P.png")

    # Markdown-таблицы для README
    def md(title: str, fmt: str, val) -> None:
        print(f"\n**{title}**\n")
        print("| N | " + " | ".join(f"P={p}" for p in procs) + " |")
        print("|---|" + "---|" * len(procs))
        for n in sizes:
            print(f"| {n} | " + " | ".join(format(val(n, p), fmt) for p in procs) + " |")

    md("Время, с", ".6f", lambda n, p: data[(n, p)][0])
    md("Ускорение S", ".2f", lambda n, p: data[(n, p)][1])
    md("Эффективность, %", ".1f", lambda n, p: 100.0 * data[(n, p)][1] / p)
    md("GFLOPS", ".2f", lambda n, p: 2.0 * n**3 / data[(n, p)][0] / 1e9)
    print(f"\nГотово: {CSV_PATH} и 4 графика в {PLOTS_DIR}")


if __name__ == "__main__":
    main()
