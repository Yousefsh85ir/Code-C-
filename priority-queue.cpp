#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    int priority;
    Node *next;

    Node(int d, int p)
    {
        data = d;
        priority = p;
        next = nullptr;
    }
};

class PriorityQueue
{
private:
    Node *head;

public:
    PriorityQueue() 
    { 
        head = nullptr; 
    }

    // Add element based on priority (Higher priority comes first)
    // افزودن عنصر بر اساس اولویت (اولویت بالاتر جلوتر قرار می‌گیرد)
    bool add(int d, int p)
    {
        Node *newNode = new Node(d, p);
        
        // If list is empty or new node has higher priority than head
        if (head == nullptr || head->priority < p)
        {
            newNode->next = head;
            head = newNode;
            return true;
        }
        
        // Traverse to find the correct position
        Node *current = head;
        while (current->next != nullptr && current->next->priority >= p)
        {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
        return true;
    }

    // Delete a node based on its priority
    // حذف یک گره بر اساس اولویت آن
    bool deleteByPriority(int p)
    {
        if (head == nullptr)
        {
            cout << "List is empty" << endl;
            return false;
        }

        // If head is the one to be deleted
        if (head->priority == p)
        {
            Node *temp = head;
            head = head->next;
            delete temp; // Free memory
            return true;
        }

        // Search in the rest of the list
        Node *current = head;
        while (current->next != nullptr)
        {
            if (current->next->priority == p)
            {
                Node *temp = current->next;
                current->next = current->next->next;
                delete temp; // Free memory
                return true;
            }
            current = current->next;
        }

        cout << "Priority " << p << " not found." << endl;
        return false;
    }

    // Display the list
    // نمایش لیست
    void display()
    {
        if (head == nullptr)
        {
            cout << "List is empty" << endl;
            return;
        }

        Node *current = head;
        while (current != nullptr)
        {
            cout << "(" << current->data << ", " << current->priority << ") -> ";
            current = current->next;
        }
        cout << "nullptr" << endl;
    }
};

int main()
{
    PriorityQueue pq;
    
    // Testing insertions
    pq.add(6, 1);
    pq.add(3, 2);
    pq.add(8, 3);
    pq.add(5, 4);
    pq.add(0, 5);
    pq.add(4, 6);

    cout << "Initial Display:" << endl;
    pq.display();

    // Testing deletions
    cout << "\nDelete priority 5:" << endl;
    pq.deleteByPriority(5);
    pq.display();

    cout << "\nDelete priority 3:" << endl;
    pq.deleteByPriority(3);
    pq.display();

    return 0;
}
