#ifndef STUDENT_H
#define STUDENT_H

typedef struct student {
    int rollno;
    char name[50];
    float percentage;
    struct student *next;
} Student;

/* Simple input functions used by all source files. */
int get_text(const char *message, char text[], int size);
int get_number(const char *message, int *number);
int get_percent(const char *message, float *percent);
int get_choice(const char *message, char *choice);

void add_record(Student **head);
void delete_record(Student **head);
void show_records(const Student *head);
void modify_record(Student *head);
void sort_records(Student **head);
void delete_all_records(Student **head);
void reverse_list(Student **head);
int save_records(const Student *head, const char *filename);
int load_records(Student **head, const char *filename);

#endif
