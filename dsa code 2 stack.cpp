#include <iostream> 
#include <string> 
#include <cctype>   // isalnum 
using namespace std; 
// Node for singly linked list (stack) 
struct Node  
{ 
    char data; 
    Node* next; 
    Node(char d) : data(d), next(nullptr) {} 
}; 
// Stack ADT implemented using singly linked list 
class Stack  
{ 
private: 
    Node* topNode; 
public: 
    Stack() : topNode(nullptr)  
     { 
      
     } 
    ~Stack() 
    { 
        while (!isEmpty()) pop(); 
    } 
    void push(char ch)  
    { 
        Node* newNode = new Node(ch); 
        newNode->next = topNode; 
        topNode = newNode; 
    } 
    char pop() 
  { 
        if (isEmpty()) return '\0'; // caller should check isEmpty before pop ideally 
        Node* temp = topNode; 
        char val = temp->data; 
        topNode = topNode->next; 
        delete temp; 
        return val; 
    } 
    char peek() const  
   { 
        if (isEmpty()) return '\0';
         return topNode->data; 
    } 
    bool isEmpty() const  
   { 
        return topNode == nullptr; 
    } 
}; 
// Utility: precedence of operators 
int precedence(char op)  
{ 
    switch (op) 
   { 
        case '^': return 3; 
        case '*': 
        case '/': return 2; 
        case '+': 
        case '-': return 1; 
        default:  return -1; 
    } 
} 
// Utility: is operator 
bool isOperator(char ch)  
{ 
    return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^'; 
} 
// Convert infix (string) to postfix (string) 
// Assumes operands are single characters (letters/digits). If multi-digit tokens needed, 
// tokenization logic must be added. 
string infixToPostfix(const string& infix)  
 { 
    Stack st; 
    string output; 
    for (size_t i = 0; i < infix.length(); ++i)  
 { 
        char ch = infix[i]; 
        if (isspace(ch)) continue; // ignore spaces 
        // If operand, add to output 
        if (isalnum(ch)) 
        { 
            output.push_back(ch); 
        } 
        // If '(', push to stack 
        else if (ch == '(')  
       { 
            st.push(ch); 
        } 
        // If ')', pop until '(' 
        else if (ch == ')')  
             {
                while (!st.isEmpty() && st.peek() != '(') { 
                output.push_back(st.pop()); 
              } 
            if (!st.isEmpty() && st.peek() == '(') st.pop(); // pop '(' 
        } 
        // If operator 
        else if (isOperator(ch))  
        { 
            // while top of stack has same or higher precedence 
            while (!st.isEmpty() && isOperator(st.peek()))  
          { 
                char topOp = st.peek(); 
                int pTop = precedence(topOp); 
                int pCh = precedence(ch); 
 
                // '^' is right-associative 
                if ( (pTop > pCh) || (pTop == pCh && ch != '^') )  
              { 
                    output.push_back(st.pop()); 
                }  
          else  
                { 
                    break; 
                } 
            } 
            st.push(ch); 
        } 
        // any other char ignored 
    } 
 
    // Pop remaining operators 
    while (!st.isEmpty())  
    { 
        if (st.peek() == '(' || st.peek() == ')')  
       {  
          st.pop();  
         continue;  
        } 
        output.push_back(st.pop()); 
    } 
    return output; 
} 
 
// Convert infix to prefix using reverse method 
string infixToPrefix(const string& infix)  
      { 
    // 1. Reverse infix and swap '(' with ')' 
    string rev; 
    for (int i = (int)infix.length() - 1; i >= 0; --i) 
    { 
        char ch = infix[i]; 
        if (ch == '(') rev.push_back(')'); 
        else if (ch == ')') rev.push_back('('); 
        else rev.push_back(ch); 
    } 
    // 2. Convert reversed to postfix 
    string post = infixToPostfix(rev); 
    // 3. Reverse postfix -> prefix 
    string prefix; 
    for (int i = (int)post.length() - 1; i >= 0; --i) prefix.push_back(post[i]); 
    return prefix; 
} 
// Helper to show explanation 
void showMenu()  
{ 
    cout << "\n--- Expression Conversion using Stack (Linked List ADT) ---\n"; 
    cout << "1. Convert Infix to Postfix\n"; 
    cout << "2. Convert Infix to Prefix\n"; 
    cout << "3. Exit\n"; 
    cout << "Enter choice: "; 
} 
int main() 
{ 
    int choice; 
    string infix; 
    cout << "Stack ADT using Singly Linked List (Infix -> Postfix/Prefix)\n"; 
    do 
  { 
        showMenu(); 
        cin >> choice; 
        cin.ignore(); // flush newline 
        switch (choice) 
      { 
            case 1: 
                cout << "Enter infix expression (use single-letter/digit operands, e.g., a+b*(c-d)):\n"; 
                getline(cin, infix); 
                { 
                    string postfix = infixToPostfix(infix); 
                    cout << "Postfix: " << postfix << "\n"; 
                } 
                break; 
            case 2: 
                cout << "Enter infix expression (use single-letter/digit operands, e.g., a+b*(c-d)):\n"; 
                getline(cin, infix); 
                { 
                    string prefix = infixToPrefix(infix); 
                    cout << "Prefix: " << prefix << "\n"; 
                } 
 break; 
            case 3: 
                cout << "Exiting...\n"; 
                break; 
            default: 
                cout << "Invalid option. Try again.\n"; 
        } 
    } while (choice != 3); 
    return 0; 
}