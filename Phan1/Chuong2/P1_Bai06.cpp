#include <iostream>
using namespace std;

void inputArray(int A[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "Nhap A[" << i << "]: ";
    cin >> A[i];
    }
}

void insertionSort(int A[], int n) {
    for (int i = 1; i < n; i++) {
        int key = A[i];
        int j = i - 1;

        while (j >= 0 && A[j] > key) {
            A[j + 1] = A[j];
            j--;
        }

        A[j + 1] = key;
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
        cout << "So luong phan tu khong hop le!" << endl;
        return 1;
    }

    inputArray(A, n);

    cout << "Mang truoc khi sap xep: ";
    printArray(A, n);

    insertionSort(A, n);
    
    cout << "Mang sau khi sap xep: ";
    printArray(A, n);
    return 0;
}