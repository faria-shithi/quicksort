#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <windows.h>

using namespace std;
using namespace chrono;
// First/last-pivot quicksort is O(n^2) on an already sorted array.
// Keep the experiment small enough that those intentionally worst-case runs
// do not dominate the runtime.
const int REPETITIONS = 1;
const int SIZE_STEP = 10;

// Prevent the optimizer from discarding a sort whose result is otherwise not
// used by the benchmark.
volatile long long benchmarkCheck = 0;
// Runtime value: it keeps the compiler from proving in advance that every
// generated element is already in its final position.
volatile int benchmarkSalt = 0;

#if defined(_MSC_VER)
#define NOINLINE __declspec(noinline)
#else
#define NOINLINE __attribute__((noinline))
#endif

// ================= PARTITION =================

int partition(vector<int>& arr, int low, int high, int pivotChoice)
{
    // First Element Pivot
    if(pivotChoice == 1)
    {
        // already at low
    }

    // Last Element Pivot
    else if(pivotChoice == 2)
    {
        swap(arr[low], arr[high]);
    }


    // Middle Element Pivot
    else if(pivotChoice == 3)
    {
        int mid = (low + high) / 2;

        swap(arr[low], arr[mid]);
    }


    // Random Element Pivot
    else if(pivotChoice == 4)
    {
        int randomIndex = low + rand() % (high - low + 1);

        swap(arr[low], arr[randomIndex]);
    }



    // Hoare Partition

    int pivot = arr[low];


    int i = low + 1;
    int j = high;



    while(true)
    {

        while(i <= high && arr[i] <= pivot)
            i++;


        while(arr[j] > pivot)
            j--;



        if(i < j)
            swap(arr[i], arr[j]);

        else
            break;

    }



    swap(arr[low], arr[j]);


    return j;

}



// ================= QUICKSORT =================

NOINLINE void quickSort(vector<int>& arr, int low, int high, int pivotChoice)
{

    if(low < high)
    {

        int pivotIndex = partition(arr, low, high, pivotChoice);


        quickSort(arr, low, pivotIndex - 1, pivotChoice);


        quickSort(arr, pivotIndex + 1, high, pivotChoice);

    }

}

using SortFunction = void (*)(vector<int>&, int, int, int);
// An indirect, volatile call prevents the compiler from treating the sort as
// removable work just because an ascending input remains ascending afterward.
volatile SortFunction sortFunction = nullptr;

double nowMicroseconds()
{
    static const LARGE_INTEGER frequency = [] {
        LARGE_INTEGER value;
        QueryPerformanceFrequency(&value);
        return value;
    }();

    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return 1000000.0 * counter.QuadPart / frequency.QuadPart;
}



// ================= ASCENDING ARRAY =================

vector<int> generateAscendingArray(int n)
{

    vector<int> arr(n);


    for(int i = 0; i < n; i++)
    {
        arr[i] = i + 1 + benchmarkSalt;
    }


    return arr;

}



// ================= TIME MEASUREMENT =================



/*
double measureTime(vector<int> arr, int pivotChoice)
{

    auto start = high_resolution_clock::now();


    quickSort(arr, 0, arr.size()-1, pivotChoice);


    auto stop = high_resolution_clock::now();



    return duration_cast<microseconds>
    (stop-start).count();

}
    */

double measureTime(vector<int> baseArr, int pivotChoice)
{
    double start = nowMicroseconds();
    sortFunction(baseArr, 0, static_cast<int>(baseArr.size()) - 1, pivotChoice);
    double stop = nowMicroseconds();

    // Read every result so the compiler cannot remove a sort from the test.
    long long checksum = 0;
    for (int value : baseArr)
        checksum = checksum * 31 + value;
    benchmarkCheck += checksum;
    return stop - start;
}

// ================= EXPERIMENT =================
void runExperiment(int n)
{

    double first = 0;
    double last = 0;
    double middle = 0;
    double random = 0;



    for(int i = 0; i < REPETITIONS; i++)
    {

        // New ascending array every repetition

        vector<int> arr = generateAscendingArray(n);



        first += measureTime(arr,1);

        last += measureTime(arr,2);

        middle += measureTime(arr,3);

        random += measureTime(arr,4);

    }



    first /= REPETITIONS;
    last /= REPETITIONS;
    middle /= REPETITIONS;
    random /= REPETITIONS;



    cout << n << "\t"
         << first << "\t"
         << last << "\t"
         << middle << "\t"
         << random
         << endl;

}



// ================= MAIN =================

int main()
{

    srand(time(0));
    benchmarkSalt = rand() % 1000;
    sortFunction = quickSort;


    // More fractional digits keep fast middle/random-pivot runs visible.
    cout << fixed << setprecision(4);


    cout << "Size\tFirst\tLast\tMiddle\tRandom\n";



    for(int n = 10; n <= 5000; n += SIZE_STEP)
    {

        runExperiment(n);

    }



    cout << "\nAscending Order Experiment Completed!";

    // Keep the observable value alive until the end of the program.
    if (benchmarkCheck == 0)
        cout << "\n";


    return 0;

}   
