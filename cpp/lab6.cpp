#include <algorithm>
#include <array>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <set>
#include <string>
#include <tuple>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

using Student = std::tuple<std::string, int, double>;

std::vector<int> unique_in_order(const std::vector<int>& values) {
    std::set<int> seen;
    std::vector<int> result;
    for (int value : values) {
        if (seen.insert(value).second) {
            result.push_back(value);
        }
    }
    return result;
}

void print_list(const std::vector<int>& values) {
    std::cout << '[';
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << values[i];
    }
    std::cout << ']';
}

void task1(int n, unsigned int seed) {
    if (n <= 0) {
        std::cerr << "Ошибка: N должно быть положительным числом.\n";
        return;
    }
    std::mt19937 generator(seed);
    std::uniform_int_distribution<int> distribution(1, 100);
    std::vector<int> numbers(static_cast<std::size_t>(n));
    for (int& value : numbers) {
        value = distribution(generator);
    }

    int total = 0;
    for (int value : numbers) {
        total += value;
    }
    std::vector<int> sorted = numbers;
    std::sort(sorted.begin(), sorted.end());

    std::cout << "Исходный список: ";
    print_list(numbers);
    std::cout << "\nСумма: " << total << "\n";
    std::cout << "Среднее: " << std::fixed << std::setprecision(2)
              << static_cast<double>(total) / n << "\n";
    std::cout << "Минимум: " << *std::min_element(numbers.begin(), numbers.end()) << "\n";
    std::cout << "Максимум: " << *std::max_element(numbers.begin(), numbers.end()) << "\n";
    std::cout << "Отсортированный список: ";
    print_list(sorted);
    std::cout << "\nБез дубликатов: ";
    print_list(unique_in_order(numbers));
    std::cout << '\n';
}

void task2() {
    const std::vector<int> numbers = {1, 2, 3, 2, 4, 5, 1, 6, 3, 7};
    std::map<int, int> counts;
    for (int value : numbers) {
        ++counts[value];
    }
    std::vector<int> duplicates;
    for (int value : unique_in_order(numbers)) {
        if (counts[value] > 1) {
            duplicates.push_back(value);
        }
    }
    std::cout << "Исходный список: ";
    print_list(numbers);
    std::cout << "\nДубликаты: ";
    print_list(duplicates);
    std::cout << '\n';
}

using Matrix = std::vector<std::vector<int>>;

Matrix transpose(const Matrix& matrix) {
    if (matrix.empty() || matrix.front().empty()) {
        return {};
    }
    const std::size_t columns = matrix.front().size();
    for (const auto& row : matrix) {
        if (row.size() != columns) {
            return {};
        }
    }
    Matrix result(columns, std::vector<int>(matrix.size()));
    for (std::size_t row = 0; row < matrix.size(); ++row) {
        for (std::size_t column = 0; column < columns; ++column) {
            result[column][row] = matrix[row][column];
        }
    }
    return result;
}

void print_matrix(const Matrix& matrix) {
    for (const auto& row : matrix) {
        for (int value : row) {
            std::cout << std::setw(3) << value;
        }
        std::cout << '\n';
    }
}

void task3() {
    const Matrix matrix = {{1, 2, 3}, {4, 5, 6}};
    const Matrix result = transpose(matrix);
    std::cout << "Исходная матрица:\n";
    print_matrix(matrix);
    std::cout << "Транспонированная матрица:\n";
    print_matrix(result);
}

void task4() {
    const std::vector<Student> students = {
        {"Иван", 25, 4.5}, {"Мария", 22, 4.8}, {"Пётр", 30, 4.2}, {"Анна", 20, 4.9}};
    const auto oldest = std::max_element(
        students.begin(), students.end(), [](const Student& left, const Student& right) {
            return std::get<1>(left) < std::get<1>(right);
        });
    const auto best = std::max_element(
        students.begin(), students.end(), [](const Student& left, const Student& right) {
            return std::get<2>(left) < std::get<2>(right);
        });
    int total_age = 0;
    for (const Student& student : students) {
        total_age += std::get<1>(student);
    }
    const double average_age = static_cast<double>(total_age) / students.size();
    std::cout << "Самый старший: " << std::get<0>(*oldest) << ", " << std::get<1>(*oldest)
              << " лет\n";
    std::cout << "Наибольший средний балл: " << std::get<0>(*best) << ", " << std::fixed
              << std::setprecision(1) << std::get<2>(*best) << "\n";
    std::cout << "Средний возраст: " << std::setprecision(2) << average_age << "\n";
    std::cout << "Студенты (имя, возраст, балл):\n";
    for (const Student& student : students) {
        std::cout << "  " << std::get<0>(student) << ", " << std::get<1>(student) << ", "
                  << std::setprecision(1) << std::get<2>(student) << '\n';
    }
}

bool contains(const std::vector<int>& values, int target) {
    return std::find(values.begin(), values.end(), target) != values.end();
}

void task5() {
    const std::vector<int> first = {1, 2, 3, 4, 5};
    const std::vector<int> second = {4, 5, 6, 7, 8};
    const std::vector<int> first_unique = unique_in_order(first);
    const std::vector<int> second_unique = unique_in_order(second);
    std::vector<int> union_values = first_unique;
    std::vector<int> intersection;
    std::vector<int> difference;
    for (int value : second_unique) {
        if (!contains(first_unique, value)) {
            union_values.push_back(value);
        }
    }
    for (int value : first_unique) {
        if (contains(second_unique, value)) {
            intersection.push_back(value);
        } else {
            difference.push_back(value);
        }
    }
    std::cout << "Первый список: ";
    print_list(first);
    std::cout << "\nВторой список: ";
    print_list(second);
    std::cout << "\nОбъединение: ";
    print_list(union_values);
    std::cout << "\nПересечение: ";
    print_list(intersection);
    std::cout << "\nРазность первого и второго: ";
    print_list(difference);
    std::cout << '\n';
}

void group_task(const std::vector<int>& numbers) {
    std::cout << "Список: ";
    print_list(numbers);
    std::cout << '\n'
              << (std::is_sorted(numbers.begin(), numbers.end())
                      ? "Список отсортирован по возрастанию"
                      : "Список не отсортирован по возрастанию")
              << '\n';
}

void print_usage(const char* executable) {
    std::cout << "Использование:\n"
              << "  " << executable << " 1 [N] [seed]\n"
              << "  " << executable << " 2|3|4|5\n"
              << "  " << executable << " group [числа...]\n";
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    if (argc < 2) {
        print_usage(argv[0]);
        return 0;
    }
    const std::string task = argv[1];
    if (task == "1") {
        const int n = argc > 2 ? std::stoi(argv[2]) : 8;
        const unsigned int seed = argc > 3 ? static_cast<unsigned int>(std::stoul(argv[3])) : 42U;
        task1(n, seed);
    } else if (task == "2") {
        task2();
    } else if (task == "3") {
        task3();
    } else if (task == "4") {
        task4();
    } else if (task == "5") {
        task5();
    } else if (task == "group") {
        std::vector<int> numbers;
        for (int index = 2; index < argc; ++index) {
            numbers.push_back(std::stoi(argv[index]));
        }
        group_task(numbers);
    } else {
        print_usage(argv[0]);
        return 2;
    }
    return 0;
}
