"""
Построение графиков для лабораторной работы №5
Stanford CS149 Assignment 1 — Program 1 (Mandelbrot).

Установка зависимости:
    pip install matplotlib

Запуск:
    python generate_graphs.py

Три PNG-графика сохраняются в папку graphs рядом со скриптом.
Данные внесены по результатам экспериментов, полученным в консоли.
"""

from pathlib import Path
import matplotlib.pyplot as plt

OUTPUT_DIR = Path(__file__).parent / "graphs"
OUTPUT_DIR.mkdir(exist_ok=True)

# View1, разрешение 1600x1200
threads = [2, 3, 4, 5, 6, 7, 8, 16]

blocks_time_ms = [
    156.934, 189.523, 128.686, 127.123,
    98.3618, 94.7561, 81.2266, 45.5293
]
cyclic_time_ms = [
    158.118, 110.23, 83.8749, 68.3655,
    57.6919, 52.5326, 47.0849, 41.643
]

blocks_speedup = [
    1.9708, 1.63196, 2.32125, 2.4305,
    3.07723, 3.29599, 3.71798, 6.79333
]
cyclic_speedup = [
    1.9561, 2.8059, 3.68756, 4.52412,
    5.36113, 5.88777, 6.56886, 7.42727
]


def plot_execution_time():
    """Время выполнения для Blocks и Cyclic."""
    plt.figure(figsize=(9, 5.5))
    plt.plot(threads, blocks_time_ms, marker="o", label="Blocks")
    plt.plot(threads, cyclic_time_ms, marker="o", label="Cyclic")
    plt.xlabel("Количество потоков")
    plt.ylabel("Время выполнения, мс")
    plt.title("Время выполнения от количества потоков (View1, 1600×1200)")
    plt.xticks(threads)
    plt.grid(True, alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(OUTPUT_DIR / "01_execution_time.png", dpi=180)
    plt.close()


def plot_speedup():
    """Ускорение для Blocks и Cyclic."""
    plt.figure(figsize=(9, 5.5))
    plt.plot(threads, blocks_speedup, marker="o", label="Blocks")
    plt.plot(threads, cyclic_speedup, marker="o", label="Cyclic")
    plt.xlabel("Количество потоков")
    plt.ylabel("Ускорение, раз")
    plt.title("Ускорение от количества потоков (View1, 1600×1200)")
    plt.xticks(threads)
    plt.grid(True, alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(OUTPUT_DIR / "02_speedup.png", dpi=180)
    plt.close()


def plot_problem_size():
    """Последовательное время выполнения для разных размеров изображения."""
    image_sizes = ["400×300", "800×600", "1200×900", "1600×1200"]
    serial_time_ms = [20.2042, 77.9466, 173.941, 309.294]

    plt.figure(figsize=(9, 5.5))
    plt.plot(image_sizes, serial_time_ms, marker="o")
    plt.xlabel("Размер изображения")
    plt.ylabel("Время выполнения, мс")
    plt.title("Зависимость последовательного времени от размера задачи (View1)")
    plt.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig(OUTPUT_DIR / "03_problem_size.png", dpi=180)
    plt.close()


def main():
    plot_execution_time()
    plot_speedup()
    plot_problem_size()
    print("Графики сохранены в папке:", OUTPUT_DIR)


if __name__ == "__main__":
    main()
