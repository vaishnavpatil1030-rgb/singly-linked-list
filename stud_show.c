#include"stu_header.h"
#include <stdio.h>

void show_records(const Student *head)
{
    if (head == NULL) 
    { 
        puts("No student records available."); 
        return; 
    }

    puts("+----------+--------------------------------+------------+");
    printf("| %-8s | %-30s | %-10s |\n", "Roll No.", "Name", "Percentage");
    puts("+----------+--------------------------------+------------+");

    while (head != NULL) 
    {
        printf("| %-8d | %-30.30s | %10.2f |\n", head->rollno, head->name, head->percentage);
        head = head->next;
    }
    puts("+----------+--------------------------------+------------+");
}
