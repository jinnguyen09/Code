
#include <iostream>
#include <vector>
using namespace std;

void backtrack(int k, int n, vector<int>& currentList,
               vector<bool>& visited) {
    if (k > n) {
        cout << "(";
        for (int i = 0; i < n; i++) {
            cout << currentList[i];
            if (i != n - 1) {
                cout << ", ";
            }
        }
        cout << ")" << endl;
        return;
    }

    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            visited[i] = true;

            currentList.push_back(i);

            backtrack(k + 1, n, currentList, visited);

            currentList.pop_back();

            visited[i] = false;
        }
    }
}

int main() {
    int n;

    cout << "Nhap n: ";

    if (!(cin >> n) || n <= 0) {
        cout << "Du lieu khong hop le!" << endl;
        return 0;
    }

    vector<bool> visited(n + 1, false);

    vector<int> currentList;

    cout << "Cac hoan vi cua " << n << " phan tu:" << endl;

    backtrack(1, n, currentList, visited);

    return 0;
}
