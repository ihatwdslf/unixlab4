#include <iostream>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>

const long long ITERS = 100'000'000; 

std::mutex mtx;

// Варіант А: без захисту
long long v_unsafe = 0;
void add_unsafe() {
    for (long long i = 0; i < ITERS; i++)
        v_unsafe = v_unsafe + 1; 
}

// Варіант Б: з mutex
long long v_mutex = 0;
void add_mutex() {
    for (long long i = 0; i < ITERS; i++) {
        std::lock_guard<std::mutex> lock(mtx); 
        v_mutex = v_mutex + 1;
    }
}

// Варіант В: atomic 
std::atomic<long long> v_atomic(0);
void add_atomic() {
    for (long long i = 0; i < ITERS; i++)
        v_atomic++; 
}

template<typename Func>
double run_two_threads(Func f) {
    auto start = std::chrono::high_resolution_clock::now();
    std::thread t1(f), t2(f);
    t1.join(); t2.join();
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double>(end - start).count();
}

int main() {
    long long expected = ITERS * 2; 
    std::cout << "Expected result: " << expected << "\n\n";

    v_unsafe = 0;
    double t1 = run_two_threads(add_unsafe);
    std::cout << "No protection:  result = " << v_unsafe
        << "  (correct? " << (v_unsafe == expected ? "YES" : "NO") << ")"
        << "  time = " << t1 << " s\n";

    v_mutex = 0;
    double t2 = run_two_threads(add_mutex);
    std::cout << "Mutex:          result = " << v_mutex
        << "  (correct? " << (v_mutex == expected ? "YES" : "NO") << ")"
        << "  time = " << t2 << " s\n";

    v_atomic = 0;
    double t3 = run_two_threads(add_atomic);
    std::cout << "Atomic:         result = " << v_atomic
        << "  (correct? " << (v_atomic == expected ? "YES" : "NO") << ")"
        << "  time = " << t3 << " s\n";

    std::cout << "\nConclusion:\n";
    std::cout << "  mutex is " << (int)(t2 / t3) << "x slower than atomic\n";
    std::cout << "  no protection gives wrong result due to race condition\n";

    return 0;
}