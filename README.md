# Курс «Параллельное программирование»
**Студент:** Фуфаев Кирилл Андреевич
**Группа:** 6211-100503D
## Лабораторные работы

| ЛР | Тема | Дедлайн | Папка | Статус |
|:--:|------|:-------:|:-----:|--------|
| 1 | Последовательное умножение матриц | 05.10.2026 | `lab1/` | принята |
| 2 | OpenMP | 15.10.2026 | `lab2/` | принята |
| 3 | MPI | 10.11.2026 | `lab3/` | принята |
| 4 | CUDA | 02.12.2026 | `lab4/` | на проверке |
| 5 | Stanford CS149 assignment 1 | 15.12.2026 | `lab5/` | на проверке |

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
├── plots
│ ├── time_vs_N.png
│ ├── speedup_vs_P.png
│ ├── efficiency_vs_P.png
│ └── gflops_vs_P.png
└── README.md
```

```
lab4/
├── GenerateInput.cpp
├── GenerateInput.vcxproj
├── Lab4CUDA.sln
├── Lab4CUDA.slnx
├── MatrixMult_CUDA.cu
├── MatrixMult_CUDA.vcxproj
├── Verify.py
├── plot_results.py
├── run_experiments.ps1
├── README.md
├── results/
│   └── results.csv
└── plots/
    ├── time_vs_N.png
    ├── speedup_vs_N.png
    └── gflops_vs_N.png
```

```
lab5/
└── program1_mandelbrot/
    ├── Program1_Mandelbrot/
    │   ├── mandelbrot-view1-serial.ppm
    │   ├── mandelbrot-view2-serial.ppm
    │   ├── Program1_Mandelbrot.vcxproj.filters
    │   └── results.csv
    ├── 01_execution_time.png
    ├── 02_speedup.png
    ├── 03_problem_size.png
    ├── Program1_Mandelbrot.sln
    ├── Program1_Mandelbrot.slnx
    ├── Program1_Mandelbrot.vcxproj
    ├── main.cpp
    ├── mandelbrot.h
    ├── mandelbrotSerial.cpp
    ├── mandelbrotThread.cpp
    ├── README.md
    └── generate_graphs.py
```
