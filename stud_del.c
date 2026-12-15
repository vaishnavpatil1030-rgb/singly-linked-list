#include"stu_header.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int same_name(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
        return 0;
        a++;
        b++;
    }
    return *a == *b;
}

static int delete_roll(Student **head, int roll)
{
    Student *current = *head, *previous = NULL;
    while (current && current->rollno != roll)
    {
        previous = current;
        current = current->next;
    }

    if (!current) 
    return 0;

    if (previous == NULL)
    *head = current->next;
    else
    previous->next = current->next;
    free(current);
    return 1;
}

void delete_record(Student **head)
{
    char choice, name[50];
    int roll, matches = 0;
    Student *current;

    if (*head == NULL)
    {
        puts("No student records available to delete.");
        return;
    }

    if (!get_choice("R/r : Enter roll number to delete\nN/n : Enter name to delete\nChoice: ", &choice)) 
    return;


    if (tolower((unsigned char)choice) == 'r') 
    {
        if (!get_number("Enter roll number: ", &roll)) 
        return;

        if (roll <= 0) 
        { 
            puts("Roll number must be positive."); 
            return; 
        }

        if (delete_roll(head, roll)) 
        printf("Record with roll number %d deleted successfully.\n", roll);
        
        else
        puts("No record found with that roll number.");
    }
    
    else if (tolower((unsigned char)choice) == 'n') 
    {
        if (!get_text("Enter name: ", name, sizeof name)) 
        return;

        puts("Matching records:");

        for (current = *head; current; current = current->next)
            if (same_name(current->name, name))
            {
                printf("Roll No.: %d  Name: %s  Percentage: %.2f\n", current->rollno, current->name, current->percentage);
                matches++;
            }

        if (!matches) 
        { 
            puts("No record found with that name.");
            return; 
        }

        if (!get_number("Enter the roll number of the record to delete: ", &roll)) 
        return;

        current = *head;
        while (current && (current->rollno != roll || !same_name(current->name, name))) 
        current = current->next;

        if (!current) 
        { 
            puts("That roll number is not among the records matching the entered name."); 
            return; 
        }

        delete_roll(head, roll);
        printf("Record with roll number %d deleted successfully.\n", roll);
    } 
    
    else puts("Invalid delete option.");
}
