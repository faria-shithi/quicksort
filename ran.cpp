#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <algorithm> // for std::swap

using namespace std;
using namespace chrono;

const int REPETITIONS = 10;

namespace QuickSort {

    int partitionLast(vector<int> &arr, int low, int high) {
        int pivot = arr[high];
        int i = low - 1;
        for (int j = low; j < high; ++j) {
            if (arr[j] <= pivot) {
                ++i;
                swap(arr[i], arr[j]);
            }
        }
        swap(arr[i + 1], arr[high]);
        return i + 1;
    }

    int partitionFirst(vector<int> &arr, int low, int high) {
        swap(arr[low], arr[high]);
        return partitionLast(arr, low, high);
    }

    int partitionMiddle(vector<int> &arr, int low, int high) {
        int mid = low + (high - low) / 2;
        swap(arr[mid], arr[high]);
        return partitionLast(arr, low, high);
    }

    int partitionRandom(vector<int> &arr, int low, int high) {
        int randomIndex = low + rand() % (high - low + 1);
        swap(arr[randomIndex], arr[high]);
        return partitionLast(arr, low, high);
    }

    void quickSortFirst(vector<int> &arr, int low, int high) {
        if (low < high) {
            int pi = partitionFirst(arr, low, high);
            quickSortFirst(arr, low, pi - 1);
            quickSortFirst(arr, pi + 1, high);
        }
    }

    void quickSortLast(vector<int> &arr, int low, int high) {
        if (low < high) {
            int pi = partitionLast(arr, low, high);
            quickSortLast(arr, low, pi - 1);
            quickSortLast(arr, pi + 1, high);
        }
    }

    void quickSortMiddle(vector<int> &arr, int low, int high) {
        if (low < high) {
            int pi = partitionMiddle(arr, low, high);
            quickSortMiddle(arr, low, pi - 1);
            quickSortMiddle(arr, pi + 1, high);
        }
    }

    void quickSortRandom(vector<int> &arr, int low, int high) {
        if (low < high) {
            int pi = partitionRandom(arr, low, high);
            quickSortRandom(arr, low, pi - 1);
            quickSortRandom(arr, pi + 1, high);
        }
    }
}

vector<int> generateRandomArray(int n) {
    vector<int> arr(n);
    for (auto &val : arr) {
        val = rand() % 100000;
    }
    return arr;
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    cout << fixed << setprecision(2);
    cout << "Size\tFirst\tLast\tMiddle\tRandom\n";

    for (int n = 10; n <= 5000; n += 10) {
        double firstAvg = 0, lastAvg = 0, middleAvg = 0, randomAvg = 0;

        for (int rep = 0; rep < REPETITIONS; ++rep) {
            auto original = generateRandomArray(n);
            auto firstArray = original;
            auto lastArray = original;
            auto middleArray = original;
            auto randomArray = original;

            auto start = high_resolution_clock::now();
            QuickSort::quickSortFirst(firstArray, 0, n - 1);
            auto stop = high_resolution_clock::now();
            firstAvg += duration_cast<microseconds>(stop - start).count();

            start = high_resolution_clock::now();
            QuickSort::quickSortLast(lastArray, 0, n - 1);
            stop = high_resolution_clock::now();
            lastAvg += duration_cast<microseconds>(stop - start).count();

            start = high_resolution_clock::now();
            QuickSort::quickSortMiddle(middleArray, 0, n - 1);
            stop = high_resolution_clock::now();
            middleAvg += duration_cast<microseconds>(stop - start).count();

            start = high_resolution_clock::now();
            QuickSort::quickSortRandom(randomArray, 0, n - 1);
            stop = high_resolution_clock::now();
            randomAvg += duration_cast<microseconds>(stop - start).count();
        }

        firstAvg /= REPETITIONS;
        lastAvg /= REPETITIONS;
        middleAvg /= REPETITIONS;
        randomAvg /= REPETITIONS;

        cout << n << "\t" << firstAvg << "\t" << lastAvg << "\t" << middleAvg << "\t" << randomAvg << endl;
    }

    return 0;
}