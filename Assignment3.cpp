#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
using namespace std;

// ============================================================
// DSA ASSIGNMENT 3
// Student: Muhammad Hasnain Raza
// Roll No: F24-0962
// System: University Laboratory Printer Queue
// ============================================================

const int RR = 62;
const int T = 6;
const int U = 2;
const int N = 8 + (RR % 5);       // 10 records
const int VIP_ID = 6299;
const int EXISTING_SEARCH_ID = 6203;
const int MISSING_SEARCH_ID = 6200;

struct Record {
    int id;
    string studentName;
    string document;
    int pages;
    int priority;
};

void displayBanner() {
    time_t now = time(nullptr);
    tm *localTime = localtime(&now);

    cout << "====================================================\n";
    cout << "          UNIVERSITY LABORATORY PRINTER QUEUE\n";
    cout << "                  DSA ASSIGNMENT 3\n";
    cout << "====================================================\n";
    cout << "Student Name : Muhammad Hasnain Raza\n";
    cout << "Roll Number  : F24-0962\n";
    cout << "Assigned U   : " << U << "\n";
    cout << "Date and Time: " << put_time(localTime, "%d-%m-%Y %I:%M:%S %p") << "\n";
    cout << "VIP Record ID: " << VIP_ID << "\n";
    cout << "====================================================\n\n";
}

void generateRecords(Record records[]) {
    string names[N] = {
        "Muhammad Hasnain Raza", "Ali Ahmed", "Usman Khan",
        "Ahmad Hassan", "Bilal Shah", "Hamza Ali",
        "Zain Abbas", "Hassan Raza", "Umar Farooq", "Saad Malik"
    };

    string documents[N] = {
        "DSA Assignment", "Programming Lab", "Lab Report",
        "Research Paper", "Lecture Slides", "Project Report",
        "Mathematics Notes", "C++ Assignment", "Database Notes",
        "Final Year Report"
    };

    int pages[N] = {5, 10, 8, 15, 12, 7, 20, 6, 9, 18};

    for (int k = 1; k <= N; k++) {
        records[k - 1].id = RR * 100 + k;
        records[k - 1].studentName = names[k - 1];
        records[k - 1].document = documents[k - 1];
        records[k - 1].pages = pages[k - 1];
        records[k - 1].priority = ((k * (U + 2) + T) % 3) + 1;
    }
}

void displayRecords(const Record records[]) {
    cout << left << setw(10) << "ID"
         << setw(26) << "Student Name"
         << setw(22) << "Document"
         << setw(8) << "Pages"
         << "Priority\n";
    cout << string(76, '-') << "\n";

    for (int i = 0; i < N; i++) {
        cout << left << setw(10) << records[i].id
             << setw(26) << records[i].studentName
             << setw(22) << records[i].document
             << setw(8) << records[i].pages
             << records[i].priority << "\n";
    }
    cout << "\nTotal records: " << N << "\n";
}

// ============================================================
// PRACTICAL 2: NORMAL QUEUE USING SINGLY LINKED LIST
// ============================================================
class Queue {
private:
    struct Node {
        Record data;
        Node* next;
        Node(const Record& r) : data(r), next(nullptr) {}
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    Queue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    void enqueue(const Record& r) {
        Node* newNode = new Node(r);
        if (rearNode == nullptr) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        count++;
        cout << "Enqueued: " << r.id << "\n";
    }

    bool dequeue(Record& removed) {
        if (frontNode == nullptr) return false;

        Node* temp = frontNode;
        removed = temp->data;
        frontNode = frontNode->next;

        if (frontNode == nullptr) rearNode = nullptr;

        delete temp;
        count--;
        return true;
    }

    bool front(Record& result) const {
        if (frontNode == nullptr) return false;
        result = frontNode->data;
        return true;
    }

    bool rear(Record& result) const {
        if (rearNode == nullptr) return false;
        result = rearNode->data;
        return true;
    }

    bool isEmpty() const { return frontNode == nullptr; }
    int size() const { return count; }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        Node* current = frontNode;
        cout << "\nNORMAL QUEUE (Front -> Rear)\n";
        while (current != nullptr) {
            cout << "ID: " << current->data.id
                 << " | Name: " << current->data.studentName
                 << " | Priority: " << current->data.priority << "\n";
            current = current->next;
        }
        cout << "Queue size: " << count << "\n";
    }

    ~Queue() {
        Record ignored;
        while (dequeue(ignored)) {}
    }

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
};

// ============================================================
// PRACTICAL 3: PRIORITY QUEUE USING SORTED LINKED LIST
// Priority 1 first; equal priorities retain FIFO order.
// ============================================================
class PriorityQueue {
private:
    struct Node {
        Record data;
        Node* next;
        Node(const Record& r) : data(r), next(nullptr) {}
    };

    Node* head;

public:
    PriorityQueue() : head(nullptr) {}

    void enqueue(const Record& r) {
        Node* newNode = new Node(r);

        // Insert before head only when strictly higher priority.
        if (head == nullptr || r.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
        } else {
            Node* current = head;

            // <= moves past equal priorities, preserving FIFO.
            while (current->next != nullptr &&
                   current->next->data.priority <= r.priority) {
                current = current->next;
            }

            newNode->next = current->next;
            current->next = newNode;
        }
    }

    bool dequeue(Record& removed) {
        if (head == nullptr) return false;
        Node* temp = head;
        removed = temp->data;
        head = head->next;
        delete temp;
        return true;
    }

    bool isEmpty() const { return head == nullptr; }

    void display() const {
        if (head == nullptr) {
            cout << "Priority Queue is empty.\n";
            return;
        }

        Node* current = head;
        cout << "ID       Priority\n";
        while (current != nullptr) {
            cout << left << setw(9) << current->data.id
                 << current->data.priority << "\n";
            current = current->next;
        }
    }

    ~PriorityQueue() {
        Record ignored;
        while (dequeue(ignored)) {}
    }

    PriorityQueue(const PriorityQueue&) = delete;
    PriorityQueue& operator=(const PriorityQueue&) = delete;
};

// ============================================================
// DEQUE: DOUBLE-ENDED QUEUE USING DOUBLY LINKED LIST
// Included because the report's final checklist mentions Deque.
// ============================================================
class Deque {
private:
    struct Node {
        Record data;
        Node* prev;
        Node* next;
        Node(const Record& r) : data(r), prev(nullptr), next(nullptr) {}
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    Deque() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    void insertFront(const Record& r) {
        Node* n = new Node(r);
        if (frontNode == nullptr) {
            frontNode = rearNode = n;
        } else {
            n->next = frontNode;
            frontNode->prev = n;
            frontNode = n;
        }
        count++;
    }

    void insertRear(const Record& r) {
        Node* n = new Node(r);
        if (rearNode == nullptr) {
            frontNode = rearNode = n;
        } else {
            rearNode->next = n;
            n->prev = rearNode;
            rearNode = n;
        }
        count++;
    }

    bool deleteFront(Record& removed) {
        if (frontNode == nullptr) return false;
        Node* temp = frontNode;
        removed = temp->data;
        frontNode = frontNode->next;

        if (frontNode != nullptr) frontNode->prev = nullptr;
        else rearNode = nullptr;

        delete temp;
        count--;
        return true;
    }

    bool deleteRear(Record& removed) {
        if (rearNode == nullptr) return false;
        Node* temp = rearNode;
        removed = temp->data;
        rearNode = rearNode->prev;

        if (rearNode != nullptr) rearNode->next = nullptr;
        else frontNode = nullptr;

        delete temp;
        count--;
        return true;
    }

    void display() const {
        Node* current = frontNode;
        cout << "Deque (Front -> Rear): ";
        while (current != nullptr) {
            cout << current->data.id;
            if (current->next != nullptr) cout << " <-> ";
            current = current->next;
        }
        cout << "\nDeque size: " << count << "\n";
    }

    ~Deque() {
        Record ignored;
        while (deleteFront(ignored)) {}
    }
};

// ============================================================
// PRACTICAL 4: LINEAR SEARCH, MANUAL SORT, BINARY SEARCH
// ============================================================
void linearSearch(const Record records[], int target) {
    int comparisons = 0;
    int foundIndex = -1;

    for (int i = 0; i < N; i++) {
        comparisons++;
        if (records[i].id == target) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex != -1)
        cout << "Linear Search: " << target << " FOUND at index "
             << foundIndex << ". Comparisons = " << comparisons << "\n";
    else
        cout << "Linear Search: " << target << " NOT FOUND. Comparisons = "
             << comparisons << "\n";
}

// Manual insertion sort by record ID; no built-in sort used.
void insertionSortByID(Record records[]) {
    for (int i = 1; i < N; i++) {
        Record key = records[i];
        int j = i - 1;

        while (j >= 0 && records[j].id > key.id) {
            records[j + 1] = records[j];
            j--;
        }
        records[j + 1] = key;
    }
}

void displaySortedIDs(const Record records[]) {
    cout << "Sorted Record IDs: ";
    for (int i = 0; i < N; i++) {
        cout << records[i].id;
        if (i != N - 1) cout << ", ";
    }
    cout << "\n";
}

void binarySearch(const Record records[], int target) {
    int low = 0;
    int high = N - 1;
    int comparisons = 0;
    int foundIndex = -1;

    cout << "\nBinary Search Trace for " << target << ":\n";
    cout << "Low\tMid\tHigh\tMid ID\n";

    while (low <= high) {
        int mid = low + (high - low) / 2;
        comparisons++;

        cout << low << "\t" << mid << "\t" << high
             << "\t" << records[mid].id << "\n";

        if (records[mid].id == target) {
            foundIndex = mid;
            break;
        } else if (records[mid].id < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    if (foundIndex != -1)
        cout << target << " FOUND at index " << foundIndex
             << ". Comparisons = " << comparisons << "\n";
    else
        cout << target << " NOT FOUND. Comparisons = " << comparisons << "\n";
}

int main() {
    Record records[N];
    displayBanner();

    // PRACTICAL 1
    cout << "========== PRACTICAL 1: RECORD GENERATION ==========\n";
    generateRecords(records);
    displayRecords(records);

    // PRACTICAL 2
    cout << "\n========== PRACTICAL 2: NORMAL QUEUE ==========\n";
    Queue q;
    for (int i = 0; i < N; i++) q.enqueue(records[i]);
    q.display();

    cout << "\n--- First Three Dequeue Operations ---\n";
    for (int i = 1; i <= 3; i++) {
        Record removed, f, r;
        if (q.dequeue(removed)) {
            cout << "\nOperation " << i << "\n";
            cout << "Dequeued ID: " << removed.id << "\n";
            if (q.front(f))
                cout << "Front ID: " << f.id << "\n";
            else
                cout << "Front: No record\n";

            if (q.rear(r))
                cout << "Rear ID: " << r.id << "\n";
            else
                cout << "Rear: No record\n";

            cout << "Current Queue Size: " << q.size() << "\n";
        }
    }
    q.display();

    cout << "\n--- Empty Queue Demonstration ---\n";
    Queue emptyQueue;
    cout << "isEmpty(): " << (emptyQueue.isEmpty() ? "Yes" : "No") << "\n";
    Record removed;
    if (!emptyQueue.dequeue(removed))
        cout << "Dequeue failed: Queue is empty. No record removed.\n";

    // PRACTICAL 3
    cout << "\n========== PRACTICAL 3: PRIORITY QUEUE ==========\n";
    PriorityQueue pq;
    for (int i = 0; i < N; i++) {
        cout << "\nInserting ID " << records[i].id
             << " with Priority " << records[i].priority << "\n";
        pq.enqueue(records[i]);
        cout << "Queue after insertion " << i + 1 << ":\n";
        pq.display();
    }

    cout << "\n--- PRIORITY QUEUE SERVING ORDER ---\n";
    while (!pq.isEmpty()) {
        Record served;
        pq.dequeue(served);
        cout << "Served ID: " << served.id
             << " | Priority: " << served.priority << "\n";
    }

    // DEQUE demonstration (also listed in report checklist)
    cout << "\n========== DEQUE DEMONSTRATION ==========\n";
    Deque dq;
    dq.insertRear(records[0]);    // 6201 at rear
    dq.insertRear(records[1]);    // 6202 at rear
    dq.insertFront(records[2]);   // 6203 at front
    dq.display();

    Record dequeRemoved;
    if (dq.deleteFront(dequeRemoved))
        cout << "Deleted from front: " << dequeRemoved.id << "\n";
    if (dq.deleteRear(dequeRemoved))
        cout << "Deleted from rear: " << dequeRemoved.id << "\n";
    dq.display();

    // PRACTICAL 4: Search original unsorted records first.
    cout << "\n========== PRACTICAL 4A: LINEAR SEARCH ==========\n";
    linearSearch(records, EXISTING_SEARCH_ID);
    linearSearch(records, MISSING_SEARCH_ID);

    // Sort a separate copy so original records remain available.
    Record sortedRecords[N];
    for (int i = 0; i < N; i++) sortedRecords[i] = records[i];
    insertionSortByID(sortedRecords);

    cout << "\n========== PRACTICAL 4B: BINARY SEARCH ==========\n";
    displaySortedIDs(sortedRecords);
    binarySearch(sortedRecords, EXISTING_SEARCH_ID);
    binarySearch(sortedRecords, MISSING_SEARCH_ID);

    cout << "\n========== PROGRAM COMPLETED ==========\n";
    return 0;
}
