# Курс «Параллельное программирование»
**Студент:** Фуфаев Кирилл Андреевич
**Группа:** 6211-100503D
## Лабораторные работы

| ЛР | Тема | Дедлайн | Папка | Статус |
|:--:|------|:-------:|:-----:|--------|
| 1 | Последовательное умножение матриц | 05.10.2026 | `lab01/` | принята |
| 2 | OpenMP | 15.10.2026 | `lab02/` | принята |
| 3 | MPI | 10.11.2026 | `lab03/` | оценивается |
| 4 | CUDA | 02.12.2026 | `lab04/` | Не начата |
| 5 | Stanford CS149 assignment 1 | 15.12.2026 | `lab05/` | Не начата |

## Структура репозитория
```
lab1/
├── GenerateInput/
│ └── GenerateInput.cpp
├── MatrixMultiplication/
│ └── MatrixMult.cpp
├── Input.txt
├── MatrixMultiplication.slnx
├── Output.txt
├── README.md
└── Verify.py
```

```
lab2/
├── Benchmark/
│   └── Benchmark.cpp
├── GenerateInput/
│   └── GenerateInput.cpp
├── MatrixMultiplication/
│   ── MatrixMultiplication.cpp
├── graphs/
├──  Graphics.py
├── Verify.py
├── Input.txt
├── Output.txt
├── README.md
└── ️ lab2.slnx
```

```
lab3/
├── MatrixMult_MPI.cpp
├── GenerateInput.cpp
├── Verify.py
├── run_benchmark_srun
├── make_plots.py
├── results
│ ├── results.csv
│ └── out.txt
├── plots/ (4 графика)
│ ├── time_vs_N.png
│ ├── speedup_vs_P.png
│ ├── efficiency_vs_P.png
│ └── gflops_vs_P.png
└── README.md
```
