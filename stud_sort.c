#include "stu_header.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

static int compare_names(const char *a, const char *b)
{
    while (*a && *b) 
    {
        int x = tolower((unsigned char)*a);
        int y = tolower((unsigned char)*b);

        if (x != y) 
        return x - y;
        a++; 
        b++;
    }

    return (unsigned char)*a - (unsigned char)*b;
}

void sort_records(Student **head)
{
    char choice; Student *sorted = NULL;

    if (!*head) 
    { 
        puts("No student records available to sort."); 
        return; 
    }

    if (!get_choice("N/n : Sort with name\nP/p : Sort with percentage\nChoice: ", &choice)) 
    return;

    choice = (char)tolower((unsigned char)choice);
    if (choice != 'n' && choice != 'p') 
    { 
        puts("Invalid sort option."); 
        return; 
    }

    /* Insertion sort: move the existing nodes into their new positions. */
    while (*head) 
    {
        Student *node = *head;
        Student **place = &sorted;
        *head = (*head)->next;
        while (*place) 
        {
            int order;
            if (choice == 'n') 
            order = compare_names(node->name, (*place)->name);

            else 
            order = ((*place)->percentage > node->percentage) ? 1 : ((*place)->percentage < node->percentage) ? -1 : 0;

            if (order > 0 || (order == 0 && (*place)->rollno < node->rollno)) 
            place = &(*place)->next;
            else 
            break;
        }
        node->next = *place; 
        *place = node;
    }
    *head = sorted;
    puts(choice == 'n' ? "Records sorted alphabetically by name." : "Records sorted by percentage in descending order.");
}
