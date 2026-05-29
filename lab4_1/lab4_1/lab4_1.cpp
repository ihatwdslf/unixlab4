#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <mutex>
#include <cstdlib>

const int N = 100, M = 100, K = 100;

int A[N][M], B[M][K], C[N][K];

std::mutex print_mutex;
int printed_count = 0; 

void calc_cells(std::vector<std::pair<int, int>> cells, bool print_progress, int thread_id) {
    for (auto [i, j] : cells) {
        int sum = 0;
        for (int k = 0; k < M; k++)
            sum += A[i][k] * B[k][j];
        C[i][j] = sum;

        if (print_progress) {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            std::lock_guard<std::mutex> lock(print_mutex);
            if (printed_count < 20) {
                std::cout << "thread" << thread_id << ": [" << i << "," << j << "]=" << sum << "\n";
                printed_count++;
            }
        }
    }
}

double run_multiplication(int num_threads, bool print_progress) {
    int thread_id = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < K; j++)
            C[i][j] = 0;

    std::vector<std::vector<std::pair<int, int>>> work(num_threads);
    int idx = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < K; j++) {
            work[idx % num_threads].push_back({ i, j });
            idx++;
        }

    auto start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> threads;
    for (int t = 0; t < num_threads; t++)
        threads.push_back(std::thread(calc_cells, work[t], print_progress, t));
    for (auto& th : threads)
        th.join();

    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

int main() {
    // заповнюємо матриці випадковими числами 1..9
    srand(42);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            A[i][j] = rand() % 9 + 1;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < K; j++)
            B[i][j] = rand() % 9 + 1;

    // Завдання 1.1: показуємо паралелізм через вивід по ходу 
    std::cout << "=== Task 1.1: results printed as computed (first 20 cells) ===\n";
    printed_count = 0;
    run_multiplication(4, true); 
    std::cout << "(different threads print in non-sequential order)\n\n";

    // Завдання 1.2*: вимірюємо час для різної кількості потоків 
    std::cout << "=== Task 1.2*: performance vs thread count ===\n";
    std::cout << "Threads\t\tTime (ms)\n";
    std::cout << "-------\t\t---------\n";

    // тестуємо від 1 до 10000 потоків
    std::vector<int> thread_counts = { 1, 2, 4, 8, 16, 50, 100, 500, 1000, 10000 };
    for (int n : thread_counts) {
        // запускаємо 3 рази і беремо середнє — стабільніший результат
        double total_time = 0;
        for (int r = 0; r < 3; r++)
            total_time += run_multiplication(n, false);
        std::cout << n << "\t\t" << total_time / 3.0 << "\n";
    }

    std::cout << "\nDone!\n";
    return 0;
}