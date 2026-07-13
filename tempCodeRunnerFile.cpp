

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