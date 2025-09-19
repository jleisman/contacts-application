// contact.c
// Name: Joshua Leisman
// Class: CS2060-003
// Date: 5/10/2024
// Description: Function definitions from contact.h
/* Functions of contact.c:
1. create contact
2. show contact
3. set contact name
4. set contact phone
5. set contact email
6. set contact note
7. show contact
*/
// This file is provided by the lab assignment. The function createContact was added by the student.

// !! ---- IMPORTANT ---- !!
// use command 'gcc -std=c99  labAdmin.c linkedList.c contact.c linkedList.c -o ./main' to compile in blanca
// the important thing is to include the -std=c99 flag
// !! ---- IMPORTANT ---- !!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"

void setContactName(contact *ptr, FILE *stream) {
  fgets(ptr->name, NAME_SIZE, stream);
  // remove newline character
  ptr->name[strcspn(ptr->name, "\n")] = '\0'; 
}

void setContactPhone(contact *ptr, FILE *stream) {
  fgets(ptr->phone, PHONE_SIZE, stream);
  // remove newline character
  ptr->phone[strcspn(ptr->phone, "\n")] = '\0';
}

void setContactEmail(contact *ptr, FILE *stream) {
  fgets(ptr->email, EMAIL_SIZE, stream);
  // remove newline character
  ptr->email[strcspn(ptr->email, "\n")] = '\0';
}

void setContactNote(contact *ptr, FILE *stream) {
  fgets(ptr->note, NOTE_SIZE, stream);
  // remove newline character
  ptr->note[strcspn(ptr->note, "\n")] = '\0';
}


void showContact(contact *ptr) {
  printf("-------------------\n");
  printf("> Name: %s\n", ptr->name);
  printf("> Phone: %s\n", ptr->phone);
  printf("> Email: %s\n", ptr->email);
  printf("> note: %s\n", ptr->note);
}

contact *createContact() {
  contact *cPtr = (contact*)malloc(sizeof(contact));
  // clean buffer
  getchar();

  // set name, phone, email, note, and next contact
  printf("%s", "Enter name: ");
  setContactName(cPtr, stdin);
  printf("%s", "Enter phone: ");
  setContactPhone(cPtr, stdin);
  printf("%s", "Enter email: ");
  setContactEmail(cPtr, stdin);
  printf("%s", "Enter note: ");
  setContactNote(cPtr, stdin);
  cPtr->next = NULL;

  return cPtr;
}