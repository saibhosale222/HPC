#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

// 🔹 Sequential Bubble Sort
void bubble_sort_sequential(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// 🔹 Parallel Bubble Sort (Odd-Even Transposition)
void bubble_sort_parallel(vector<int>& arr) {
    int n = arr.size();
    bool sorted = false;

    while (!sorted) {
        sorted = true;

        // Even phase
        #pragma omp parallel for reduction(&&: sorted)
        for (int i = 0; i < n - 1; i += 2) {
            if (arr[i] > arr[i + 1]) {
                swap(arr[i], arr[i + 1]);
                sorted = false;
            }
        }

        // Odd phase
        #pragma omp parallel for reduction(&&: sorted)
        for (int i = 1; i < n - 1; i += 2) {
            if (arr[i] > arr[i + 1]) {
                swap(arr[i], arr[i + 1]);
                sorted = false;
            }
        }
    }
}

int main() {
    vector<int> arr = {5, 2, 9, 1, 7, 6, 8, 3, 4};

    // Copy arrays
    vector<int> arr_seq = arr;
    vector<int> arr_par = arr;

    double start, end;

    // 🔹 Sequential Sort
    start = omp_get_wtime();
    bubble_sort_sequential(arr_seq);
    end = omp_get_wtime();

    cout << "Sequential Sorted Array: ";
    for (int x : arr_seq) cout << x << " ";
    cout << endl;

    cout << "Sequential Time: " << end - start << " seconds\n";

    // 🔹 Parallel Sort
    start = omp_get_wtime();
    bubble_sort_parallel(arr_par);
    end = omp_get_wtime();

    cout << "Parallel Sorted Array: ";
    for (int x : arr_par) cout << x << " ";
    cout << endl;

    cout << "Parallel Time: " << end - start << " seconds\n";

    return 0;
}