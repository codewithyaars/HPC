#include <iostream>
#include <omp.h>

using namespace std;

void sequentialBubbleSort(int *, int);
void parallelBubbleSort(int *, int);
void swap(int &, int &);

void sequentialBubbleSort(int *a, int n)
{
    int swapped;
    for (int i = 0; i < n; i++)
    {
        swapped = 0;
        for (int j = 0; j < n - 1; j++)
        {
            if (a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]);
                swapped = 1;
            }
        }

        if (!swapped)
            break;
    }
}

// Corrected: Odd-Even Transposition Sort logic
void parallelBubbleSort(int *a, int n)
{
    for (int i = 0; i < n; i++)
    {
        int first = i % 2; // Determines if we are on an odd or even phase

        // Added 'n' to shared variables for safety
        #pragma omp parallel for shared(a, first, n)
        for (int j = first; j < n - 1; j += 2) // FIXED: Jump by 2 to prevent data races
        {
            if (a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]);
            }
        }
    }
}

void swap(int &a, int &b)
{
    int test;
    test = a;
    a = b;
    b = test;
}

int main()
{
    int *a, *b, n;
    cout << "\n Enter total no of elements => ";
    cin >> n;
    
    a = new int[n];
    b = new int[n]; // FIXED: Create a second array to hold the unsorted data for a fair test
    
    cout << "\n Enter elements => ";
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        b[i] = a[i]; // Copy the unsorted input into array 'b'
    }

    // --- Sequential Run ---
    double start_time = omp_get_wtime(); 
    sequentialBubbleSort(a, n);
    double end_time = omp_get_wtime(); 

    cout << "\n Sorted array (Sequential) is => \n";
    for (int i = 0; i < n; i++)
    {
        cout << a[i] << " ";
    }
    cout << "\nTime taken by sequential algorithm: " << end_time - start_time << " seconds" << endl;

    // --- Parallel Run ---
    start_time = omp_get_wtime(); 
    parallelBubbleSort(b, n); // FIXED: Pass the unsorted duplicate array 'b'
    end_time = omp_get_wtime(); 

    cout << "\n Sorted array (Parallel) is => \n";
    for (int i = 0; i < n; i++)
    {
        cout << b[i] << " ";
    }
    cout << "\nTime taken by parallel algorithm: " << end_time - start_time << " seconds" << endl;

    // Clean up memory
    delete[] a; 
    delete[] b; 

    return 0;
}