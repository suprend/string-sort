# Исследование алгоритмов сортировки строк

Проект содержит четыре самостоятельных решения для отправки, генератор тестовых данных, бенчмарк и построение графиков.

## Ссылки

- Репозиторий: https://github.com/suprend/string-sort
- Архив проекта: https://github.com/suprend/string-sort/archive/refs/heads/main.zip

## Файлы

- `submissions/A1m.cpp` - STRING MERGE SORT с LCP.
- `submissions/A1q.cpp` - STRING QUICK SORT.
- `submissions/A1r.cpp` - MSD RADIX SORT без переключения.
- `submissions/A1rq.cpp` - MSD RADIX SORT с переключением на STRING QUICK SORT.
- `include/string_sort_lab.hpp` - генератор строк и обвязка для тестов/бенчмарка. Алгоритмы отсюда не дублируются, а подключаются из `submissions`.
- `src/main.cpp` - локальный пример запуска алгоритма `A1rq`.
- `src/benchmark.cpp` - прогон экспериментов и запись CSV.
- `src/test_correctness.cpp` - проверка всех алгоритмов на совпадение с `std::sort`.
- `src/test_submissions_reuse.cpp` - проверка, что файлы из `submissions` можно переиспользовать в тестах.
- `scripts/plot_results.py` - построение графиков по CSV через `pandas` и `matplotlib`.

## Алгоритмы

- Ternary String QuickSort;
- String MergeSort с LCP;
- MSD Radix Sort;
- MSD Radix Sort с переключением на String QuickSort при размере подмассива меньше `74`.

В задании есть небольшое расхождение: перечисленный алфавит содержит 75 символов, хотя указан размер 74. Для генерации используются все явно перечисленные символы, а порог переключения MSD сохранен равным 74.

## Посылки

| Подзадача | Алгоритм | ID посылки | Вердикт |
|---|---|---:|---|
| A1m | STRING MERGE SORT | 374872921 | Полное решение |
| A1q | STRING QUICK SORT | 374872937 | Полное решение |
| A1r | MSB RADIX SORT | 374872949 | Полное решение |
| A1rq | MSB RADIX + QUICK SORT | 374872963 | Полное решение |

## Сборка и проверка

```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/test_correctness.cpp -o test_correctness
./test_correctness
```

```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/benchmark.cpp -o benchmark
./benchmark 5 data/results.csv
```

Для быстрого пробного запуска можно ограничить максимальный размер:

```bash
./benchmark 1 data/results.csv 300
```

## Графики

```bash
python3 -m venv .venv
.venv/bin/python -m pip install pandas matplotlib
.venv/bin/python scripts/plot_results.py
```

Результаты сохраняются в `results/`: отдельно графики времени и количества посимвольных сравнений для каждого типа входных данных, а также усредненный `summary.csv`.
