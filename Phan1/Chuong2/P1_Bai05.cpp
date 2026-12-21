#include <iostream>
using namespace std;

void inputArray(int A[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "Nhap A[" << i << "]: ";
        cin >> A[i];
    }
}

void selectionSort(int A[], int n) {
    for (int i = 0; i < n -1; i++) {
        int min_idx = i;

        for (int j = i + 1; j < n; j++) {
            if (A[j] < A[min_idx]) {
                min_idx = j;
            }
        }

        if (min_idx != i) {
            int temp = A[i];
            A[i] = A[min_idx];
            A[min_idx] = temp;
        }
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
    int n;

    cout << "Nhap so luong phan tu: ";
    cin >> n;

    if (!cin || n <= 0 || n > 100) {
        cout << "So luong phan tu khong hop le!";
        return 1;
    }

    inputArray(A, n);

    cout << "Mang ban dau: ";
    printArray(A, n);

    selectionSort(A, n);

    cout << "Mang sau khi sap xep: ";
    printArray(A, n);

    return 0;
}