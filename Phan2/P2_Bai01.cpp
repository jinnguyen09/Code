
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Node {
    string customerId;
    int serviceTime;
    long long waitingTime;
    Node* next;

    Node(string id, int time) {
        customerId = id;
        serviceTime = time;
        waitingTime = 0;
        next = nullptr;
    }
};

class SinglyLinkedListQueue {
private:
    Node* head;
    Node* tail;
    int count;

public:
    SinglyLinkedListQueue() {
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    SinglyLinkedListQueue(
        const SinglyLinkedListQueue&) = delete;

    SinglyLinkedListQueue& operator=(
        const SinglyLinkedListQueue&) = delete;

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return count;
    }

    Node* search(const string& id) const {
        Node* current = head;

        while (current != nullptr) {
            if (current->customerId == id)
                return current;

            current = current->next;
        }

        return nullptr;
    }

    bool append(string id, int serviceTime) {
        if (id.empty() || serviceTime <= 0)
            return false;

        if (search(id) != nullptr)
            return false;

        Node* newNode = new Node(id, serviceTime);

        if (isEmpty()) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }

        count++;
        return true;
    }

    bool remove(const string& id) {
        Node* current = head;
        Node* previous = nullptr;

        while (current != nullptr &&
               current->customerId != id) {
            previous = current;
            current = current->next;
        }

        if (current == nullptr)
            return false;

        if (current == head) {
            head = head->next;
        } else {
            previous->next = current->next;
        }

        if (current == tail)
            tail = previous;

        delete current;
        count--;

        if (count == 0)
            head = tail = nullptr;

        return true;
    }

    void sortByServiceTime() {
        if (head == nullptr || head->next == nullptr)
            return;

        Node* sortedHead = nullptr;
        Node* current = head;

        while (current != nullptr) {
            Node* nextNode = current->next;

            if (sortedHead == nullptr ||
                current->serviceTime <
                sortedHead->serviceTime) {

                current->next = sortedHead;
                sortedHead = current;

            } else {
                Node* p = sortedHead;

                while (p->next != nullptr &&
                       p->next->serviceTime <=
                       current->serviceTime) {
                    p = p->next;
                }

                current->next = p->next;
                p->next = current;
            }

            current = nextNode;
        }

        head = sortedHead;
        tail = head;

        while (tail->next != nullptr)
            tail = tail->next;
    }

    long long calculateWaitingTimes() {
        Node* current = head;

        long long accumulated = 0;
        long long totalWait = 0;

        while (current != nullptr) {
            current->waitingTime = accumulated;

            totalWait += current->waitingTime;
            accumulated += current->serviceTime;

            current = current->next;
        }

        return totalWait;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Hang cho rong!\n";
            return;
        }

        cout << left
             << setw(8) << "STT"
             << setw(15) << "Ma KH"
             << setw(22) << "TG phuc vu (phut)"
             << setw(20) << "TG cho (phut)"
             << endl;

        cout << string(65, '-') << endl;

        Node* current = head;
        int index = 1;

        while (current != nullptr) {
            cout << left
                 << setw(8) << index++
                 << setw(15) << current->customerId
                 << setw(22) << current->serviceTime
                 << setw(20) << current->waitingTime
                 << endl;

            current = current->next;
        }

        cout << string(65, '-') << endl;
    }

    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }

        tail = nullptr;
        count = 0;
    }

    ~SinglyLinkedListQueue() {
        clear();
    }
};

int main() {
    SinglyLinkedListQueue queue;
    int n;

    cout << "========================================\n";
    cout << "   BAI TOAN XEP HANG CHO IT NHAT\n";
    cout << "========================================\n";

    cout << "Nhap so luong khach hang: ";

    if (!(cin >> n) || n < 0) {
        cout << "So luong khach hang khong hop le!\n";
        return 1;
    }

    for (int i = 0; i < n; ) {
        string id;
        int serviceTime;

        cout << "\nKhach hang thu " << i + 1 << ":\n";

        cout << "Nhap ma khach hang: ";
        cin >> id;

        cout << "Nhap thoi gian phuc vu: ";

        if (!(cin >> serviceTime)) {
            cout << "Du lieu khong hop le!\n";
            return 1;
        }

        if (queue.append(id, serviceTime)) {
            i++;
        } else {
            cout << "Ma bi trung hoac thoi gian "
                 << "phuc vu khong hop le!\n";
            cout << "Vui long nhap lai.\n";
        }
    }

    long long before = queue.calculateWaitingTimes();

    cout << "\n--- DANH SACH BAN DAU ---\n";
    queue.display();

    cout << "Tong thoi gian cho: "
         << before << " phut\n";

    queue.sortByServiceTime();

    long long after = queue.calculateWaitingTimes();

    cout << "\n--- DANH SACH TOI UU ---\n";
    queue.display();

    double average = 0;
    double improvement = 0;

    if (queue.size() > 0) {
        average = static_cast<double>(after)
                  / queue.size();
    }

    if (before > 0) {
        improvement =
            static_cast<double>(before - after)
            / before * 100;
    }

    cout << fixed << setprecision(2);

    cout << "\n--- KET QUA TOI UU ---\n";

    cout << "So luong khach hang: "
         << queue.size() << endl;

    cout << "Tong TG cho ban dau: "
         << before << " phut\n";

    cout << "Tong TG cho toi uu: "
         << after << " phut\n";

    cout << "TG cho trung binh: "
         << average << " phut\n";

    cout << "TG cho tiet kiem: "
         << before - after << " phut\n";

    cout << "Ty le giam TG cho: "
         << improvement << "%\n";

    return 0;
}
