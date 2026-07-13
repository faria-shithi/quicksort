#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;
using namespace chrono;


const int REPETITIONS = 10;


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

void quickSort(vector<int>& arr, int low, int high, int pivotChoice)
{

    if(low < high)
    {

        int pivotIndex = partition(arr, low, high, pivotChoice);


        quickSort(arr, low, pivotIndex - 1, pivotChoice);


        quickSort(arr, pivotIndex + 1, high, pivotChoice);

    }

}



// ================= RANDOM ARRAY =================

vector<int> generateRandomArray(int n)
{

    vector<int> arr(n);


    for(int i = 0; i < n; i++)
    {
        arr[i] = rand() % 100000;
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




    /*
double measureTime(vector<int> arr, int pivotChoice)
{
    auto start = high_resolution_clock::now();
    quickSort(arr, 0, arr.size()-1, pivotChoice);
    auto stop = high_resolution_clock::now();

    return duration<double, micro>(stop - start).count();
}


*/


double measureTime(vector<int> baseArr, int pivotChoice)
{
    const int INNER_LOOPS = 100;
    auto start = steady_clock::now();
    for(int k = 0; k < INNER_LOOPS; k++)
    {
        vector<int> arr = baseArr;
        quickSort(arr, 0, arr.size()-1, pivotChoice);
    }
    auto stop = steady_clock::now();
    return duration<double, micro>(stop - start).count() / INNER_LOOPS;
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

        // New random array every repetition

        vector<int> arr = generateRandomArray(n);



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


    cout << fixed << setprecision(2);


    cout << "Size\tFirst\tLast\tMiddle\tRandom\n";



    for(int n = 10; n <= 5000; n += 10)
    {

        runExperiment(n);

    }



    cout << "\nExperiment Completed!";


    return 0;

}