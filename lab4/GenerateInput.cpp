#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Использование: GenerateInput.exe <N>\n"; return 1; }
    int n = std::atoi(argv[1]);
    if (n <= 0) { std::cerr << "N должно быть положительным числом\n"; return 1; }
    std::srand(42);
    std::ofstream out("Input.txt");
    if (!out) { std::cerr << "Не удалось создать Input.txt\n"; return 1; }
    out << n << '\n' << std::fixed << std::setprecision(6);
    for (int matrix = 0; matrix < 2; ++matrix)
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j)
                out << static_cast<double>(std::rand()) / RAND_MAX << (j + 1 == n ? '\n' : ' ');
        }
    std::cout << "Создан Input.txt для N=" << n << '\n';
}
