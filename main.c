/*==================== ******** =============================

NAME : RAGHUL 
BATCH NO : 26022C
STUDENT ID : 26022_319
PROJECT NAME : ADDRESS BOOK MANAGEMENT SYSTEM.
PROJECT DESCRIPTION
- DEVELOPED A MENU-DRIVEN ADDRESS BOOK MANAGEMENT SYSTEM USING C PROGRAMMING.
- ALLOWS USERS TO CREATE, SEARCH, EDIT, DELETE AND DISPLAY CONTACTS.
- STORES CONTACT DETAILS USING STRUCTURES AND ARRAYS.
- VALIDATES NAME, PHONE NUMBER AND EMAIL INPUTS.
- USES FILE HANDLING TO SAVE AND LOAD CONTACT DETAILS.
- STORES CONTACT INFORMATION IN A CSV FILE.

======================= ******** ==========================*/
#include <stdio.h>
#include "contact.h"
#include "file.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book
//============================= ADDRESS BOOK MENU  ====================================
    do {
        
        printf("\n!=========> 📒 ADDRESS BOOK <=========!\n");
        
        printf("\n-----------> 📋 BOOK MENU <-----------\n");
    
        printf("\n======================================\n");
        printf("\n");
        printf("1. ➕  CREATE CONTACT\n");
        printf("2. 🔍  SEARCH CONTACT\n");
        printf("3. ✏️  EDIT CONTACT\n");
        printf("4. 🗑️  DELETE CONTACT\n");
        printf("5. 📃  LIST ALL CONTACTS\n");
        printf("6. 💾  SAVE AND EXIT\n");

        printf("\n======================================\n");

        printf("\n👉 ENTER YOUR CHOICE: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createContact(&addressBook);// display the create contact option
                break;
            case 2:
                searchContact(&addressBook);// display the search contact option
                break;
            case 3:
                editContact(&addressBook);// display the edit contact option
                break;
            case 4:
                deleteContact(&addressBook);// display the delete contact option
                break;
            case 5:
                // printf("Select sort criteria:\n");
                // printf("1. Sort by name\n");
                // printf("2. Sort by phone\n");
                // printf("3. Sort by email\n");
                //printf("Enter your choice: ");
                //int sortChoice;
                //scanf("%d", &sortChoice);
                listContacts(&addressBook);// display the list all contacts option
                break;
            case 6:
                saveContactsToCSV(&addressBook);// display the save and exit option
                printf("\n✅ SAVE AND EXIT...\n");
                printf("\n============ 👋 ============\n");
                break;
                //printf("Saving and Exiting...\n");
                //saveContactsToFile(&addressBook);
            default:
                printf("❌ INVALID CHOICE!. PLEASE TRY AGAIN.\n");// display an error message for an invalid choice
        }
    } while (choice != 6);
    
       return 0;
}
