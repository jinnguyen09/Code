
#include <iostream>
using namespace std;

void thapHaNoi(int n, char nguon, char trungGian, char dich) {
    if (n == 1) {
        cout << "Chuyen dia 1 tu coc " << nguon
             << " sang coc " << dich << endl;
        return;
    }

    thapHaNoi(n - 1, nguon, dich, trungGian);

    cout << "Chuyen dia " << n << " tu coc " << nguon
         << " sang coc " << dich << endl;

    thapHaNoi(n - 1, trungGian, nguon, dich);
}

int main() {
    int n;

    cout << "Nhap so luong dia: ";
    cin >> n;

    if (n <= 0) {
        cout << "So luong dia phai lon hon 0!" << endl;
        return 0;
    }

    thapHaNoi(n, 'A', 'B', 'C');

    return 0;
}
