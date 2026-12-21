#include <iostream>
#include <stdexcept>
using namespace std;

const int MAX = 100;

class ArrayStack {
private:
    int data[MAX];
    int top;

public:
    ArrayStack() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == MAX - 1;
    }

    void push(int x) {
        if (isFull()) {
            throw overflow_error("Stack day!");
        }

        data[++top] = x;
    }

    int pop() {
        if (isEmpty()) {
            throw underflow_error("Stack rong!");
        }

        return data[top--];
    }

    int peek() {
        if (isEmpty()) {
            throw underflow_error("Stack rong!");
        }

        return data[top];
    }

    void display() {
        for (int i = top; i >= 0; i--) {
            cout << data[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    ArrayStack s;

    s.push(10);
    s.push(20);
    s.push(30);

    cout << "Ngan xep: ";
    s.display();

    cout << "Phan tu lay ra: " << s.pop() << endl;
    cout << "Phan tu dinh: " << s.peek() << endl;

    cout << "Ngan xep sau khi Pop: ";
    s.display();

    return 0;
}
