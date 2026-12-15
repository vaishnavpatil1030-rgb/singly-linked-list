#include"stu_header.h"
#include <stdio.h>
#include <stdlib.h>

void delete_all_records(Student **head)
{
    int count = 0; 
    Student *current = *head;

    while (current) 
    { 
        Student *next = current->next; 
        free(current); 
        current = next; 
        count++; 
    }

    *head = NULL;
    
    if (count == 0) 
    puts("The student list is already empty.");
    else 
    printf("All %d student record(s) deleted from memory.\n", count);
}

void reverse_list(Student **head)
{
    Student *previous = NULL, *current = *head;

    if (!current) 
    { 
        puts("No student records available to reverse."); 
        return; 
    }

    while (current) 
    {
        Student *next = current->next;
        current->next = previous; 
        previous = current; 
        current = next;
    }
    
    *head = previous;
    puts("Student list reversed successfully.");
}
