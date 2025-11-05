#include <iostream> 
#include <cstring>  // for strcmp 
#include <cstdlib>  // for malloc, realloc, free 
using namespace std; 
 
struct Student  
{ 
    int id; 
    char name[50]; 
    float cgpa; 
}; 
 
// Function to display students 
void display(Student* students, int n)  
{ 
    cout << "\nID\tName\tCGPA\n"; 
    for (int i = 0; i < n; i++) { 
        cout << students[i].id << "\t" << students[i].name << "\t" << students[i].cgpa << endl; 
    } 
} 
// Linear Search 
int linearSearch(Student* students, int n, int key) 
{ 
    for (int i = 0; i < n; i++) 
   { 
        if (students[i].id == key) 
            return i; 
    } 
    return -1; 
} 
// Binary Search (requires sorted IDs) 
int binarySearch(Student* students, int n, int key)  
{ 
    int low = 0, high = n - 1, mid; 
    while (low <= high) { 
        mid = (low + high) / 2; 
        if (students[mid].id == key) 
            return mid; 
        else if (students[mid].id < key) 
            low = mid + 1; 
        else 
            high = mid - 1; 
    } 
    return -1; 
} 
// Bubble Sort by CGPA 
void bubbleSortByCGPA(Student* students, int n, bool ascending = true) 
{ 
    for (int i = 0; i < n - 1; i++)  
{ 
        for (int j = 0; j < n - i - 1; j++)  
{ 
            if ((ascending && students[j].cgpa > students[j + 1].cgpa) || 
                (!ascending && students[j].cgpa < students[j + 1].cgpa))  
{ 
                Student temp = students[j]; 
                students[j] = students[j + 1]; 
                students[j + 1] = temp; 
            } 
        } 
    } 
} 
// Selection Sort by Name 
void selectionSortByName(Student* students, int n)  
{ 
    for (int i = 0; i < n - 1; i++)  
    { 
        int min = i; 
        for (int j = i + 1; j < n; j++) 
        { 
            if (strcmp(students[j].name, students[min].name) < 0) 
                min = j; 
        } 
        Student temp = students[i]; 
        students[i] = students[min]; 
        students[min] = temp; 
    } 
} 
int main()  
 { 
    int n, choice, key, pos; 
    Student* students; 
    cout << "Enter initial number of students: "; 
    cin >> n; 
 
    // Dynamic allocation 
    students = (Student*)malloc(n * sizeof(Student)); 
    for (int i = 0; i < n; i++)  
    { 
        cout << "\nEnter ID, Name, CGPA for student " << i + 1 << ": "; 
        cin >> students[i].id >> students[i].name >> students[i].cgpa; 
    } 
 
    // Menu-driven program 
    do  
          {
            cout << "\n\n--- Student Database Menu ---"; 
        cout << "\n1. Display Students"; 
        cout << "\n2. Add New Student (realloc)"; 
        cout << "\n3. Linear Search by ID"; 
        cout << "\n4. Binary Search by ID (requires sorted IDs)"; 
        cout << "\n5. Sort by CGPA (Bubble Sort)"; 
        cout << "\n6. Sort by Name (Selection Sort)"; 
        cout << "\n7. Exit"; 
        cout << "\nEnter choice: "; 
        cin >> choice; 
        switch (choice) 
         { 
        case 1: 
            display(students, n); 
            break; 
        case 2: 
           { 
            int addCount; 
            cout << "How many new students do you want to add? "; 
            cin >> addCount; 
            // Reallocate memory 
            students = (Student*)realloc(students, (n + addCount) * sizeof(Student)); 
            for (int i = n; i < n + addCount; i++)  
           { 
                cout << "\nEnter ID, Name, CGPA for student " << i + 1 << ": "; 
                cin >> students[i].id >> students[i].name >> students[i].cgpa; 
            } 
            n += addCount; 
            cout << "\nStudents added successfully!\n"; 
            break; 
          } 
        case 3: 
            cout << "Enter student ID to search (Linear): "; 
            cin >> key; 
            pos = linearSearch(students, n, key); 
            if (pos != -1) 
                cout << "Found at position " << pos + 1 << " (Linear)\n"; 
            else 
                cout << "Not Found (Linear)\n"; 
            break; 
        case 4: 
            cout << "Enter student ID to search (Binary): "; 
            cin >> key; 
            pos = binarySearch(students, n, key); 
            if (pos != -1) 
                cout << "Found at position " << pos + 1 << " (Binary)\n"; 
            else 
                cout << "Not Found (Binary)\n"; 
            break; 
case 5: 
            bubbleSortByCGPA(students, n, true); 
            cout << "\nStudents Sorted by CGPA (Ascending):"; 
            display(students, n); 
            break; 
        case 6: 
            selectionSortByName(students, n); 
            cout << "\nStudents Sorted by Name (Alphabetical):"; 
            display(students, n); 
            break; 
        case 7: 
            cout << "Exiting program...\n"; 
            break; 
        default: 
            cout << "Invalid choice! Try again.\n"; 
        } 
    } while (choice != 7); 
    free(students); 
    return 0; 
} 