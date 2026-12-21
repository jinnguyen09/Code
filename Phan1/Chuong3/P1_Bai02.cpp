#include <iostream>
#include <stdexcept>
using namespace std;

struct Node {
    int data;
    Node* next;
};

class LinkedListStack {
private:
    Node* top;

public:
    LinkedListStack() {
        top = nullptr;
    }

    LinkedListStack(const LinkedListStack&) = delete;
    LinkedListStack& operator=(const LinkedListStack&) = delete;

    bool isEmpty() {
        return top == nullptr;
    }

    void push(int x) {
        Node* p = new Node;

        p->data = x;
        p->next = top;
        top = p;
    }

    int pop() {
        if (isEmpty()) {
            throw underflow_error("Stack rong!");
        }

        Node* p = top;
        int x = p->data;

        top = top->next;
        delete p;

        return x;
    }

    int peek() {
        if (isEmpty()) {
            throw underflow_error("Stack rong!");
        }

        return top->data;
    }

    void display() {
        Node* p = top;

        while (p != nullptr) {
            cout << p->data << " ";
            p = p->next;
        }

        cout << endl;
    }

    ~LinkedListStack() {
        while (!isEmpty()) {
            pop();
        }
    }
};

int main() {
    LinkedListStack s;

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
