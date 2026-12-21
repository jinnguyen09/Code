
#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

class StackManual {
private:
    vector<int> items;

public:
    void push(int item) {
        items.push_back(item);
    }

    int pop() {
        if (isEmpty()) {
            throw underflow_error("Stack rong!");
        }

        int item = items.back();
        items.pop_back();

        return item;
    }

    bool isEmpty() const {
        return items.empty();
    }
};

long long giaiThuaKhuDeQuy(int n) {
    StackManual st;

    for (int i = n; i >= 1; i--) {
        st.push(i);
    }

    long long result = 1;

    while (!st.isEmpty()) {
        result *= st.pop();
    }

    return result;
}

int main() {
    int n;

    cout << "Nhap n: ";

    if (!(cin >> n) || n < 0) {
        cout << "Du lieu khong hop le!" << endl;
        return 0;
    }

    if (n > 20) {
        cout << "n qua lon, vuot gioi han long long!" << endl;
        return 0;
    }

    cout << n << "! = "
         << giaiThuaKhuDeQuy(n) << endl;

    return 0;
}
