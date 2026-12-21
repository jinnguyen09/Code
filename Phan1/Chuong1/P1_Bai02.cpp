#include <iostream>
#include <vector>
using namespace std;

long long toHopMemo(int n, int k,
                    vector<vector<long long>>& memo) {
    if (memo[n][k] != -1) {
        return memo[n][k];
    }

    if (k == 0 || k == n) {
        memo[n][k] = 1;
        return 1;
    }

    memo[n][k] = toHopMemo(n - 1, k - 1, memo)
               + toHopMemo(n - 1, k, memo);

    return memo[n][k];
}

int main() {
    int n, k;

    cout << "Nhap n: ";
    cin >> n;

    cout << "Nhap k: ";
    cin >> k;

    if (n < 0 || k < 0 || k > n) {
        cout << "Du lieu khong hop le!" << endl;
        return 0;
    }

    vector<vector<long long>> memo(
        n + 1, vector<long long>(k + 1, -1)
    );

    cout << "C(" << n << ", " << k << ") = "
         << toHopMemo(n, k, memo) << endl;

    return 0;
}
