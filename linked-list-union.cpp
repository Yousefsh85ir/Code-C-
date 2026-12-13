#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *next;
    Node(int d)
    {
        data = d;
        next = nullptr;
    }
};

class LinkedList
{
private:
    Node *head;

public:
    LinkedList()
    {
        head = nullptr;
    }
    
    // Add a new node to the end of the list
    // افزودن یک گره جدید به انتهای لیست
    bool add(int x)
    {
        Node *newNode = new Node(x);
        if (head == nullptr)
        {
            head = newNode;
            return true;
        }
        Node *current = head;
        while (current->next != nullptr)
        {
            current = current->next;
        }
        current->next = newNode;
        return true;
    }
    
    // Merge two lists and remove duplicates (Union)
    // ادغام دو لیست و حذف عناصر تکراری (اجتماع)
    void mergeAndRemoveDuplicates(LinkedList &list1, LinkedList &list2, LinkedList &resultList) 
    {
        // Copy list 1 to result
        Node *current1 = list1.head;
        while (current1 != nullptr)
        {
            resultList.add(current1->data);
            current1 = current1->next;
        }

        // Copy list 2 to result
        Node *current2 = list2.head;
        while (current2 != nullptr)
        {
            resultList.add(current2->data);
            current2 = current2->next;
        }

        // Remove duplicates from the result list
        Node *current = resultList.head;
        while (current != nullptr)
        {
            Node *n = current;
            while (n->next != nullptr)
            {
                if (n->next->data == current->data)
                {
                    Node *temp = n->next;
                    n->next = n->next->next;
                    delete temp; // Free the memory of the duplicate node
                }
                else
                {
                    n = n->next;
                }
            }
            current = current->next;
        }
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
            cout << current->data << " -> ";
            current = current->next;
        }
        cout << "nullptr" << endl;
    }
};

int main()
{
    LinkedList list1;
    list1.add(5);
    list1.add(10);
    list1.add(15);
    list1.add(20);
    list1.add(25);
    list1.add(5); // Duplicate
    cout << "List 1: ";
    list1.display();

    LinkedList list2;
    list2.add(5);
    list2.add(10);
    list2.add(15);
    list2.add(30);
    list2.add(35);
    cout << "List 2: ";
    list2.display();

    LinkedList resultList;
    LinkedList operation;
    operation.mergeAndRemoveDuplicates(list1, list2, resultList);
    
    cout << "Merged List (Union without duplicates): ";
    resultList.display();
    
    return 0;
}
