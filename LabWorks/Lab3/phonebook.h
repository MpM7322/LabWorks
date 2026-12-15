#pragma once
#define MAX_STR 100
#define DB_FILE "phonebook.dat"

typedef struct {
    char surname[MAX_STR];
    char address[MAX_STR];
    char phone[MAX_STR];
} Contact;

void add_contact();
void search_contact();
void print_all_contacts();
void edit_contact();
void delete_contact();
