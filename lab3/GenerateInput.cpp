
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <iomanip>
#include <ctime>

int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::cerr << "Использование: ./generate_input <N>\n";
        return 1;
    }

    int n = std::atoi(argv[1]);
    if (n <= 0) {
        std::cerr << "Ошибка: N должен быть положительным целым числом.\n";
        return 1;
    }

    std::srand(42);

    std::ofstream fout("Input.txt");
    if (!fout) {
        std::cerr << "Не удалось создать Input.txt\n";
        return 1;
    }

    fout << n << "\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fout << std::fixed << std::setprecision(6)
                 << static_cast<double>(std::rand()) / RAND_MAX;
            if (j < n - 1) fout << " ";
        }
        fout << "\n";
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fout << std::fixed << std::setprecision(6)
                 << static_cast<double>(std::rand()) / RAND_MAX;
            if (j < n - 1) fout << " ";
        }
        fout << "\n";
    }

    fout.close();
    std::cout << "[GenerateInput] Создан Input.txt для N=" << n << "\n";
    return 0;
}