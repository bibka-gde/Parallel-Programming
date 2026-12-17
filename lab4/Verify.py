import glob
import os
import re
import sys
import numpy as np

INPUT = "Input.txt"
TOLERANCE = 1e-3

def load_input(path):
    with open(path, encoding="utf-8") as f:
        n = int(f.readline())
        values = np.fromstring(f.read(), sep=" ", dtype=np.float64)
    expected = 2 * n * n
    if values.size != expected:
        raise ValueError(f"В {path} ожидалось {expected} элементов, найдено {values.size}")
    return n, values[:n*n].reshape(n, n), values[n*n:].reshape(n, n)

def load_output(path, n):
    with open(path, encoding="utf-8") as f:
        out_n = int(f.readline())
        if out_n != n:
            raise ValueError(f"Размер в {path} не совпадает с Input.txt")
        values = np.fromstring(f.read(), sep=" ", dtype=np.float64)
    if values.size != n*n:
        raise ValueError(f"В {path} неверное число элементов: {values.size}")
    return values.reshape(n, n)

n, A, B = load_input(INPUT)
print(f"Проверка матриц {n}x{n}; эталон вычисляется NumPy...")
reference = A @ B
files = sorted(glob.glob(f"results/output_N{n}_*.txt"))
if not files:
    print("Не найдены результаты. Сначала запустите MatrixMult_CUDA.exe.")
    sys.exit(2)
failed = False
for path in files:
    result = load_output(path, n)
    diff = float(np.max(np.abs(reference - result)))
    ok = diff < TOLERANCE
    print(f"{'OK' if ok else 'ОШИБКА'}: {os.path.basename(path)} | max error = {diff:.3e}")
    failed |= not ok
if failed:
    sys.exit(1)
print(f"Все {len(files)} конфигураций прошли проверку (допуск {TOLERANCE:g}).")
