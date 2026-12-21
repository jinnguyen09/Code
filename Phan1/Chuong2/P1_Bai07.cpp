#include <iostream>
using namespace std;

void inputArray(int A[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "Nhap A[" << i << "]: ";
        cin >> A[i];
    }
}

void bubbleSort(int A[], int n) {
    for(int i = 0; i < n -1; i++) {
        bool swapped = false;

        for(int j = n -1; j > i; j--) {
            if(A[j] < A[j - 1]) {
                int temp = A[j];
                A[j] = A[j - 1];
                A[j - 1] = temp;

                swapped = true;
            }
        }

        if(!swapped) {
            break;
        }
    }
}

void printArray(const int A[], int n) {
    for (int i = 0; i < n; i++) {
        cout << A[i] << " ";
    }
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

    bubbleSort(A, n);

    cout << "\nMang sau khi sap xep: ";
    printArray(A, n);
    return 0;
}