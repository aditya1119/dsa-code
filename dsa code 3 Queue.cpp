 
#include <iostream> 
using namespace std; 
#define SIZE 5 // Fixed size of circular queue 
class CircularQueue  
{ 
private: 
    int queue[SIZE]; 
    int front, rear; 
public: 
    CircularQueue() 
    { 
        front = rear = -1; 
    } 
    bool isFull()  
    { 
        return ( (rear + 1) % SIZE == front ); 
    } 
    bool isEmpty() 
    { 
        return (front == -1); 
    } 
    void enqueue(int value)  
       { 
        if (isFull()) 
         { 
            cout << "Queue Overflow! Cannot insert " << value << endl; 
            return; 
        } 
        rear = (rear + 1) % SIZE; 
        queue[rear] = value; 
        if (front == -1) front = rear; 
        cout << "Inserted: " << value << endl; 
    } 
    void dequeue()  
      { 
        if (isEmpty())  
         { 
            cout << "Queue Underflow! Nothing to delete." << endl; 
            return; 
        }
          int deleted = queue[front]; 
        if (front == rear)  
        { // Only one element 
            front = rear = -1; 
        }  
       else  
          { 
            front = (front + 1) % SIZE; 
          } 
        cout << "Deleted: " << deleted << endl; 
    } 
    void display()  
       { 
        if (isEmpty())  
          { 
            cout << "Queue is empty!" << endl; 
            return; 
          } 
        cout << "Queue elements: "; 
        int i = front; 
        while (true) 
        { 
            cout << queue[i] << " "; 
            if (i == rear) break; 
            i = (i + 1) % SIZE; 
        } 
        cout << endl; 
    } 
}; 
int main()  
    { 
    CircularQueue cq; 
    int choice, value; 
    do  
     { 
        cout << "\n--- Circular Queue Menu ---\n"; 
        cout << "1. Enqueue\n2. Dequeue\n3. Display\n4. Exit\n"; 
        cout << "Enter your choice: "; 
        cin >> choice; 
        switch(choice)  
        { 
            case 1: 
                cout << "Enter value to insert: "; 
                cin >> value; 
                cq.enqueue(value); 
                break; 
            case 2: 
                cq.dequeue(); 
                break; 
case 3: 
                cq.display(); 
                break; 
            case 4: 
                cout << "Exiting...\n"; 
                break; 
            default: 
                cout << "Invalid choice! Try again.\n"; 
        } 
    } while(choice != 4); 
    return 0; 
}