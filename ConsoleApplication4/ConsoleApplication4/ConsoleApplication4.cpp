#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>

using namespace std;

void array_sum(const double* a, const double* b, double* result, int start, int end) {
    for (int i = start; i < end; i++) {
        result[i] = a[i] + b[i];
    }
}

double run_test(int num_threads, int size) {
    double* a = new double[size];
    double* b = new double[size];
    double* result = new double[size];

    for (int i = 0; i < size; i++) {
        a[i] = 1.0;
        b[i] = 2.0;
    }

    thread* threads = new thread[num_threads];
    int block_size = size / num_threads;

    auto start_time = chrono::high_resolution_clock::now();

    for (int t = 0; t < num_threads; t++) {
        int start_idx = t * block_size;
        int end_idx = (t == num_threads - 1) ? size : start_idx + block_size;
        threads[t] = thread(array_sum, a, b, result, start_idx, end_idx);
    }
   
    for (int t = 0; t < num_threads; t++) {
        threads[t].join();
    }

    auto end_time = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end_time - start_time;

   
    delete[] a;
    delete[] b;
    delete[] result;
    delete[] threads;

    return duration.count();
}

int main() {
    int hardware_threads = thread::hardware_concurrency();
    cout << "Number of hardware cores - " << hardware_threads << "\n\n";

    int sizes[] = { 1000, 10000, 100000, 1000000 };
    int thread_counts[] = { 1, 2, 4, 8, 16 };

   
    cout << setw(10) << " ";
    for (int size : sizes) {
        cout << setw(12) << size;
    }
    cout << "\n";

    
    for (int threads : thread_counts) {
        cout << setw(2) << threads << " threads ";
        for (int size : sizes) {
            double time = run_test(threads, size);
            cout << setw(10) << fixed << setprecision(6) << time << "s";
        }
        cout << "\n";
    }

    return 0;
}
