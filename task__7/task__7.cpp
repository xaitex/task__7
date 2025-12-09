#include <iostream>
#include <vector>
#include <ctime>
#include <iomanip>
#include <windows.h>
#include <algorithm>

using namespace std;

long long comparisons = 0;
long long assignments = 0;

void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n) {
        comparisons++;
        if (arr[left] > arr[largest])
            largest = left;
    }

    if (right < n) {
        comparisons++;
        if (arr[right] > arr[largest])
            largest = right;
    }

    if (largest != i) {
        swap(arr[i], arr[largest]);
        assignments += 3;

        heapify(arr, n, largest);
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();
    comparisons = 0;
    assignments = 0;

    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        assignments += 3;

        heapify(arr, i, 0);
    }
}

void generateRandom(vector<int>& arr, int n) {
    arr.clear();
    for (int i = 0; i < n; i++) {
        arr.push_back(rand() % 10000);
    }
}

void generateAscending(vector<int>& arr, int n) {
    arr.clear();
    for (int i = 0; i < n; i++) {
        arr.push_back(i);
    }
}

void generateDescending(vector<int>& arr, int n) {
    arr.clear();
    for (int i = 0; i < n; i++) {
        arr.push_back(n - i);
    }
}

void runTest(int n, string type) {
    vector<int> arr;

    if (type == "Random") generateRandom(arr, n);
    else if (type == "Sorted") generateAscending(arr, n);
    else if (type == "Reverse") generateDescending(arr, n);

    clock_t start = clock();
    heapSort(arr);
    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;

    cout << "|" << setw(8) << n << " | "
        << setw(10) << type << " | "
        << setw(10) << fixed << setprecision(5) << seconds << " | "
        << setw(15) << comparisons << " | "
        << setw(15) << assignments << " |" << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand(time(NULL));

    int sizes[] = { 10, 100, 1000, 5000, 10000 };

    cout << "Дослідження алгоритму сортування купою (Heap Sort)\n" << endl;

    cout << "-----------------------------------------------------------------------" << endl;
    cout << "| Size (N) |    Type    |  Time (s)  |   Comparisons   |   Assignments   |" << endl;
    cout << "-----------------------------------------------------------------------" << endl;

    for (int n : sizes) {
        runTest(n, "Random");
        runTest(n, "Sorted");
        runTest(n, "Reverse");
        cout << "-----------------------------------------------------------------------" << endl;
    }

    cout << "\nЕксперименти завершено." << endl;
    system("pause");
    return 0;
}