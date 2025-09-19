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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h> // for toupper in linux systems
#include "contact.h" // Include the contact.h file for the contact structure

// Convert a string to uppercase
// this is only needed in linux systems - it is not needed in windows
/*
void strupr(char* str) {
    while (*str) {
        *str = toupper((unsigned char)*str);
        str++;
    }
}
*/

// Define the linked list structure
typedef struct {
    contact* head; // Pointer to the head of the list
    int size;       // Size of the list (number of nodes)
} list;

/* Function prototypes for linked list operations */
// Create an empty linked list
static list *createList() {
  list *lPtr = (list*)malloc(sizeof(list));
  lPtr->head = NULL;
  lPtr->size = 0;
  return lPtr;
}

// Insert a contact at a specified position in the list
static void insertAlphabetically(list* list, contact* cPtr) {
  // if this is first node, add it to front
  if (list->size == 0) {
    list->head = cPtr; // set head to new contact
    list->size++;
  }
  // if the size is one, the next node either goes before or after head
  else if(list->size == 1) {
    /* The reason that we are copying name from node to char pointer is that I want to
    capitalize compare it with the new name so that it is in alphabetical order,
    regardless of case. */
    char newContactName[NAME_SIZE];
    strcpy(newContactName, cPtr->name);
    strupr(newContactName);
    char headName[NAME_SIZE];
    strcpy(headName, list->head->name);
    strupr(headName);

    // if the new name is before the head name, add node as head
    if (strcmp(newContactName, headName) < 0) {
      cPtr->next = list->head;
      list->head = cPtr;
    }
    else{
      list->head->next = cPtr;
    }
    list->size++;
  }
  // else if list is more than one node
  else {
    char newContactName[NAME_SIZE];
    strcpy(newContactName, cPtr->name);
    strupr(newContactName);


    char currentName[NAME_SIZE];
    contact *previous = NULL;
    contact *current = list->head;
    strcpy(currentName, current->name);
    strupr(currentName);
    
    // boolean to add new node to front
    bool boolAddFirst = true;
    bool boolAddLast = false;

    // while the new name is after the current name in alphabetical order
    while (strcmp(newContactName, currentName) > 0) {
      // if end of list, break
      if (current->next == NULL) {
        boolAddLast = true;
        break;
      }
      else {
        previous = current;
        current = current->next;
        strcpy(currentName, current->name);
        strupr(currentName);
      }
      // if while loop tripped, the new contact will not be added as head
      boolAddFirst = false;
    }
    // if node should be added first, add as head
    if(boolAddFirst){
      cPtr->next = list->head;
      list->head = cPtr;
    }
    // if loop broken out of without being greater alphabetically than any contact, add to end
    else if(boolAddLast){
      current->next = cPtr;
    }
    // else add before current node
    else {
      cPtr->next = current;
      previous->next = cPtr;
    }
    list->size++;
  }
}

// Display all contacts in the list to a specified stream
static void displayContacts(list* list, FILE* stream) {
  // if list is empty, return
  if (list->size == 0) {
    printf("%s", "There are no contacts in the list.\n\n");
  }
  else {
    // set current node to head
    contact *current = list->head;
    while (current != NULL) {
      // print contact
      showContact(current);
      // move to next node
      current = current->next;
    }
    puts("-------------------\n");
  }
}

// Delete a contact by name from the list
static void deleteByName(list* list, contact* previousPtr, contact* cPtr) {
  contact *deletedContact = cPtr;
  cPtr = cPtr->next;

  // if list is empty, return
  if (list->size == 0) {
    printf("%s", "There are no contacts in the list.\n");
  }
  // if list has only one node
  else if (list->size == 1) {
    list->head = NULL;
    free(deletedContact);
    list->size--;
    puts("list is empty now");
  }
  else {
      // if it is the first node
      if (previousPtr == NULL) {
        list->head = deletedContact->next;
        list->size--;
      }
      // if it is not the first node
      else {
        previousPtr->next = deletedContact->next;
        list->size--; 
    }
    free(deletedContact);
  }
}

// Edit a contact
static void editContact(list* list, contact* previousPtr, contact* cPtr) {
  // if list is empty, return
  if (list->size == 0) {
    printf("%s", "There are no contacts in the list.\n");
  }
  else {
    // header for editing
    printf("Editing contact \"%s\"\n", cPtr->name);
    puts("-------------------");
    
    // delete old contact
    deleteByName(list, previousPtr, cPtr);

    // create new contact
    cPtr = (contact*)malloc(sizeof(contact));
    printf("%s", "Enter the new name: ");
    setContactName(cPtr, stdin);
    printf("%s", "Enter the new phone: ");
    setContactPhone(cPtr, stdin);
    printf("%s", "Enter the new email: ");
    setContactEmail(cPtr, stdin);
    printf("%s", "Enter the new note: ");
    setContactNote(cPtr, stdin);

    // insert new contact
    insertAlphabetically(list, cPtr);
  }
}

// Search for a contact by name in the list
// purpose = 1: print contact; purpose = 2: modify contact; purpose = 3: delete contact
static void searchByName(list* list, const char* name, int purpose) {
  // if list is empty, return
  if (list->size == 0) {
    printf("%s", "There are no contacts in the list.\n");
  }
  else {
    // how many times name is found
    int count = 0;

    // set current node to head
    contact *current = list->head;
    contact *previous = NULL;
    bool contactNotDeleted = true;
    bool contactNotEdited = true;

    while (contactNotDeleted && contactNotEdited && current != NULL) {
      if (strcmp(current->name, name) == 0) {
        // if purpose is 1, print contact
        if (purpose == 1) {
          showContact(current);
        }
        // if purpose is 2, modify contact
        else if (purpose == 2) {
          editContact(list, previous, current);
          puts("Note: if there are multiple contacts with the same name, only the first contact was modified");
          contactNotEdited = false;
        }
        // if purpose is 3, delete contact
        else if (purpose == 3) {
          deleteByName(list, previous, current);
          printf("Contact \"%s\" was deleted\n", name);
          puts("\nNote: if there are multiple contacts with the same name, only the first contact was deleted");
          contactNotDeleted = false;
        }
        count++;
      }
      // move to next node if name does not match
      if (contactNotDeleted) {
        previous = current;
        current = current->next;
      }
    }
    // if name is not found
    if (count == 0) {
      printf("Contact \"%s\" was not found\n", name);
    }
  }
}

// Destroy the linked list and free memory
static void destroyLinkedList(list* list) {
  // if list is empty, return
  if (list->size != 0) {
    // set current node to head
    contact *current = list->head;
    contact *next = NULL;
    while (current != NULL) {
      next = current->next;
      free(current);
      current = next;
    }
    list->head = NULL;
    list->size = 0;
  }
}

#endif /* LINKEDLIST_H */