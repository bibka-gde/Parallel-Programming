import os
import pandas as pd
import matplotlib.pyplot as plt

os.makedirs("plots", exist_ok=True)
df = pd.read_csv("results/results.csv")
if df.empty:
    raise SystemExit("results.csv пуст. Сначала выполните эксперименты.")

# График 1: время GPU в зависимости от размера матрицы для каждой конфигурации.
plt.figure(figsize=(9, 5))
for (kernel, bx, by), part in df.groupby(["kernel", "block_x", "block_y"]):
    part = part.sort_values("N")
    plt.plot(part["N"], part["gpu_ms"], marker="o", label=f"{kernel}, {bx}x{by}")
plt.xlabel("Размер матрицы N")
plt.ylabel("Время на GPU, мс")
plt.title("Время CUDA-умножения от размера матрицы")
plt.grid(True); plt.legend(); plt.tight_layout(); plt.savefig("plots/time_vs_N.png", dpi=160); plt.close()

# График 2: ускорение относительно CPU-версии из ЛР №1.
plt.figure(figsize=(9, 5))
for (kernel, bx, by), part in df.groupby(["kernel", "block_x", "block_y"]):
    part = part.sort_values("N")
    plt.plot(part["N"], part["speedup"], marker="o", label=f"{kernel}, {bx}x{by}")
plt.axhline(1.0, linestyle="--", linewidth=1)
plt.xlabel("Размер матрицы N"); plt.ylabel("Ускорение CPU/GPU, раз")
plt.title("Ускорение CUDA относительно последовательной версии")
plt.grid(True); plt.legend(); plt.tight_layout(); plt.savefig("plots/speedup_vs_N.png", dpi=160); plt.close()

# График 3: производительность в GFLOP/s.
plt.figure(figsize=(9, 5))
for (kernel, bx, by), part in df.groupby(["kernel", "block_x", "block_y"]):
    part = part.sort_values("N")
    plt.plot(part["N"], part["gflops"], marker="o", label=f"{kernel}, {bx}x{by}")
plt.xlabel("Размер матрицы N"); plt.ylabel("Производительность, GFLOP/s")
plt.title("Производительность CUDA-конфигураций")
plt.grid(True); plt.legend(); plt.tight_layout(); plt.savefig("plots/gflops_vs_N.png", dpi=160); plt.close()
print("Графики сохранены в plots/.")
