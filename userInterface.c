// userInterface.c
// Name: Joshua Leisman
// Class: CS2060-003
// Date: 5/10/2024
/* Utilities of contact manager:
1. add contacts (name, phone, email, note)
2. show all contacts
3. search a contact by whole name
4. modify a contact
5. delete a contact
6. delete all contacts
99. quit
*/

// !! ---- IMPORTANT ---- !!
// use command 'gcc -std=c99  labAdmin.c linkedList.c contact.c linkedList.c -o ./main' to compile in blanca
// the important thing is to include the -std=c99 flag
// !! ---- IMPORTANT ---- !!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "linkedList.h"
#include "labAdmin.h"

#define PASSWORD "password"

contact *createContact();

int main(void) {
  char contactFileName[256] = "contacts.txt";

  // check password
  checkPassword(PASSWORD);


  // import contacts into linked list from file
  list *linkedList = createList();
  retrieveContacts(linkedList, contactFileName);

  int selection = 0;
  puts("\nWelcome to the contact manager!");

  while (selection != 99) {
    printf("%s", "-------------------\n");
    printf("%s", "Contact manager\n");
    printf("%s", "-------------------\n");
    printf("%s", "1. Add a contact\n");
    printf("%s", "2. View contacts (alphabetical)\n");
    printf("%s", "3. Search contacts\n");
    printf("%s", "4. Edit a contact\n");
    printf("%s", "5. Delete a contact\n");
    printf("%s", "6. Delete all contacts\n");
    printf("%s", "99. Quit\n");
    printf("%s", "Enter selection: ");
    scanf("%d", &selection);
    printf("%s", "-------------------\n\n");

    // create char array for name search
    // (this needs to be done before the switch statement otherwise jump case error occurs)
    char *nameSearch = (char*)malloc(sizeof(char) * NAME_SIZE);
    if (nameSearch == NULL) {
      printf("%s", "Error: memory not allocated.\n");
      exit(1);
    }
    char check = ' ';  
    
    switch (selection) {
      case 1:
        // add new contact
        printf("%s", "Adding a new contact...\n");
        puts("-------------------");
        insertAlphabetically(linkedList, createContact());
        puts("-------------------\n\n");
        break;

      case 2:
        // print all contacts
        displayContacts(linkedList, stdout);
        holdingScreen();
        getchar();
        break;

      case 3: 
        // search for contact
        puts("-------------------");
        printf("%s", "Enter whole name of contact to search: ");
        getchar(); // get rid of \n
        fgets(nameSearch, NAME_SIZE, stdin);
        nameSearch[strlen(nameSearch) - 1] = '\0';

        // search for contact and print if found (purpose = 1)
        searchByName(linkedList, nameSearch, 1);
        holdingScreen();
        break;

      case 4:
        // edit contact
        puts("-------------------");
        printf("%s", "Enter whole name of contact to edit: ");
        getchar(); // get rid of \n
        fgets(nameSearch, NAME_SIZE, stdin);
        nameSearch[strlen(nameSearch) - 1] = '\0';

        // search for contact and edit if found (purpose = 2)
        searchByName(linkedList, nameSearch, 2);
        holdingScreen();
        break;
      case 5:
        // delete contact
        puts("-------------------");
        printf("%s", "Enter whole name of contact to delete: ");
        getchar(); // get rid of \n
        fgets(nameSearch, NAME_SIZE, stdin);
        nameSearch[strlen(nameSearch) - 1] = '\0';

        // search for contact and delete if found (purpose = 3)
        searchByName(linkedList, nameSearch, 3);
        holdingScreen();
        break;
      case 6:
        printf("%s", "Are you sure you want to delete all contacts (y/n): ");
        getchar(); // clear buffer
        scanf("%c", &check);
        if(check == 'Y' || check == 'y') {
          destroyLinkedList(linkedList);
          printf("%s", "All contacts deleted\n");
        }
        
        break;
      case 99:
        // send linked list to file to backup
        backupContacts(linkedList, contactFileName);
        destroyLinkedList(linkedList);
        free(linkedList);
        puts("Exiting...\n");
        break;
        
      default:
        puts("Invalid selection. Please try again\n");
        holdingScreen();
        break;
    }
    free(nameSearch);
  }

  return 0;
}