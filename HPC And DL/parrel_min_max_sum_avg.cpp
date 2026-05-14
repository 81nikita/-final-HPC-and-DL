// Parallel Reduction for Min, Max, Sum and Average using OpenMP

#include <iostream>
#include <omp.h>
#include <climits>

using namespace std;

int main() {

    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];

    cout << "Enter elements:\n";

    for(int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int sum = 0;
    int minVal = INT_MAX;
    int maxVal = INT_MIN;

    // Parallel Sum
    #pragma omp parallel for reduction(+:sum)
    for(int i = 0; i < n; i++) {
        sum += arr[i];
    }

    // Parallel Minimum
    #pragma omp parallel for reduction(min:minVal)
    for(int i = 0; i < n; i++) {
        if(arr[i] < minVal) {
            minVal = arr[i];
        }
    }

    // Parallel Maximum
    #pragma omp parallel for reduction(max:maxVal)
    for(int i = 0; i < n; i++) {
        if(arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }

    double average = (double)sum / n;

    cout << "\nSum = " << sum;
    cout << "\nMinimum = " << minVal;
    cout << "\nMaximum = " << maxVal;
    cout << "\nAverage = " << average;

    return 0;
}