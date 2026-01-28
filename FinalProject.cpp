#include <iostream>
using namespace std;

struct Student
{
    int roll;
    string name;
    float marks;
    Student *next;
};

Student *head = NULL;

void insertStudent(int roll, string name, float marks)
{
    Student *newNode = new Student();
    newNode->roll = roll;
    newNode->name = name;
    newNode->marks = marks;
    newNode->next = head;
    head = newNode;
}

void display()
{
    if (head == NULL)
    {
        cout << "No records found!\n";
        return;
    }
    Student *temp = head;
    cout << "\nRoll\tName\tMarks\n";
    while (temp != NULL)
    {
        cout << temp->roll << "\t" << temp->name << "\t" << temp->marks << endl;
        temp = temp->next;
    }
}

Student *merge(Student *a, Student *b)
{
    if (!a)
        return b;
    if (!b)
        return a;

    if (a->roll < b->roll)
    {
        a->next = merge(a->next, b);
        return a;
    }
    else
    {
        b->next = merge(a, b->next);
        return b;
    }
}

void split(Student *source, Student **front, Student **back)
{
    Student *slow = source;
    Student *fast = source->next;

    while (fast != NULL)
    {
        fast = fast->next;
        if (fast != NULL)
        {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *front = source;
    *back = slow->next;
    slow->next = NULL;
}

void mergeSort(Student **headRef)
{
    Student *head = *headRef;
    if (!head || !head->next)
        return;

    Student *a;
    Student *b;

    split(head, &a, &b);
    mergeSort(&a);
    mergeSort(&b);
    *headRef = merge(a, b);
}

Student *getTail(Student *cur)
{
    while (cur != NULL && cur->next != NULL)
        cur = cur->next;
    return cur;
}

Student *partition(Student *head, Student *end, Student **newHead, Student **newEnd)
{
    Student *pivot = end;
    Student *prev = NULL, *cur = head, *tail = pivot;

    while (cur != pivot)
    {
        if (cur->roll < pivot->roll)
        {
            if (*newHead == NULL)
                *newHead = cur;
            prev = cur;
            cur = cur->next;
        }
        else
        {
            if (prev)
                prev->next = cur->next;
            Student *tmp = cur->next;
            cur->next = NULL;
            tail->next = cur;
            tail = cur;
            cur = tmp;
        }
    }

    if (*newHead == NULL)
        *newHead = pivot;

    *newEnd = tail;
    return pivot;
}

Student *quickSortRecur(Student *head, Student *end)
{
    if (!head || head == end)
        return head;

    Student *newHead = NULL;
    Student *newEnd = NULL;

    Student *pivot = partition(head, end, &newHead, &newEnd);

    if (newHead != pivot)
    {
        Student *temp = newHead;
        while (temp->next != pivot)
            temp = temp->next;
        temp->next = NULL;

        newHead = quickSortRecur(newHead, temp);
        temp = getTail(newHead);
        temp->next = pivot;
    }

    pivot->next = quickSortRecur(pivot->next, newEnd);
    return newHead;
}

void quickSort()
{
    head = quickSortRecur(head, getTail(head));
}

Student *binarySearch(int roll)
{
    Student *start = head;
    Student *last = NULL;

    do
    {
        Student *slow = start;
        Student *fast = start->next;

        while (fast != last)
        {
            fast = fast->next;
            if (fast != last)
            {
                slow = slow->next;
                fast = fast->next;
            }
        }

        if (slow->roll == roll)
            return slow;
        else if (slow->roll < roll)
            start = slow->next;
        else
            last = slow;
    } while (last == NULL || last != start);

    return NULL;
}

int main()
{
    int choice, roll;
    string name;
    float marks;

    do
    {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Insert Student\n";
        cout << "2. Display Students\n";
        cout << "3. Merge Sort (by Roll No)\n";
        cout << "4. Quick Sort (by Roll No)\n";
        cout << "5. Binary Search\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter Roll: ";
            cin >> roll;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Marks: ";
            cin >> marks;
            insertStudent(roll, name, marks);
            break;

        case 2:
            display();
            break;

        case 3:
            mergeSort(&head);
            cout << "Sorted using Merge Sort!\n";
            break;

        case 4:
            quickSort();
            cout << "Sorted using Quick Sort!\n";
            break;

        case 5:
            cout << "Enter Roll to Search: ";
            cin >> roll;
            {
                Student *result = binarySearch(roll);
                if (result)
                    cout << "Found: " << result->name << " | Marks: " << result->marks << endl;
                else
                    cout << "Student not found!\n";
            }
            break;
        }
    } while (choice != 6);

    return 0;
}
