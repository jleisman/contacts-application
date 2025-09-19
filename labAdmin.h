// labAdmin.h
// Name: Joshua Leisman
// Class: CS2060-003
// Date: 5/10/2024
// Header file for general admin functions for contact manager
/* Functions prototypes of labAdmin.h:
1. check password
2. holding screen after selection completed
3. retrieve contacts
4. backup contacts
*/

#ifndef ADMIN_H_
#define ADMIN_H_

#include "linkedList.h"

// function to check password
void checkPassword(const char* password);

// function for holding screen after selection has been made
void holdingScreen();

// function to retrieve contacts from file
void retrieveContacts(list *linkedList, char *contactFileName);

// Function to place all contacts from a linked list into a file to be retrieved when program is run again
void backupContacts(list *linkedList, char *contactFileName);

#endif