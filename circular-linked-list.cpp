#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *next;
    Node *prev;

    Node(int d)
    {
        data = d;
        next = nullptr;
        prev = nullptr;
    }
};

class CircularLinkedList
{
private:
    Node *head;

public:
    CircularLinkedList()
    {
        head = nullptr;
    }

    // Add elements in sorted order
    // افزودن عناصر به صورت مرتب (صعودی)
    bool insertSorted(int d)
    {
        Node *newNode = new Node(d);

        if (head == nullptr)
        {
            newNode->next = newNode; 
            newNode->prev = newNode; 
            head = newNode;        
            return true;
        }

        // Insert at the beginning
        // درج در ابتدای لیست
        if (head->data >= d)
        {
            newNode->next = head;
            newNode->prev = head->prev;
            head->prev->next = newNode;
            head->prev = newNode;
            head = newNode;
            return true;
        }

        // Insert in the middle or end
        // درج در میانه یا انتهای لیست
        Node *current = head;
        while (current->next != head && current->next->data <= d)
        {
            current = current->next;
        }
        newNode->next = current->next;
        newNode->prev = current;
        current->next->prev = newNode;
        current->next = newNode;
        return true;
    }

    // Delete all nodes with a specific value
    // حذف تمام گره‌هایی که یک مقدار مشخص دارند (حذف تکراری‌ها)
    bool deleteDuplicates(int x)
    {
        if (head == nullptr)
        {
            cout << "List is empty" << endl;
            return false;
        }
        if (head->data == x)
        {
            if (head->next == head) 
            {
                delete head;
                head = nullptr;
                return true;
            }
            Node* temp = head;
            head->prev->next = head->next;
            head->next->prev = head->prev;
            head = head->next;
            delete temp;
        }
        
        Node *current = head->next;
        while (current != head)
        {
            if (current->data == x)
            {
                Node* temp = current;
                current->next->prev = current->prev;
                current->prev->next = current->next;
                current = current->next;
                delete temp;
            }
            else
            {
                current = current->next;
            }
        }
        return true;
    }

    // Display the circular list
    // نمایش لیست حلقوی
    void display()
    {
        if (head == nullptr)
        {
            cout << "List is empty" << endl;
            return;
        }

        cout << head->data << " <-> ";
        Node *current = head->next;

        while (current != head)
        {
            cout << current->data << " <-> ";
            current = current->next;
        }
        cout << "(back to head)" << endl;
    }

    // Reverse the circular doubly linked list
    // معکوس کردن لیست پیوندی دوطرفه حلقوی
    bool reverseList()
    {
        if (head == nullptr || head->next == head)
        {
            return true;
        }

        head = head->prev;
        Node *current = head;
        bool firstLoop = true; 

        while (current != head || firstLoop)
        {
            firstLoop = false;
            Node *temp = current->next;
            current->next = current->prev;
            current->prev = temp;

            current = current->prev;
        }
        return true;
    }

    // Josephus problem elimination (removing every second node)
    // شبیه‌سازی مسئله جوزفوس (حذف هر گره دوم تا زمانی که یک گره باقی بماند)
    bool josephusElimination()
    {
        if (head == nullptr || head->next == head)
            return false;

        Node *current = head;

        while (current->next != current)
        {
            Node* temp = current->next;
            current->next = current->next->next;
            current->next->prev = current;
            delete temp;
            current = current->next;
        }

        head = current;
        return true;
    }
};

int main()
{
    CircularLinkedList list;

    // Testing the functions
    // تست کردن توابع
    list.insertSorted(9);
    list.insertSorted(3);
    list.insertSorted(7);
    list.insertSorted(5);
    list.insertSorted(5);
    list.insertSorted(5);
    
    cout << "After Add:" << endl;
    list.display();

    list.deleteDuplicates(5);
    cout << "\nAfter DeleteTekrari (Removing 5s):" << endl;
    list.display();

    list.reverseList();
    cout << "\nAfter Reverse:" << endl;
    list.display();

    list.josephusElimination();
    cout << "\nAfter Josephus Elimination:" << endl;
    list.display();

    return 0;
}
