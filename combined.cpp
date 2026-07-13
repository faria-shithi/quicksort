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



// ================= ARRAY GENERATION =================


// Random Array

vector<int> generateRandomArray(int n)
{

    vector<int> arr(n);


    for(int i = 0; i < n; i++)
    {
        arr[i] = rand() % 100000;
    }


    return arr;

}



// Ascending Array

vector<int> generateAscendingArray(int n)
{

    vector<int> arr(n);


    for(int i = 0; i < n; i++)
    {
        arr[i] = i + 1;
    }


    return arr;

}



// Descending Array

vector<int> generateDescendingArray(int n)
{

    vector<int> arr(n);


    for(int i = 0; i < n; i++)
    {
        arr[i] = n - i;
    }


    return arr;

}



// ================= TIME MEASUREMENT =================

double measureTime(vector<int> arr, int pivotChoice)
{

    auto start = high_resolution_clock::now();


    quickSort(arr, 0, arr.size()-1, pivotChoice);


    auto stop = high_resolution_clock::now();



    return duration_cast<microseconds>
    (stop-start).count();

}



// ================= EXPERIMENT =================

void runExperiment(int n, int type)
{

    double first = 0;
    double last = 0;
    double middle = 0;
    double random = 0;



    for(int i = 0; i < REPETITIONS; i++)
    {

        vector<int> arr;



        // Choose input type

        if(type == 1)
        {
            arr = generateRandomArray(n);
        }

        else if(type == 2)
        {
            arr = generateAscendingArray(n);
        }

        else if(type == 3)
        {
            arr = generateDescendingArray(n);
        }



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



    // Random Experiment

    cout << "\n========== RANDOM ARRAY ==========\n";

    cout << "Size\tFirst\tLast\tMiddle\tRandom\n";


    for(int n = 10; n <= 5000; n += 10)
    {
        runExperiment(n,1);
    }



    // Ascending Experiment

    cout << "\n========== ASCENDING ARRAY ==========\n";

    cout << "Size\tFirst\tLast\tMiddle\tRandom\n";


    for(int n = 10; n <= 5000; n += 10)
    {
        runExperiment(n,2);
    }



    // Descending Experiment

    cout << "\n========== DESCENDING ARRAY ==========\n";

    cout << "Size\tFirst\tLast\tMiddle\tRandom\n";


    for(int n = 10; n <= 5000; n += 10)
    {
        runExperiment(n,3);
    }



    cout << "\nAll Experiments Completed!";


    return 0;

}