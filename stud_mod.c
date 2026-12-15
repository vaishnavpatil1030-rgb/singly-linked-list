#include"stu_header.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static int same_name(const char *a, const char *b)
{
    while (*a && *b) 
    { 
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) 
        return 0; 
        a++; 
        b++; 
    }
    return *a == *b;
}

static Student *find_roll(Student *head, int roll)
{
    while (head && head->rollno != roll) 
    head = head->next;
    return head;
}

static void update_record(Student *s)
{
    char name[50]; float percent;
    printf("Current details: Roll No.: %d | Name: %s | Percentage: %.2f\n", s->rollno, s->name, s->percentage);
    do {
        if (!get_text("Enter updated name: ", name, sizeof name)) 
        return;

        if (name[0] == '\0') 
        puts("Name cannot be empty.");

    } 
    while (name[0] == '\0');

    if (!get_percent("Enter updated percentage (0-100): ", &percent)) 
    return;

    strcpy(s->name, name); 
    s->percentage = percent;
    puts("Record modified successfully.");
}

void modify_record(Student *head)
{
    char choice, name[50]; 
    int roll, matches = 0; 
    float percent; 
    Student *s, *selected = NULL;


    if (!head) 
    {
         puts("No student records available to modify."); 
         return; 
    }

    if (!get_choice("Enter which record to search for modification\nR/r : Search by roll number\nN/n : Search by name\nP/p : Search by percentage\nChoice: ", &choice)) return;
    choice = (char)tolower((unsigned char)choice);

    if (choice == 'r')
    {
        if (!get_number("Enter roll number: ", &roll)) 
        return;
        selected = find_roll(head, roll);
    } 
    
    else if (choice == 'n') 
    {
        if (!get_text("Enter name: ", name, sizeof name)) 
        return;

        for (s = head; s; s = s->next) 
        if (same_name(s->name, name)) 
        {
            printf("Roll No.: %d | Name: %s | Percentage: %.2f\n", s->rollno, s->name, s->percentage);
            selected = s; 
            matches++;
        }

        if (matches > 1) 
        {
            if (!get_number("Enter the roll number of the record to modify: ", &roll)) 
            return;

            selected = find_roll(head, roll);
            if (!selected || !same_name(selected->name, name)) 
            selected = NULL;
        }
    } 
    
    else if (choice == 'p') 
    {
        if (!get_percent("Enter percentage to search for (0-100): ", &percent)) 
        return;

        for (s = head; s; s = s->next) 
        if (fabsf(s->percentage - percent) < 0.005f) 
        {
            printf("Roll No.: %d | Name: %s | Percentage: %.2f\n", s->rollno, s->name, s->percentage);
            selected = s; 
            matches++;
        }

        if (matches > 1) 
        {
            if (!get_number("Enter the roll number of the record to modify: ", &roll)) 
            return;
            selected = find_roll(head, roll);
            if (!selected || fabsf(selected->percentage - percent) >= 0.005f) 
            selected = NULL;
        }

    } 
    
    else 
    { 
        puts("Invalid modification search option."); 
        return; 
    }
    
    if (!selected) 
    puts("No matching student record found.");
    
    else 
    update_record(selected);
}
