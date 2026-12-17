#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <cctype>
using namespace std;

const int MAX_RECORDS = 12;

struct Record {
    string id;
    string name;
    string details;
    int priority;
};

string twoDigits(int n) {
    stringstream ss;
    ss << setw(2) << setfill('0') << n;
    return ss.str();
}

string serviceName(int u) {
    switch (u) {
        case 0: return "Hospital OPD Token System";
        case 1: return "Bank Counter Service System";
        case 2: return "University Laboratory Printer Queue";
        case 3: return "Food Delivery Order Management";
        case 4: return "IT Helpdesk Ticket Management";
        case 5: return "Airport Check-in Counter";
        case 6: return "Ride-Hailing Dispatch System";
        case 7: return "Pharmacy Service Counter";
        case 8: return "Library Book Request System";
        default: return "Emergency Ambulance Dispatch System";
    }
}

void showBanner(const string& name, const string& roll, int assignmentNo) {
    time_t now = time(0);
    tm *ltm = localtime(&now);

    cout << "\n========================================================\n";
    cout << "             DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                    ASSIGNMENT " << assignmentNo << "\n\n";
    cout << "Student Name : " << name << "\n";
    cout << "Roll Number  : " << roll << "\n";
    cout << "Date         : " << put_time(ltm, "%d-%m-%Y") << "\n";
    cout << "Time         : " << put_time(ltm, "%H:%M:%S") << "\n";
    cout << "========================================================\n";
}

void printRecord(const Record& r) {
    cout << "ID: " << r.id << " | Name: " << r.name
         << " | Details: " << r.details
         << " | Priority: " << r.priority << "\n";
}

// PART 1: Queue using Singly Linked List

class LinkedQueue {
    struct Node {
        Record data;
        Node* next;
        Node(const Record& r): data(r), next(NULL) {}
    };

    Node *frontNode, *rearNode;
    int count;

public:
    LinkedQueue(): frontNode(NULL), rearNode(NULL), count(0) {}

    ~LinkedQueue() {
        Record r;
        while (dequeue(r)) {}
    }

    bool isEmpty() const {
        return frontNode == NULL;
    }

    void enqueue(const Record& r) {
        Node* n = new Node(r);

        if (isEmpty())
            frontNode = rearNode = n;
        else {
            rearNode->next = n;
            rearNode = n;
        }

        count++;
    }

    bool dequeue(Record& removed) {
        if (isEmpty()) return false;

        Node* temp = frontNode;
        removed = temp->data;
        frontNode = frontNode->next;

        if (frontNode == NULL)
            rearNode = NULL;

        delete temp;
        count--;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        Node* cur = frontNode;
        while (cur) {
            printRecord(cur->data);
            cur = cur->next;
        }
    }

    void showEnds() const {
        if (isEmpty()) {
            cout << "Queue is empty; no front or rear. Size: 0\n";
            return;
        }

        cout << "Front: " << frontNode->data.id
             << " | Rear: " << rearNode->data.id
             << " | Size: " << count << "\n";
    }
};

// PART 2: Priority Queue using Sorted Linked List

class PriorityQueue {
    struct Node {
        Record data;
        Node* next;
        Node(const Record& r): data(r), next(NULL) {}
    };

    Node* head;

public:
    PriorityQueue(): head(NULL) {}

    ~PriorityQueue() {
        Record r;
        while (serve(r)) {}
    }

    void insert(const Record& r) {
        Node* n = new Node(r);

        if (head == NULL || r.priority < head->data.priority) {
            n->next = head;
            head = n;
        }
        else {
            Node* cur = head;

            while (cur->next &&
                   cur->next->data.priority <= r.priority)
                cur = cur->next;

            n->next = cur->next;
            cur->next = n;
        }
    }

    bool serve(Record& r) {
        if (!head) return false;

        Node* temp = head;
        r = temp->data;
        head = head->next;

        delete temp;
        return true;
    }

    void display() const {
        if (!head) {
            cout << "Priority queue is empty.\n";
            return;
        }

        Node* cur = head;

        while (cur) {
            printRecord(cur->data);
            cur = cur->next;
        }
    }
};

// PART 3: Deque using Doubly Linked List

class Deque {
    struct Node {
        Record data;
        Node *prev, *next;

        Node(const Record& r):
            data(r), prev(NULL), next(NULL) {}
    };

    Node *frontNode, *rearNode;

public:
    Deque(): frontNode(NULL), rearNode(NULL) {}

    ~Deque() {
        while (frontNode) {
            Node* t = frontNode;
            frontNode = frontNode->next;
            delete t;
        }
    }

    bool isEmpty() const {
        return frontNode == NULL;
    }

    void insertFront(const Record& r) {
        Node* n = new Node(r);

        if (isEmpty())
            frontNode = rearNode = n;
        else {
            n->next = frontNode;
            frontNode->prev = n;
            frontNode = n;
        }
    }

    void insertRear(const Record& r) {
        Node* n = new Node(r);

        if (isEmpty())
            frontNode = rearNode = n;
        else {
            n->prev = rearNode;
            rearNode->next = n;
            rearNode = n;
        }
    }

    bool deleteFront(Record& r) {
        if (isEmpty()) return false;

        Node* t = frontNode;
        r = t->data;
        frontNode = frontNode->next;

        if (frontNode)
            frontNode->prev = NULL;
        else
            rearNode = NULL;

        delete t;
        return true;
    }

    bool deleteRear(Record& r) {
        if (isEmpty()) return false;

        Node* t = rearNode;
        r = t->data;
        rearNode = rearNode->prev;

        if (rearNode)
            rearNode->next = NULL;
        else
            frontNode = NULL;

        delete t;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }

        Node* cur = frontNode;

        while (cur) {
            printRecord(cur->data);
            cur = cur->next;
        }
    }
};

// PART 4: Searching and Sorting

void bubbleSortByID(Record a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j].id > a[j + 1].id) {
                Record t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
        }
    }
}

int linearSearch(const Record a[], int n,
                 const string& target, int& comparisons) {
    comparisons = 0;

    for (int i = 0; i < n; i++) {
        comparisons++;

        if (a[i].id == target)
            return i;
    }

    return -1;
}

int binarySearch(const Record a[], int n,
                 const string& target, int& comparisons) {
    int low = 0, high = n - 1;
    comparisons = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        cout << "low=" << low << " (" << a[low].id
             << ") mid=" << mid << " (" << a[mid].id
             << ") high=" << high << " (" << a[high].id
             << ")\n";

        comparisons++;

        if (a[mid].id == target)
            return mid;

        if (a[mid].id < target)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

// MAIN FUNCTION

int main() {
    string studentName, rollNumber;

    cout << "Enter your full name: ";
    getline(cin, studentName);

    cout << "Enter your complete university roll number: ";
    getline(cin, rollNumber);

    if (rollNumber.length() < 2 ||
        !isdigit(rollNumber[rollNumber.length()-1]) ||
        !isdigit(rollNumber[rollNumber.length()-2])) {

        cout << "Invalid roll number. It must end with at least two digits.\n";
        return 1;
    }

    string rrText = rollNumber.substr(rollNumber.length() - 2);

    int RR = (rrText[0]-'0')*10 + (rrText[1]-'0');
    int T = RR / 10;
    int U = RR % 10;
    int N = 8 + (RR % 5);

    showBanner(studentName, rollNumber, 3);

    cout << "Assigned system: " << serviceName(U) << "\n";
    cout << "RR=" << rrText << ", T=" << T
         << ", U=" << U << ", N=" << N << "\n";

    cout << "Priority formula: ((k * (U + 2) + T) mod 3) + 1\n\n";

    Record records[MAX_RECORDS];

    for (int i = 1; i <= N; i++) {
        records[i-1].id = rrText + twoDigits(i);

        records[i-1].name =
            (i == 1 ? studentName : "Customer " + twoDigits(i));

        records[i-1].priority =
            ((i * (U + 2) + T) % 3) + 1;

        cout << "Enter relevant details for "
             << records[i-1].name
             << " (e.g. issue/order/token): ";

        getline(cin, records[i-1].details);

        if (records[i-1].details.empty())
            records[i-1].details = "General service request";
    }

    Record vip;
    vip.id = rrText + "99";
    vip.name = "VIP Customer";
    vip.details = "VIP service request";
    vip.priority = 1;

    // PART 1: QUEUE

    cout << "\n========== PART 1: LINKED-LIST QUEUE ==========\n";

    LinkedQueue q;

    for (int i = 0; i < N; i++)
        q.enqueue(records[i]);

    cout << "Complete queue (FIFO):\n";
    q.display();

    for (int i = 0; i < 3; i++) {
        Record removed;

        if (q.dequeue(removed)) {
            cout << "\nDequeued: ";
            printRecord(removed);
            q.showEnds();
        }
    }

    cout << "\nQueue after three dequeues:\n";
    q.display();

    cout << "Empty-queue demonstration:\n";

    LinkedQueue emptyQ;
    Record temp;

    if (!emptyQ.dequeue(temp))
        cout << "Dequeue failed safely: queue is empty.\n";

    // PART 2: PRIORITY QUEUE

    cout << "\n========== PART 2: PRIORITY QUEUE ==========\n";

    PriorityQueue pq;

    for (int i = 0; i < N; i++) {
        pq.insert(records[i]);

        cout << "After inserting " << records[i].id << ":\n";
        pq.display();
    }

    cout << "\nServing order (priority 1, then 2, then 3):\n";

    while (pq.serve(temp))
        printRecord(temp);

    // PART 3: DEQUE

    cout << "\n========== PART 3: DEQUE ==========\n";

    Deque dq;

    for (int i = 0; i < N; i++)
        dq.insertRear(records[i]);

    cout << "After inserting all original records:\n";
    dq.display();

    dq.insertFront(vip);

    cout << "\nAfter inserting VIP at front:\n";
    dq.display();

    if (dq.deleteRear(temp)) {
        cout << "\nAfter deleting rear record (" << temp.id << "):\n";
        dq.display();
    }

    if (dq.deleteFront(temp)) {
        cout << "\nAfter deleting front record (" << temp.id << "):\n";
        dq.display();
    }

    dq.insertRear(vip);

    cout << "\nAfter inserting VIP at rear:\n";
    dq.display();

    if (dq.deleteRear(temp)) {
        cout << "\nAfter deleting rear record (" << temp.id << "):\n";
        dq.display();
    }

    // PART 4A: LINEAR SEARCH

    cout << "\n========== PART 4A: LINEAR SEARCH ==========\n";

    string existingID = rrText + twoDigits((RR % N) + 1);
    string missingID = rrText + "00";

    int comparisons = 0;

    int pos = linearSearch(records, N, existingID, comparisons);

    cout << "Search " << existingID << ": "
         << (pos >= 0 ? "FOUND" : "NOT FOUND")
         << " | Comparisons: " << comparisons << "\n";

    pos = linearSearch(records, N, missingID, comparisons);

    cout << "Search " << missingID << ": "
         << (pos >= 0 ? "FOUND" : "NOT FOUND")
         << " | Comparisons: " << comparisons << "\n";

    // PART 4B: BINARY SEARCH

    cout << "\n========== PART 4B: BINARY SEARCH ==========\n";

    Record sorted[MAX_RECORDS];

    for (int i = 0; i < N; i++)
        sorted[i] = records[i];

    bubbleSortByID(sorted, N);

    cout << "Records sorted by ID:\n";

    for (int i = 0; i < N; i++)
        printRecord(sorted[i]);

    cout << "\nBinary search for existing ID "
         << existingID << ":\n";

    pos = binarySearch(sorted, N, existingID, comparisons);

    cout << (pos >= 0 ? "FOUND" : "NOT FOUND")
         << " | Comparisons: " << comparisons << "\n";

    cout << "\nBinary search for missing ID "
         << missingID << ":\n";

    pos = binarySearch(sorted, N, missingID, comparisons);

    cout << (pos >= 0 ? "FOUND" : "NOT FOUND")
         << " | Comparisons: " << comparisons << "\n";

    cout << "\n========== ASSIGNMENT 3 COMPLETED ==========\n";

    cout << "Draw the priority queue diagram by hand after first four insertions.\n";
    cout << "Capture your own full-screen execution screenshots.\n";

    return 0;
}
