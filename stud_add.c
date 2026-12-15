#include"stu_header.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void add_record(Student **head)
{
    Student *node, *current;
    int roll = 1;
    char name[50];
    float percent;

    /* Find the smallest roll number that is not already used. */
    while (1) 
    {
        int used = 0;
        for (current = *head; current != NULL; current = current->next)
            if (current->rollno == roll) 
            used = 1;

        if (!used) 
        break;
        roll++;
    }

    node = malloc(sizeof(Student));
    if (node == NULL) 
    {
         puts("Memory allocation failed.");
          return;
    }

    do {
        if (!get_text("Enter student name: ", name, sizeof name))
         {
             free(node);
              return;
        }
        /* Remove spaces at the beginning and end. */
        while (isspace((unsigned char)name[0]))
         memmove(name, name + 1, strlen(name));

        while (strlen(name) > 0 && isspace((unsigned char)name[strlen(name)-1])) name[strlen(name)-1] = '\0';
        if (name[0] == '\0') 
        puts("Name cannot be empty.");
    } 
    
    while (name[0] == '\0');

    if (!get_percent("Enter percentage (0-100): ", &percent)) 
    {
         free(node);
          return;
    }

    node->rollno = roll;
    strcpy(node->name, name);
    node->percentage = percent;
    node->next = NULL;

    if (*head == NULL) 
    *head = node;
    else
    {
        current = *head;
        while (current->next != NULL)
        current = current->next;
        current->next = node;
    }
    printf("Student record added successfully. Assigned roll number: %d\n", roll);
}
