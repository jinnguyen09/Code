#include <iostream>
using namespace std;

void inputArray(int A[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "Nhap A[" << i << "]: ";
        cin >> A[i];
    }
}

int partition(int A[], int low, int high, int choice) {
    int pivotIndex;

    if (choice == 1) {
        pivotIndex = low;
    }
    else if (choice == 2) {
        pivotIndex = low + (high - low) / 2;
    }
    else {
        pivotIndex = high;
    }

    int temp = A[pivotIndex];
    A[pivotIndex] = A[high];
    A[high] = temp;

    int pivot = A[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (A[j] <= pivot) {
            i++;

            int temp = A[i];
            A[i] = A[j];
            A[j] = temp;
        }
    }

    temp = A[i + 1];
    A[i + 1] = A[high];
    A[high] = temp;

    return i + 1;
}

void quickSort(int A[], int low, int high, int choice) {
    if (low < high) {
        int pi = partition(A, low, high, choice);

        quickSort(A, low, pi - 1, choice);
        quickSort(A, pi + 1, high, choice);
    }
}

void printArray(const int A[], int n) {
    for (int i = 0; i < n; i++) {
        cout << A[i] << " ";
    }
    cout << endl;
}

int main() {
    int A[100];
    int n, choice;

    cout << "Nhap so luong phan tu: ";
    cin >> n;

    if (!cin || n <= 0 || n > 100) {
        cout << "So luong phan tu khong hop le!";
        return 1;
    }

    inputArray(A, n);

    cout << "\n===== CHON PIVOT =====" << endl;
    cout << "1. Pivot dau mang" << endl;
    cout << "2. Pivot giua mang" << endl;
    cout << "3. Pivot cuoi mang" << endl;
    cout << "Nhap lua chon: ";
    cin >> choice;

    if (!cin || choice < 1 || choice > 3) {
        cout << "Lua chon khong hop le!";
        return 1;
    }

    cout << "Mang ban dau: ";
    printArray(A, n);

    quickSort(A, 0, n - 1, choice);

    cout << "Mang sau khi sap xep: ";
    printArray(A, n);

    return 0;
}