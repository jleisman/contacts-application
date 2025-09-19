// leismanLinkedList.h
// Name: Joshua Leisman
// Class: CS2060-003
// Date: 5/10/2024
// Header file for linked list structure and functions
/* Functions of leismanLinkedList.h:
1. create linked list
2. insert a contact at the beginning of the list
3. insert a contact at the end of the list
4. insert a contact at a specified position in the list
5. search for a contact by name in the list
6. delete a contact by name from the list
7. display all contacts in the list
8. destroy the linked list and free memory */

#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "contact.h" // Include the contact.h file for the contact structure

// Define the linked list structure
typedef struct {
    contact* head; // Pointer to the head of the list
    int size;       // Size of the list (number of nodes)
} list;

/* Function prototypes for linked list operations */
// Create an empty linked list
list *createList();

// Insert a contact at a specified position in the list
void insertAlphabetically(list* list, contact* cPtr);

// Display all contacts in the list to a specified stream
void displayContacts(list* list, FILE* stream);

// Delete a contact by name from the list
void deleteByName(list* list, contact* previousPtr, contact* cPtr);

// Edit a contact
void editContact(list* list, contact* previousPtr, contact* cPtr);

// Search for a contact by name in the list
// purpose = 1: print contact; purpose = 2: modify contact; purpose = 3: delete contact
void searchByName(list* list, const char* name, int purpose);

// Destroy the linked list and free memory
void destroyLinkedList(list* list);

#endif /* LINKEDLIST_H */