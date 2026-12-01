#include <iostream>

using namespace std;


//Task1
struct NodeQ
{
    int value = 0;
    NodeQ* next = nullptr;
};


class ListQ
{
    NodeQ* head = nullptr;
    NodeQ* tail = nullptr;
public:
    ListQ() {};

    ~ListQ()
    {
        NodeQ* current = head;

        while (current != nullptr)
        {
            NodeQ* nextNode = current->next;
            delete current;
            current = nextNode;
        }

        head = tail = nullptr;
    }

    void addToTail(int value)
    {
        NodeQ* newNode = new NodeQ;
        newNode->value = value;

        if (!head)
        {
            head = tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }

    }
    
    void addToHead(int value)
    {
        NodeQ* newNode = new NodeQ;
        newNode->value = value;
        newNode->next = head;

        if (!head)
            head = tail = newNode;
        else
            head = newNode;
       
    }


    int getLength() const
    {
        NodeQ* currentNode = head;
        int length = 0;
        while (currentNode != nullptr)
        {
            currentNode = currentNode->next;
            length++;
        }

        return length;

    }
    
    
    void show(int position)
    {
        if (position >= getLength() || position < 0 || !head)
            return;
        NodeQ* currentNode = head;
        int index = 0;
        while (index < position)
        {
            index++;
            currentNode = currentNode->next;
        }

        cout << currentNode->value;

    }

    void insertAt(int position,int value)
    {
        if (position < 0)
            return;

        if (position == 0)
        {
            addToHead(value);
            return;
        }

        if (position >= getLength())
        {
            addToTail(value);
            return;
        }

        int index = 0;
        NodeQ* nodeBefore = head;
        NodeQ* newNode = new NodeQ;
        newNode->value = value;

        while (index < position - 1)
        {
            nodeBefore = nodeBefore->next;
            index++;
        }

        newNode->next = nodeBefore->next;
        nodeBefore->next = newNode;

    }


    void removeAt(int position)
    {
        if (position >= getLength() || position < 0 || !head) return;
        NodeQ* currentNode = head;
        int index = 0;
        if (position == 0)
        {
            head = currentNode->next;

            if (!head)
                tail = nullptr;

            delete currentNode;
            return;
        }

        while (index < position - 1)
        {
            index++;
            currentNode = currentNode->next;
        }
        NodeQ* nodeToDelete = currentNode->next;
        if (tail == nodeToDelete)
        {
            tail = currentNode;
        }
        currentNode->next = nodeToDelete->next;
        delete nodeToDelete;
            
        if (!head)
            head = tail = nullptr;



    }

    void removeObj(int value)
    {
        bool isExist = false;

        NodeQ* currentNode = head;
        int position = 0;

        while (currentNode != nullptr)
        {
            if (currentNode->value == value)
            {
                isExist = true;
                break;
            }
            currentNode = currentNode->next;
            position++;
                
        }

        if (!isExist)
            return;

        removeAt(position);
    }
    
    // Task 2
    NodeQ* clone()
    {
        NodeQ* newHead = nullptr;
        NodeQ* newTail = nullptr;

        NodeQ* current = head;

        while(current != nullptr)
        {
            NodeQ* copy = new NodeQ;
            copy->next = nullptr;
            copy->value = current->value;

            if (newHead == nullptr)
            {
                newHead = copy;
                newTail = copy;
            }
            else
            {
                newTail->next = copy;
                newTail = copy;
            }
            current = current->next;
        }
        return newHead;
    }

    NodeQ* operator+(ListQ& other)
    {
        NodeQ* newHead = nullptr;
        NodeQ* newTail = nullptr;

        NodeQ* current = head;

        while (current != nullptr)
        {
            NodeQ* copy = new NodeQ;
            copy->next = nullptr;
            copy->value = current->value;

            if (newHead == nullptr)
            {
                newHead = copy;
                newTail = copy;
            }
            else
            {
                newTail->next = copy;
                newTail = copy;
            }
            current = current->next;
        }

        current = other.head;
  
        while (current != nullptr)
        {
            NodeQ* copy = new NodeQ;
            copy->next = nullptr;
            copy->value = current->value;

            if (newHead == nullptr)
            {
                newHead = copy;
                newTail = copy;
            }
            else
            {
                newTail->next = copy;
                newTail = copy;
            }
            current = current->next;
        }

        return newHead;
    }

    NodeQ* operator*(ListQ& other)
    {
        NodeQ* newHead = nullptr;
        NodeQ* newTail = nullptr;

        NodeQ* current = head;

        while (current != nullptr)
        {
            NodeQ* search = other.head;

            while (search != nullptr)
            {
                if (current->value == search->value)
                {
                    NodeQ* copy = new NodeQ;
                    copy->value = current->value;
                    copy->next = nullptr;

                    if (newHead == nullptr)
                    {
                        newHead = copy;
                        newTail = copy;
                    }
                    else
                    {
                        newTail->next = copy;
                        newTail = copy;
                    }

                    break;
                }

                search = search->next;
            }

            current = current->next;
        }

        return newHead;
    }

};

void ShowQ(ListQ& list, int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << "[" << i << "]: ";
        list.show(i);
        cout << endl;
    }
}

int main()
{
    ListQ list;

    list.addToTail(10);
    list.addToTail(20);
    list.addToTail(30);
    list.addToTail(40);

    cout << "Initial list:" << endl;
    ShowQ(list, list.getLength());


    cout << "\n=== Show ===" << endl;

    cout << "Element at position 2: ";
    list.show(2);

    cout << "\nElement at position 0: ";
    list.show(0);


    cout << "\n\n=== InsertAt ===" << endl;

    cout << "Insert 15 at position 1:" << endl;
    list.insertAt(1, 15);
    ShowQ(list, list.getLength());


    cout << "\n=== RemoveObj ===" << endl;

    cout << "Remove value 30:" << endl;
    list.removeObj(30);
    ShowQ(list, list.getLength());

    cout << "\nRemove nonexistent value 100:" << endl;
    list.removeObj(100);
    ShowQ(list, list.getLength());


    cout << "\n=== RemoveAt ===" << endl;

    cout << "Remove element at position 1:" << endl;
    list.removeAt(1);
    ShowQ(list, list.getLength());

    cout << "\nRemove element at position 0:" << endl;
    list.removeAt(0);
    ShowQ(list, list.getLength());

    cout << "\nFinal length: " << list.getLength() << endl;


    // Task2
    ListQ otherList;
    otherList.addToTail(10);
    otherList.addToTail(25);
    otherList.addToTail(40);
    otherList.addToTail(50);

    cout << "\n=== Clone ===" << endl;
    NodeQ* clonedList = list.clone();
    NodeQ* current = clonedList;
    int index = 0;
    while (current != nullptr)
    {
        cout << "[" << index << "]: " << current->value << endl;
        current = current->next;
        index++;
    }

    cout << "\n=== Operator + ===" << endl;
    NodeQ* combinedList = list + otherList;
    current = combinedList;
    index = 0;
    while (current != nullptr)
    {
        cout << "[" << index << "]: " << current->value << endl;
        current = current->next;
        index++;
    }

    cout << "\n=== Operator * ===" << endl;
    NodeQ* commonList = list * otherList;
    current = commonList;
    index = 0;
    while (current != nullptr)
    {
        cout << "[" << index << "]: " << current->value << endl;
        current = current->next;
        index++;
    }

    return 0;
}
