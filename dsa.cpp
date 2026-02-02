#include <iostream>
using namespace std;

// Node structure (Linked List)
struct Node {
    int id;
    string name;
    int marks;
    Node* next;
};

// Insert node at end
void insert(Node*& head, int id, string name, int marks) {
    Node* newNode = new Node();
    newNode->id = id;
    newNode->name = name;
    newNode->marks = marks;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        Node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
}

// Display linked list
void display(Node* head) {
    if (!head) {
        cout << "No records found.\n";
        return;
    }
    while (head) {
        cout << "ID: " << head->id
             << ", Name: " << head->name
             << ", Marks: " << head->marks << endl;
        head = head->next;
    }
}

// Convert Linked List to Array
int listToArray(Node* head, Node* arr[]) {
    int count = 0;
    while (head) {
        arr[count++] = head;
        head = head->next;
    }
    return count;
}

// Merge Sort
void merge(Node* arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    Node* L[n1];
    Node* R[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i]->marks <= R[j]->marks)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(Node* arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// Quick Sort
int partition(Node* arr[], int low, int high) {
    int pivot = arr[high]->id;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j]->id < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(Node* arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Binary Search
int binarySearch(Node* arr[], int n, int key) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid]->id == key)
            return mid;
        else if (arr[mid]->id < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// Main Function
int main() {
    Node* head = NULL;
    Node* arr[100];
    int choice, id, marks;
    string name;

    do {
        cout << "\n--- Student Record Management ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Sort by Marks (Merge Sort)\n";
        cout << "4. Sort by ID (Quick Sort)\n";
        cout << "5. Search Student by ID (Binary Search)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter ID: ";
            cin >> id;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Marks: ";
            cin >> marks;
            insert(head, id, name, marks);
            break;

        case 2:
            display(head);
            break;

        case 3: {
            int n = listToArray(head, arr);
            mergeSort(arr, 0, n - 1);
            for (int i = 0; i < n; i++)
                cout << arr[i]->id << " " << arr[i]->name << " " << arr[i]->marks << endl;
            break;
        }

        case 4: {
            int n = listToArray(head, arr);
            quickSort(arr, 0, n - 1);
            for (int i = 0; i < n; i++)
                cout << arr[i]->id << " " << arr[i]->name << " " << arr[i]->marks << endl;
            break;
        }

        case 5: {
            int n = listToArray(head, arr);
            quickSort(arr, 0, n - 1);
            cout << "Enter ID to search: ";
            cin >> id;
            int index = binarySearch(arr, n, id);
            if (index != -1)
                cout << "Found: " << arr[index]->name << " Marks: " << arr[index]->marks << endl;
            else
                cout << "Student not found.\n";
            break;
        }
        }
    } while (choice != 0);

    return 0;
}