// labAdmin.c
// Name: Joshua Leisman
// Class: CS2060-003
// Date: 5/10/2024
// Description: Function definitions from labAdmin.h
/* Functions of labAdmin.c:
1. check password
2. holding screen after selection completed
3. retrieve contacts
4. backup contacts
*/

// !! ---- IMPORTANT ---- !!
// use command 'gcc -std=c99  labAdmin.c linkedList.c contact.c linkedList.c -o ./main' to compile in blanca
// the important thing is to include the -std=c99 flag
// !! ---- IMPORTANT ---- !!

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include "labAdmin.h"
#include "linkedList.h"
#include "contact.h"

// function to check password
void checkPassword(const char* password) {
  // variable for password
  char passwordAttempt[256];
  bool correctPassword = false;
  // loop until password is correct
  while (!correctPassword) {
    // prompt user for password
    printf("%s", "Enter password: ");
    fgets(passwordAttempt, sizeof(passwordAttempt), stdin);

    // remove newline character from input
    passwordAttempt[strcspn(passwordAttempt, "\n")] = '\0';

    // check password, if not correct, ask again
    if (strcmp(passwordAttempt, password) != 0) {
      printf("%s", "Incorrect password. Try again.\n");
    }
    // if correct, exit loop
    else {
      correctPassword = true;
    }
  }
}

// function for holding screen after selection has been made
void holdingScreen() {
  printf("%s", "-------------------\n");
  printf("%s", "Press enter to continue.\n");
  getchar();
}

// function to retrieve contacts from file
void retrieveContacts(list *linkedList, char *contactFileName) {
  FILE *fp = fopen(contactFileName, "r");
  // if file does not exist, no contacts imported
  if (fp == NULL)
  {
    printf("%s does not exist or did not open\n", contactFileName);
    puts("0 contacts imported from last session");
  }
  // if file exists, import contacts
  else {
    // first line is number of contacts in file
    char numOfContactsStr[10];
    int count = 0;
    fgets(numOfContactsStr, sizeof(numOfContactsStr), fp);
    int numOfContacts = atoi(numOfContactsStr);
    printf("\nImporting %i contact(s) from last session\n", numOfContacts);

    // import contacts from file
    for(int i = 0; i < numOfContacts; i++) {
      contact *cPtr = (contact*)malloc(sizeof(contact));
      setContactName(cPtr, fp);
      setContactPhone(cPtr, fp);
      setContactEmail(cPtr,fp);
      setContactNote(cPtr, fp);
      cPtr->next = NULL;
      insertAlphabetically(linkedList, cPtr);
      count++;
    }

    // close file and tell user how many contacts were imported
    printf("%i contact(s) imported from %s\n", count, contactFileName);
    printf("Closing %s\n\n", contactFileName);
    fclose(fp);
  }
}

// Function to place all contacts from a linked list into a file to be retrieved when program is run again
void backupContacts(list *linkedList, char *contactFileName) {
  FILE *fp = fopen(contactFileName, "r+");

  // check if file exists
  if(fp != NULL) {
    puts("Deleting old contacts file...");
  }

  // create new contacts file
  printf("Creating \"%s\".\n", contactFileName);
  fp = fopen(contactFileName, "w");

  // check if file was not created
  if (fp == NULL) {
    printf("%s", "Error creating settings file.\n");
    fp = NULL;
  }
  // if it was created, cycle through linked list and place all details into file
  else {
    printf("Placing %i contact(s) into %s\n", linkedList->size, contactFileName);
    fprintf(fp, "%i\n", linkedList->size);
    int count = 0;
    contact *current = linkedList->head;
    // place all contacts into file
    while (current != NULL) {
      count++;
      fprintf(fp, "%s\n", current->name);
      fprintf(fp, "%s\n", current->phone);
      fprintf(fp, "%s\n", current->email);
      fprintf(fp, "%s\n", current->note);
      current = current->next;
    }
    printf("Finished placing %i contact(s) into %s\n\n", count, contactFileName);
    fclose(fp);
    }
}