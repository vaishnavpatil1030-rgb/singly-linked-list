#include"stu_header.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Save one student per line: roll number, percentage, then name. */
int save_records(const Student *head, const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (!file) 
    return 0;

    while (head) 
    {
        if (fprintf(file, "%d %.2f %s\n", head->rollno, head->percentage, head->name) < 0) 
        {
            fclose(file); 
            return 0;
        }
        head = head->next;
    }
    if (fclose(file) != 0) 
    return 0;
    return 1;
}

int load_records(Student **head, const char *filename)
{
    FILE *file = fopen(filename, "r");
    Student *first = NULL, *last = NULL;

    int roll; 
    float percent; 
    char name[50];

    if (!file) 
    return 0;

    while (fscanf(file, "%d %f %49[^\n]\n", &roll, &percent, name) == 3) 
    {
        Student *node = malloc(sizeof(Student));
        if (!node || roll <= 0 || percent < 0 || percent > 100) 
        {
            free(node); 
            fclose(file);

            while (first) 
            { 
                Student *next = first->next; 
                free(first); 
                first = next; 
            }
            return 0;
        }

        node->rollno = roll; 
        strcpy(node->name, name); 
        node->percentage = percent; 
        node->next = NULL;

        if (!first) 
        first = node; 
        else 
        last->next = node;
        last = node;
    }
    
    fclose(file);
    *head = first;
    return 1;
}
