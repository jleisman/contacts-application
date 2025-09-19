// contact.h
// Name: Joshua Leisman
// Class: CS2060-003
// Date: 5/10/2024
// Description: Function prototypes from contact.h
/* Functions of contact.h:
1. set contact name
2. set contact phone
3. set contact email
4. set contact note
5. show contact
*/
// This file is provided by the lab assignment.
#ifndef CONTACT_H_
#define CONTACT_H_



/* char array size for different fields */

#define NAME_SIZE 255
#define PHONE_SIZE 20
#define EMAIL_SIZE 100
#define NOTE_SIZE 1000



/* structure for a contact */

struct contact{
char name[NAME_SIZE];
char phone[PHONE_SIZE];
char email[EMAIL_SIZE];
char note[NOTE_SIZE];
struct contact *next; /* for linked list, if needed */
};

typedef struct contact contact;


/* set the field of the contact
 * contact *ptr is a pointer to the contact 
 *
 * File *stream indicates where the information comes from
 * a value of stdin means the info comes from standard input 
 * 
 * */

void setContactName(contact *ptr, FILE *stream);
void setContactPhone(contact *ptr, FILE *stream);
void setContactEmail(contact *ptr, FILE *stream);
void setContactNote(contact *ptr, FILE *stream);

void showContact(contact *ptr);



#endif
