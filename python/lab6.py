"""Лабораторная работа № 6: списки и коллекции на Python."""

from __future__ import annotations

import argparse
import random
from collections import Counter
from typing import Sequence


def unique_in_order(values: Sequence[int]) -> list[int]:
    """Return distinct values in order of their first appearance."""
    return list(dict.fromkeys(values))


def task1(n: int, seed: int) -> None:
    if n <= 0:
        raise ValueError("N должно быть положительным числом")

    generator = random.Random(seed)
    numbers = [generator.randint(1, 100) for _ in range(n)]
    total = sum(numbers)
    print(f"Исходный список: {numbers}")
    print(f"Сумма: {total}")
    print(f"Среднее: {total / n:.2f}")
    print(f"Минимум: {min(numbers)}")
    print(f"Максимум: {max(numbers)}")
    print(f"Отсортированный список: {sorted(numbers)}")
    print(f"Без дубликатов: {unique_in_order(numbers)}")


def task2() -> None:
    numbers = [1, 2, 3, 2, 4, 5, 1, 6, 3, 7]
    duplicates = [value for value, count in Counter(numbers).items() if count > 1]
    print(f"Исходный список: {numbers}")
    print(f"Дубликаты: {duplicates}")


def transpose(matrix: Sequence[Sequence[int]]) -> list[list[int]]:
    if not matrix or not matrix[0]:
        raise ValueError("Матрица не должна быть пустой")
    width = len(matrix[0])
    if any(len(row) != width for row in matrix):
        raise ValueError("Все строки матрицы должны иметь одинаковую длину")
    return [list(column) for column in zip(*matrix)]


def print_matrix(matrix: Sequence[Sequence[int]]) -> None:
    for row in matrix:
        print(" ".join(f"{value:>3}" for value in row))


def task3() -> None:
    matrix = [[1, 2, 3], [4, 5, 6]]
    result = transpose(matrix)
    print("Исходная матрица:")
    print_matrix(matrix)
    print("Транспонированная матрица:")
    print_matrix(result)


def task4() -> None:
    students = [
        ("Иван", 25, 4.5),
        ("Мария", 22, 4.8),
        ("Пётр", 30, 4.2),
        ("Анна", 20, 4.9),
    ]
    oldest = max(students, key=lambda student: student[1])
    best = max(students, key=lambda student: student[2])
    average_age = sum(student[1] for student in students) / len(students)
    print(f"Самый старший: {oldest[0]}, {oldest[1]} лет")
    print(f"Наибольший средний балл: {best[0]}, {best[2]:.1f}")
    print(f"Средний возраст: {average_age:.2f}")
    print("Студенты (имя, возраст, балл):")
    for student in students:
        print(f"  {student[0]}, {student[1]}, {student[2]:.1f}")


def ordered_set_operations(
    first: Sequence[int], second: Sequence[int]
) -> tuple[list[int], list[int], list[int]]:
    first_unique = unique_in_order(first)
    second_unique = unique_in_order(second)
    first_values = set(first_unique)
    second_values = set(second_unique)
    union = first_unique + [value for value in second_unique if value not in first_values]
    intersection = [value for value in first_unique if value in second_values]
    difference = [value for value in first_unique if value not in second_values]
    return union, intersection, difference


def task5() -> None:
    first = [1, 2, 3, 4, 5]
    second = [4, 5, 6, 7, 8]
    union, intersection, difference = ordered_set_operations(first, second)
    print(f"Первый список: {first}")
    print(f"Второй список: {second}")
    print(f"Объединение: {union}")
    print(f"Пересечение: {intersection}")
    print(f"Разность первого и второго: {difference}")


def is_sorted_ascending(numbers: Sequence[int]) -> bool:
    """Check nondecreasing order; an empty or one-item list is sorted."""
    return all(left <= right for left, right in zip(numbers, numbers[1:]))


def group_task(numbers: Sequence[int]) -> None:
    print(f"Список: {list(numbers)}")
    print(
        "Список отсортирован по возрастанию"
        if is_sorted_ascending(numbers)
        else "Список не отсортирован по возрастанию"
    )


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(description="Лабораторная работа № 6")
    parser.add_argument("task", choices=("1", "2", "3", "4", "5", "group"))
    parser.add_argument("numbers", nargs="*", type=int, help="числа для group")
    parser.add_argument("--n", type=int, default=8, help="размер случайного списка")
    parser.add_argument("--seed", type=int, default=42, help="seed генератора")
    return parser


def main() -> None:
    args = build_parser().parse_args()
    tasks = {"1": lambda: task1(args.n, args.seed), "2": task2, "3": task3,
             "4": task4, "5": task5}
    if args.task == "group":
        group_task(args.numbers)
    else:
        tasks[args.task]()


if __name__ == "__main__":
    main()
