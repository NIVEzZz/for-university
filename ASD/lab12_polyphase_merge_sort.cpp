#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <sstream>

// Читает одну отсортированную серию из файла в память.
std::vector<int> readRun(std::ifstream& in) {
    std::vector<int> run;
    std::string line;
    if (std::getline(in, line)) {
        std::istringstream iss(line);
        int val;
        while (iss >> val) {
            run.push_back(val);
        }
    }
    return run;
}

// Записывает серию в файл
void writeRun(std::ofstream& out, const std::vector<int>& run) {
    if (run.empty()) return;
    for (int val : run) {
        out << val << " ";
    }
    out << "\n";
}

// Сливает два отсортированных вектора в один
std::vector<int> mergeTwoRuns(const std::vector<int>& a, const std::vector<int>& b) {
    std::vector<int> res;
    res.reserve(a.size() + b.size());
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] <= b[j]) res.push_back(a[i++]);
        else res.push_back(b[j++]);
    }
    while (i < a.size()) res.push_back(a[i++]);
    while (j < b.size()) res.push_back(b[j++]);
    return res;
}


void polyphase_merge_sort(const std::string& input_file, const std::string& output_file, size_t ram_limit) {
    std::string tape_names[3] = { "tape_0.txt", "tape_1.txt", "tape_2.txt" };

    // 1. Нарезка исходного файла на серии по размеру RAM и распределение по Фибоначчи
    std::ifstream in(input_file);
    std::ofstream tapes_out[2];
    tapes_out[0].open(tape_names[0]);
    tapes_out[1].open(tape_names[1]);

    // Числа Фибоначчи для распределения по двум файлам
    int fib_prev = 0; // Сколько должно быть в файле 1
    int fib_curr = 1; // Сколько должно быть в файле 0
    int actual_runs[2] = { 0, 0 }; // Реальное количество серий в файлах
    int dummy_runs[2] = { 0, 0 };  // Количество виртуальных «пустых» серий

    int active_tape = 0;

    while (true) {
        // Читение кусока данных, который влезает в RAM
        std::vector<int> chunk;
        int val;
        while (chunk.size() < ram_limit && (in >> val)) {
            chunk.push_back(val);
        }
        if (chunk.empty()) break;

        // sort in RAM
        std::sort(chunk.begin(), chunk.end());

        // Текущий файл достиг своего числа Фибоначчи
        if ((active_tape == 0 && actual_runs[0] == fib_curr) ||
            (active_tape == 1 && actual_runs[1] == fib_prev)) {

            // Оба файла заполнены до текущего числа Фибоначчи —> уеличить число Фибоначчи
            if (actual_runs[0] == fib_curr && actual_runs[1] == fib_prev) {
                int next_fib = fib_prev + fib_curr;
                fib_prev = fib_curr;
                fib_curr = next_fib;
            }

            // Переключение на файл, где ещё не хватает серий до числа Фибоначчи
            active_tape = (actual_runs[0] < fib_curr) ? 0 : 1;
        }
        writeRun(tapes_out[active_tape], chunk);
        actual_runs[active_tape]++;
    }

    in.close();
    tapes_out[0].close();
    tapes_out[1].close();

    // Файл пуст или поместился в 1 серию
    if (actual_runs[0] + actual_runs[1] <= 1) {
        std::remove(output_file.c_str());
        std::rename(tape_names[0].c_str(), output_file.c_str());
        std::remove(tape_names[1].c_str());
        return;
    }

    // "Добивание" недостающих серии до числа Фибоначчи виртуальными пустышками
    dummy_runs[0] = fib_curr - actual_runs[0];
    dummy_runs[1] = fib_prev - actual_runs[1];

    // 2. Многофазное слияние
    int t_src1 = 0; // Файл с большим количеством серий
    int t_src2 = 1; // Файл с меньшим количеством серий
    int t_dst = 2; // Пустой файл для записи результата

    int total_runs[3] = { fib_curr, fib_prev, 0 };
    int dummies[3] = { dummy_runs[0], dummy_runs[1], 0 };

    // Пока не останется 1 серия
    while (total_runs[t_src1] + total_runs[t_src2] > 1) {
        std::ifstream f1(tape_names[t_src1]);
        std::ifstream f2(tape_names[t_src2]);
        std::ofstream f_out(tape_names[t_dst]);

        // Сливание серий с меньшего файла
        int merges_count = total_runs[t_src2];

        for (int k = 0; k < merges_count; ++k) {
            std::vector<int> run1, run2;

            // Проверка необходимости виртуальной серии
            int real_in_src1 = total_runs[t_src1] - dummies[t_src1];
            int real_in_src2 = total_runs[t_src2] - dummies[t_src2];

            // Если оставшихся шагов цикла меньше или равно числу пустышек — тратим пустышку
            if (merges_count - k <= dummies[t_src1]) {
                dummies[t_src1]--;
            }
            else {
                run1 = readRun(f1);
            }

            if (merges_count - k <= dummies[t_src2]) {
                dummies[t_src2]--;
            }
            else {
                run2 = readRun(f2);
            }

            // Пустышка на выходе
            if (run1.empty() && run2.empty()) {
                dummies[t_dst]++;
            }
            else {
                std::vector<int> merged = mergeTwoRuns(run1, run2);
                writeRun(f_out, merged);
            }
        }

        // Сохранение остатка серии
        std::string temp_tail = "temp_tail.txt";
        std::ofstream f_tail(temp_tail);
        int remaining_real = (total_runs[t_src1] - merges_count) - dummies[t_src1];
        for (int k = 0; k < remaining_real; ++k) {
            writeRun(f_tail, readRun(f1));
        }

        f1.close();
        f2.close();
        f_out.close();
        f_tail.close();

        std::remove(tape_names[t_src1].c_str());
        std::rename(temp_tail.c_str(), tape_names[t_src1].c_str());

        // Update счётчиков серий
        total_runs[t_src1] -= merges_count;
        total_runs[t_dst] = merges_count;
        total_runs[t_src2] = 0;
        dummies[t_src2] = 0;

        // Swap ролей лент
        int empty_tape = t_src2;
        if (total_runs[t_dst] >= total_runs[t_src1]) {
            t_src2 = t_src1;
            t_src1 = t_dst;
        }
        else {
            t_src2 = t_dst;
        }
        t_dst = empty_tape;
    }

    // Save finale file & delete tmp
    std::remove(output_file.c_str());
    std::rename(tape_names[t_src1].c_str(), output_file.c_str());
    for (int i = 0; i < 3; ++i) {
        std::remove(tape_names[i].c_str());
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    std::string input = "unsorted_data.txt";
    std::string output = "sorted_data.txt";

    std::ofstream gen(input);
    std::vector<int> test_data = { 42, 17, 8, 99, 23, 4, 15, 16, 88, 1, 55, 31, 74, 12, 60, 3, 91, 28, 67, 19, 5, 81, 39, 10, 50 };
    for (int x : test_data) gen << x << " ";
    gen.close();

    // Имитация ОЗУ (максимум 3 числа)
    size_t max_elements_in_ram = 3;

    polyphase_merge_sort(input, output, max_elements_in_ram);

    std::ifstream res(output);
    std::cout << "Результат сортировки из файла:\n";
    int x;
    while (res >> x) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    return 0;
}
