

#include "stu_header.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* Read one complete line from the keyboard. */

int get_text(const char *message, char text[], int size)
{
    int i = 0;
    char ch;

    printf("%s", message);

    while ((ch = getchar()) != '\n' && i < size - 1)
    {
        text[i] = ch;
        i++;
    }

    text[i] = '\0';

    return 1;
}

int get_number(const char *message, int *number)
{
    char line[100], extra;
    while (get_text(message, line, sizeof line))
     {
        if (sscanf(line, "%d %c", number, &extra) == 1)
         return 1;
        puts("Please enter a valid whole number.");
    }
    return 0;
}

int get_percent(const char *message, float *percent)
{
    char line[100], extra;
    while (get_text(message, line, sizeof line)) 
    {
        if (sscanf(line, "%f %c", percent, &extra) == 1 && *percent >= 0.0f && *percent <= 100.0f) 
            return 1;

        puts("Invalid percentage. Enter a value from 0.00 to 100.00.");
    }
    return 0;
}

int get_choice(const char *message, char *choice)
{
    char line[20];
    while (get_text(message, line, sizeof line)) 
    {
        if (strlen(line) == 1) 
        { 
        *choice = line[0];
         return 1;
        }
        puts("Please enter exactly one character.");
    }
    return 0;
}

static void menu(void)
{
    puts("\n******** STUDENT RECORD MENU ********");
    puts("a/A : Add new record");
    puts("d/D : Delete a record");
    puts("s/S : Show the list");
    puts("m/M : Modify a record");
    puts("v/V : Save records");
    puts("e/E : Exit");
    puts("t/T : Sort the list");
    puts("l/L : Delete all the records");
    puts("r/R : Reverse the list");
}
int main(void)
{
    Student *head = NULL;
    char choice;
    int running = 1;

    if (load_records(&head, "student.dat"))
        puts("Saved student records loaded from student.dat.");
    else
        puts("Starting with an empty student list.");

    while (running)
     {
        menu();
        if (!get_choice("Enter your choice: ", &choice))
                 break;

        switch (tolower((unsigned char)choice)) {
            case 'a': add_record(&head); 
                     break;
            case 'd': delete_record(&head); 
                     break;
            case 's': show_records(head); 
                     break;
            case 'm': modify_record(head);
                     break;
            case 'v':
                if (save_records(head, "student.dat"))
                 puts("Records saved successfully to student.dat.");

                else 
                 puts("Error: records could not be saved.");
                break;
            case 't': sort_records(&head); 
                 break;
            case 'l': delete_all_records(&head); 
                 break;
            case 'r': reverse_list(&head);
                 break;
            case 'e': {
                char answer;
                if (!get_choice("S/s : Save and exit\nE/e : Exit without saving\nEnter choice: ", &answer))
                {
                    running = 0;
                     break;
                }
                if (tolower((unsigned char)answer) == 's')
                {
                    if (save_records(head, "student.dat"))
                     puts("Records saved successfully.");
                    
                     else
                     puts("Error: save failed. Exiting without saving the latest changes.");
                    running = 0;
                }
                
                else if (tolower((unsigned char)answer) == 'e')
                {
                    puts("Exiting without saving changes.");
                     running = 0;
                } 
                
                else
                 puts("Invalid exit choice. Returning to the main menu.");
                        break;
            }
            default: puts("Invalid menu choice. Please try again.");
        }
    }
    delete_all_records(&head);
    return 0;
}

