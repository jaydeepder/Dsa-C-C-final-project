#include <iostream>
using namespace std;

struct Student {
    int roll;
    string name;
    int marks;
    Student* next;
};

Student* head = NULL;

void addStudent(int r, string n, int m) {
    Student* newNode = new Student();
    newNode->roll = r;
    newNode->name = n;
    newNode->marks = m;
    newNode->next = head;
    head = newNode;
}

void display() {
    Student* temp = head;
    while (temp != NULL) {
        cout << temp->roll << " " << temp->name << " " << temp->marks << endl;
        temp = temp->next;
    }
}

int countNodes() {
    int c = 0;
    Student* temp = head;
    while (temp) { c++; temp = temp->next; }
    return c;
}

void toArray(Student* arr[]) {
    Student* temp = head;
    int i = 0;
    while (temp) {
        arr[i++] = temp;
        temp = temp->next;
    }
}

void merge(Student* arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    Student* L[n1];
    Student* R[n2];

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

void mergeSort(Student* arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int binarySearch(Student* arr[], int n, int key) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (arr[mid]->roll == key) return mid;
        else if (arr[mid]->roll < key) l = mid + 1;
        else r = mid - 1;
    }
    return -1;
}

int main() {
    addStudent(101, "Asha", 78);
    addStudent(102, "Kiran", 88);
    addStudent(103, "Neha", 65);

    cout << "Original List:\n";
    display();

    int n = countNodes();
    Student* arr[n];
    toArray(arr);

    mergeSort(arr, 0, n - 1);

    cout << "\nSorted by Marks:\n";
    for (int i = 0; i < n; i++)
        cout << arr[i]->roll << " " << arr[i]->name << " " << arr[i]->marks << endl;

    int key = 102;
    int res = binarySearch(arr, n, key);
    if (res != -1)
        cout << "\nStudent Found: " << arr[res]->name << endl;
    else
        cout << "Student Not Found";

    return 0;
}
