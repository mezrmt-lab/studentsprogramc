#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Student
{
    char name[50];
    int age;
    float average;
    struct Student *Next;
} Student;

Student *createStudent(char _name[], int _age, float _average)
{
    Student *new = (Student *)malloc(sizeof(Student));
    strcpy(new->name, _name);
    new->age = _age;
    new->average = _average;
    new->Next = NULL;
    return new;
}

void showlist(Student *head)
{
    Student *current = head;
    while (current != NULL)
    {
        printf("Name: %s, Age: %d, Average: %.1f\n", current->name, current->age, current->average);
        current = current->Next;
    }
}

int listlength(Student *head)
{
    int len = 0;
    Student *current = head;
    while (current != NULL)
    {
        current = current->Next;
        len++;
    }
    return len;
}

bool foundstudent(Student *head, char _name[])
{
    bool found = false;
    Student *current = head;
    while (current != NULL && found == false)
    {
        if (strcmp(_name, current->name) == 0)
        {
            found = true;
        }
        current = current->Next;
    }
    return found;
}

Student *addstudentBegin(Student *head, char _name[], int _age, float _avg)
{
    Student *new = (Student *)malloc(sizeof(Student));
    strcpy(new->name, _name);
    new->age = _age;
    new->average = _avg;
    new->Next = NULL;
    if (head != NULL)
    {
        new->Next = head;
    }
    head = new;
    return head;
}

Student *addstudentEnd(Student *head, char _name[], int _age, float _avg)
{
    Student *new, *current;
    new = (Student *)malloc(sizeof(Student));
    strcpy(new->name, _name);
    new->age = _age;
    new->average = _avg;
    new->Next = NULL;
    if (head == NULL)
    {
        return new;
    }
    current = head;
    while (current->Next != NULL)
    {
        current = current->Next;
    }
    current->Next = new;
    return head;
}

Student *addstudentMiddle(Student *head, int pos, char _name[], int _age, float _avg)
{
    Student *new = (Student *)malloc(sizeof(Student));
    strcpy(new->name, _name);
    new->age = _age;
    new->average = _avg;
    new->Next = NULL;
    if (head == NULL)
    {
        return new;
    }
    int n = listlength(head);
    if (pos < 1 || pos > n + 1)
    {
        printf("Invalid position\n");
        free(new);
        return head;
    }
    if (pos == 1)
    {
        new->Next = head;
        head = new;
        return head;
    }
    // current will end at the node just before insertion point: position (pos - 1)
    Student *current = head;
    for (int i = 1; i < pos - 1; i++)
    {
        current = current->Next;
    }

    new->Next = current->Next;
    current->Next = new;
    return head;
}

Student *deleteBeginning(Student *head)
{
    if (head == NULL)
    {
        printf("The list is empty!\n");
        return NULL;
    }
    Student *temp = head;
    head = head->Next;
    free(temp);
    return head;
}

Student *deleteEnd(Student *head)
{
    if (head == NULL)
    {
        printf("The list is empty!\n");
        return NULL;
    }
    Student *current = head;
    if (current->Next == NULL)
    {
        free(current);
        return NULL;
    }
    while (current->Next->Next != NULL)
    {
        current = current->Next;
    }
    /* current->Next is the last node */
    free(current->Next);
    current->Next = NULL;
    return head;
}

Student *deleteMiddle(Student *head, int pos)
{
    if (head == NULL)
    {
        printf("The list is empty!\n");
        return NULL;
    }
    int n = listlength(head);
    if (pos < 1 || pos > n)
    {
        printf("Invalid position\n");
        return head;
    }
    Student *temp = head;
    if (pos == 1)
    {
        head = head->Next;
        free(temp);
        return head;
    }
    Student *current = head;
    for (int i = 1; i < pos - 1; i++)
    {
        current = current->Next;
    }
    temp = current->Next;
    current->Next = temp->Next;
    free(temp);
    return head;
}

int main()
{
    int length;
    char nameStud[50];
    bool foundStud;
    Student *head = NULL;

    head = addstudentBegin(head, "Lydia", 22, 18.45);
    head = addstudentBegin(head, "Hmida", 56, 11.22);
    head = addstudentBegin(head, "Ali", 18, 16.92);
    head = addstudentBegin(head, "Mehdi", 18, 19.99);
    head = addstudentBegin(head, "Imad", 18, 18.99);

    showlist(head);

    head = addstudentEnd(head, "Djamel", 44, 10.99);
    printf("\n");
    printf("List after adding at the end:\n");
    printf("\n");
    showlist(head);

    head = addstudentMiddle(head, 5, "SidAli", 34, 11.50);
    printf("\n");
    printf("List after adding at the middle:\n");
    printf("\n");
    showlist(head);
    printf("\n");
    length = listlength(head);
    printf("Number of students: %d\n", length);

    printf("Enter a student's name: ");
    fgets(nameStud, sizeof(nameStud), stdin);
    nameStud[strlen(nameStud) - 1] = '\0';
    foundStud = foundstudent(head, nameStud);
    if (foundStud == true)
    {
        printf("Student found\n");
    }
    else
    {
        printf("Student NOT found\n");
    }

    head = deleteBeginning(head);
    printf("\n");
    printf("List after deleting the first student:\n");
    printf("\n");
    showlist(head);
    printf("\n");

    head = deleteEnd(head);
    printf("List after deleting the last student:\n");
    printf("\n");
    showlist(head);
    printf("\n");

    head = deleteMiddle(head, 4);
    printf("List after deleting the student at position 4:\n");
    printf("\n");
    showlist(head);
    printf("\n");
    return 0;
}

