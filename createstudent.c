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

