// Parallel Bubble Sort and Merge Sort using OpenMP

#include <iostream>
#include <omp.h>
using namespace std;

// ---------------- Parallel Bubble Sort ----------------

void parallelBubbleSort(int arr[], int n) {

    for(int i = 0; i < n; i++) {

        // Even phase
        #pragma omp parallel for
        for(int j = 0; j < n - 1; j += 2) {
            if(arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }

        // Odd phase
        #pragma omp parallel for
        for(int j = 1; j < n - 1; j += 2) {
            if(arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// ---------------- Merge Sort ----------------

void merge(int arr[], int l, int m, int r) {

    int n1 = m - l + 1;
    int n2 = r - m;

    int L[n1], R[n2];

    for(int i = 0; i < n1; i++)
        L[i] = arr[l + i];

    for(int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while(i < n1 && j < n2) {

        if(L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }

        k++;
    }

    while(i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while(j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// ---------------- Parallel Merge Sort ----------------

void parallelMergeSort(int arr[], int l, int r) {

    if(l < r) {

        int m = (l + r) / 2;

        #pragma omp parallel sections
        {
            #pragma omp section
            parallelMergeSort(arr, l, m);

            #pragma omp section
            parallelMergeSort(arr, m + 1, r);
        }

        merge(arr, l, m, r);
    }
}

// ---------------- Main Function ----------------

int main() {

    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    int arr1[n], arr2[n];

    cout << "Enter elements:\n";

    for(int i = 0; i < n; i++) {
        cin >> arr1[i];
        arr2[i] = arr1[i];
    }

    // Parallel Bubble Sort
    parallelBubbleSort(arr1, n);

    cout << "\nBubble Sorted Array:\n";

    for(int i = 0; i < n; i++) {
        cout << arr1[i] << " ";
    }

    // Parallel Merge Sort
    parallelMergeSort(arr2, 0, n - 1);

    cout << "\n\nMerge Sorted Array:\n";

    for(int i = 0; i < n; i++) {
        cout << arr2[i] << " ";
    }

    return 0;
}