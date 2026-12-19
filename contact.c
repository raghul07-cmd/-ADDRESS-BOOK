//================================ ADDRESS BOOK - CONTACT.C ===============================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

//============================= LIST CONTACTS =============================================
void listContacts(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0) // check whether the address book is empty
    {
        printf("No contacts available.\n");
        return;
    }

    printf("\n==========📃 CONTACT LIST =============\n");

    for (int i = 0; i < addressBook->contactCount; i++) // loop through all stored contacts
    {
        printf("\nContact %d\n", i + 1);
        printf("Name  : %s\n", addressBook->contacts[i].name);  // display the contact name
        printf("Phone : %s\n", addressBook->contacts[i].phone); // display the contact phone number
        printf("Email : %s\n", addressBook->contacts[i].email); // display the contact email
    }
}

// void initialize(AddressBook *addressBook) {
//     addressBook->contactCount = 0;
//     populateAddressBook(addressBook);

//     Load contacts from file during initialization (After files);
//     loadContactsFromFile(addressBook);
// }
//=============================== INITIALIZE ============================================
void initialize(AddressBook *addressBook) // initialize the address book
{
    addressBook->contactCount = 0;
    loadContactsFromCSV(addressBook); // load saved contacts from the csv file
}

//================================ CREATE CONTACT ========================================
void createContact(AddressBook *addressBook)
{
    Contact temp; // declare a temporary contact structure

    int valid, len;
    int attempts;
    int atCount, atPos, dotFound;

    // 1. NAME VALIDATION
    attempts = 0; // initialize the attempt counter for name validation

    do
    {
        printf("\n=========== ➕  CREATE CONTACT ===========\n");
        valid = 1;
        len = 0;

        printf("\nENTER THE NAME 📝: ");
        scanf(" %49[^\n]", temp.name); // get the name from the user

        for (int i = 0; temp.name[i] != '\0'; i++)
        {
            len++;

            if (!((temp.name[i] >= 'A' && temp.name[i] <= 'Z') || (temp.name[i] >= 'a' && temp.name[i] <= 'z') || temp.name[i] == ' '))
            {
                printf("❌ NAME SHOULD CONTAIN LETTERS AND SPACES ONLY!🚨\n"); // display an error if the name contains invalid characters
                valid = 0;
                break;
            }
        }

        if (valid == 1 && len < 3) // check whether the name has at least 3 characters
        {
            printf("❌ NAME MUST HAVE AT LEAST 3 CHARACTERS!🚨\n");
            valid = 0;
        }

        attempts++;

        if (valid == 0 && attempts < 5)
            printf("⚠️ ATTEMPTS REMAINING 🚨: %d\n", 5 - attempts); // display the remaining attempts

    } while (valid == 0 && attempts < 5);

    if (valid == 0)
    {
        printf("❌ NAME VALIDATION FAILED AFTER 5 ATTEMPTS. 🚨\n"); // stop creating the contact if name validation fails
        return;
    }

    // 2. MOBILE VALIDATION

    // initialize the attempt counter
    attempts = 0;

    do
    {
        // assume the phone number is valid
        valid = 1;

        printf("\nENTER PHONE NUMBER ✆ : ");
        scanf(" %19[^\n]", temp.phone);

        // calculate the phone number length
        len = strlen(temp.phone);

        // check whether the phone number contains digits only
        for (int i = 0; temp.phone[i] != '\0'; i++)
        {
            if (temp.phone[i] < '0' || temp.phone[i] > '9')
            {
                printf("❌ PLEASE ENTER DIGITS ONLY! 🚨\n");
                valid = 0;
                break;
            }
        }

        // check whether the phone number contains exactly 10 digits
        if (valid == 1 && len != 10)
        {
            printf("❌ PLEASE ENTER EXACTLY 10 DIGITS! 🚨\n");
            valid = 0;
        }

        // check whether the first digit is between 6 and 9
        if (valid == 1 && (temp.phone[0] < '6' || temp.phone[0] > '9'))
        {
            printf("❌ FIRST DIGIT MUST BE BETWEEN 6 AND 9! 🚨\n");
            valid = 0;
        }

        // increase the attempt counter
        attempts++;

        // display the remaining attempts
        if (valid == 0 && attempts < 5)
        {
            printf("⚠️ ATTEMPTS REMAINING: %d 🚨\n", 5 - attempts);
        }

    } while (valid == 0 && attempts < 5);

    // stop creating the contact if phone validation fails
    if (valid == 0)
    {
        printf("❌ MOBILE VALIDATION FAILED AFTER 5 ATTEMPTS! 🚨\n");
        return;
    }

    // 3. EMAIL VALIDATION
    attempts = 0;

    do
    {
        valid = 1;
        atCount = 0;
        atPos = -1;
        dotFound = 0;

        printf("\nENTER THE EMAIL ✉️ : "); // get the email address from the user
        scanf(" %49[^\n]", temp.email);

        len = strlen(temp.email); // calculate the email length

        for (int i = 0; temp.email[i] != '\0'; i++)
        {
            if (temp.email[i] == '@') // check whether more than one @ symbol is entered
            {
                atCount++;
                atPos = i;
            }
            else if (temp.email[i] == '.') // check the position of each dot
            {
                //
            }
            else if ((temp.email[i] >= 'a' && temp.email[i] <= 'z') || (temp.email[i] >= '0' && temp.email[i] <= '9'))
            {
                //
            }
            else
            {
                printf("❌ ONLY LOWERCASE LETTERS, DIGITS, DOT AND @ ARE ALLOWED! 🚨\n"); // display an error if the email format is invalid
                valid = 0;
                break;
            }
        }

        // CHECK @ SYMBOL
        if (valid == 1)
        {
            if (atCount == 0)
            {
                printf("❌ @ SYMBOL IS MISSING! 🚨\n");
                valid = 0;
            }
            else if (atCount > 1)
            {
                printf("❌ ONLY ONE @ SYMBOL IS ALLOWED! 🚨\n");
                valid = 0;
            }
            else if (atPos == 0 || atPos == len - 1)
            {
                printf("❌ ENTER TEXT BEFORE AND AFTER @! 🚨\n");
                valid = 0;
            }
        }

        // CHECK DOT POSITION AND CONSECUTIVE DOTS
        if (valid == 1)
        {
            for (int i = 0; i < len; i++)
            {
                if (temp.email[i] == '.')
                {
                    if (i == 0 || i == len - 1 || temp.email[i + 1] == '.' || temp.email[i - 1] == '.' || i == atPos - 1 || i == atPos + 1)
                    {
                        printf("❌ DOT POSITION IS INVALID! 🚨\n");
                        valid = 0;
                        break;
                    }

                    if (i > atPos)
                    {
                        dotFound = 1;
                    }
                }
            }

            if (valid == 1 && dotFound == 0) // check whether a dot exists after @
            {
                printf("❌ DOT IS REQUIRED AFTER @! 🚨\n");
                valid = 0;
            }
        }

        attempts++;

        if (valid == 0 && attempts < 5)
        {
            printf("⚠️ ATTEMPTS REMAINING: %d 🚨\n", 5 - attempts); // display the remaining attempts
        }

    } while (valid == 0 && attempts < 5);

    if (valid == 0)
    {
        printf("❌ EMAIL VALIDATION FAILED AFTER 5 ATTEMPTS! 🚨\n"); // stop creating the contact if email validation fails
        return;
    }

    if (addressBook->contactCount < 100) // store the temporary contact in the address book
    {
        addressBook->contacts[addressBook->contactCount] = temp;

        addressBook->contactCount++; // increase the contact count

        printf("\n✅ CONTACT ADDED SUCCESSFULLY!\n");
    }
}
//=============================== SEARCH CONTACT ==============================================

void searchContact(AddressBook *addressBook)
{
    int choice;
    int found = 0;
    char temp[50];

    printf("\n========= 🔍  SEARCH CONTACT ===========\n");

    // STEP 1: SEARCH MENU
    printf("\n1. SEARCH BY NAME\n");
    printf("2. SEARCH BY PHONE\n");
    printf("3. SEARCH BY EMAIL\n");
    printf("\n------------------------------------------\n");
    printf("\n👉 ENTER YOUR CHOICE : "); // get the user's search choice

    scanf("%d", &choice);

    // STEP 2: GET SEARCH INPUT
    switch (choice)
    {
    case 1:
        printf("ENTER THE NAME : ");
        scanf(" %49[^\n]", temp);
        break;

    case 2:
        printf("ENTER THE PHONE NUMBER : ");
        scanf(" %19[^\n]", temp);
        break;

    case 3:
        printf("ENTER THE EMAIL : ");
        scanf(" %49[^\n]", temp);
        break;

    default:
        printf("❌ INVALID CHOICE!\n");
        return;
    }

    // STEP 3: SEARCH CONTACT
    for (int i = 0; i < addressBook->contactCount; i++) // search all contacts using a loop
    {
        int match = 0;

        switch (choice)
        {
        case 1:
            if (strcmp(temp, addressBook->contacts[i].name) == 0) // compare the search value with the contact name
                match = 1;
            break;

        case 2:
            if (strcmp(temp, addressBook->contacts[i].phone) == 0) // compare the search value with the contact phone number
                match = 1;
            break;

        case 3:
            if (strcmp(temp, addressBook->contacts[i].email) == 0) // compare the search value with the contact email
                match = 1;
            break;
        }

        // STEP 4: DISPLAY CONTACT
        if (match == 1) // display the matching contact details
        {
            found++;

            printf("\n✅ CONTACT FOUND!\n");
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Mail  : %s\n", addressBook->contacts[i].email);
        }
    }

    // STEP 5: NOT FOUND
    if (found == 0)
    {
        printf("\n❌ CONTACT NOT FOUND!\n"); // display a message if no contact is found
    }
}
//========================= EDIT CONTACT ====================================

void editContact(AddressBook *addressBook)
{
    int searchChoice, editChoice; // declare variables for searching and editing
    int matches[MAX_CONTACTS];
    int found = 0;
    int selected = -1;
    int valid;

    char searchValue[50];
    Contact temp;

    printf("\n========== ✏️  EDIT CONTACT ==========\n"); // display the edit contact menu
    printf("1. 🔍 SEARCH BY NAME\n");
    printf("2. 📱 SEARCH BY PHONE\n");
    printf("3. 📧 SEARCH BY EMAIL\n");
    printf("-----------------------------------------\n");
    printf("👉 ENTER YOUR CHOICE: "); // get the user's search choice

    if (scanf("%d", &searchChoice) != 1)
    {
        printf("\n❌ ERROR: INVALID INPUT! ENTER A NUMBER.\n");
        while (getchar() != '\n')
            ;
        return;
    }

    if (searchChoice < 1 || searchChoice > 3)
    {
        printf("\n⚠️  ERROR: INVALID CHOICE! SELECT 1, 2 OR 3.\n");
        return;
    }
    // ask the user to enter the old name, phone or email
    if (searchChoice == 1)
        printf("\n👤 ENTER OLD NAME: ");
    else if (searchChoice == 2)
        printf("\n📱 ENTER OLD PHONE NUMBER: ");
    else
        printf("\n📧 ENTER OLD EMAIL: ");

    scanf(" %49[^\n]", searchValue);

    // SEARCH CONTACT
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if ((searchChoice == 1 && strcmp(searchValue, addressBook->contacts[i].name) == 0) ||
            (searchChoice == 2 && strcmp(searchValue, addressBook->contacts[i].phone) == 0) ||
            (searchChoice == 3 && strcmp(searchValue, addressBook->contacts[i].email) == 0))
        {
            matches[found] = i; // get the old contact details
            found++;
        }
    }

    if (found == 0)
    {
        printf("\n❌ ERROR: CONTACT NOT FOUND!\n");
        printf("⚠️ PLEASE CHECK THE OLD DETAILS AND TRY AGAIN.\n");
        return;
    }

    // DISPLAY MATCHING CONTACTS
    printf("\n========== ✅ CONTACT FOUND ==========\n");

    for (int i = 0; i < found; i++)
    {
        int index = matches[i]; // store matching contact indexes in the matches array

        printf("\n📌 INDEX : %d\n", index);
        printf("👤 NAME  : %s\n", addressBook->contacts[index].name);
        printf("📱 PHONE : %s\n", addressBook->contacts[index].phone);
        printf("📧 EMAIL : %s\n", addressBook->contacts[index].email);
        printf("-------------------------------------\n");
    }

    // SELECT CONTACT
    if (found == 1)
    {
        selected = matches[0];
    }
    else
    {
        int enteredIndex;
        int indexFound = 0;

        printf("\n⚠️ MULTIPLE CONTACTS FOUND!\n");
        printf("👉 ENTER THE INDEX YOU WANT TO EDIT: ");

        if (scanf("%d", &enteredIndex) != 1)
        {
            printf("\n❌ ERROR: INVALID INDEX INPUT!\n");
            while (getchar() != '\n')
                ;
            return;
        }

        for (int i = 0; i < found; i++)
        {
            if (enteredIndex == matches[i])
            {
                selected = matches[i];
                indexFound = 1;
                break;
            }
        }

        if (indexFound == 0)
        {
            printf("\n❌ ERROR: INVALID INDEX!\n");
            printf("⚠️ PLEASE SELECT AN INDEX FROM THE DISPLAYED CONTACTS.\n");
            return;
        }
    }

    temp = addressBook->contacts[selected];

    // EDIT MENU
    printf("\n========== ✏️ EDIT MENU ==========\n"); // display the edit menu
    printf("1. 👤 EDIT NAME\n");
    printf("2. 📱 EDIT PHONE\n");
    printf("3. 📧 EDIT EMAIL\n");
    printf("4. 📝 EDIT ALL DETAILS\n");
    printf("---------------------------------\n");
    printf("👉 ENTER YOUR CHOICE: ");

    if (scanf("%d", &editChoice) != 1) // get the user's edit choice
    {
        printf("\n❌ ERROR: INVALID INPUT! ENTER A NUMBER.\n");
        while (getchar() != '\n')
            ;
        return;
    }

    if (editChoice < 1 || editChoice > 4)
    {
        printf("\n⚠️ ERROR: INVALID CHOICE! SELECT 1 TO 4.\n");
        return;
    }

    // EDIT NAME
    if (editChoice == 1 || editChoice == 4)
    {
        int attempts = 0;

        while (attempts < 5)
        {
            valid = 1;

            printf("\n👤 ENTER NEW NAME: ");
            scanf(" %49[^\n]", temp.name);

            if (strlen(temp.name) < 3) // check whether the name has at least 3 characters
            {
                printf("\n❌ ERROR: NAME MUST CONTAIN AT LEAST 3 CHARACTERS.\n");
                valid = 0;
            }

            for (int i = 0; temp.name[i] != '\0'; i++)
            {
                if (!isalpha((unsigned char)temp.name[i]) && temp.name[i] != ' ')
                {
                    printf("\n❌ ERROR: NAME SHOULD CONTAIN LETTERS AND SPACES ONLY.\n");
                    valid = 0;
                    break;
                }
            }

            if (valid)
                break;

            attempts++;
            printf("⚠️ ATTEMPTS LEFT: %d\n", 5 - attempts); // allow up to 5 attempts to enter a valid name
        }

        if (!valid)
        {
            printf("\n❌ ERROR: NAME UPDATE FAILED!\n");
            return;
        }
    }

    // EDIT PHONE
    if (editChoice == 2 || editChoice == 4)
    {
        int attempts = 0;

        while (attempts < 5)
        {
            valid = 1;

            printf("\n📱 ENTER NEW PHONE NUMBER: ");
            scanf(" %19[^\n]", temp.phone);

            if (strlen(temp.phone) != 10 ||
                temp.phone[0] < '6' || temp.phone[0] > '9') // check whether the phone number starts with 6 to 9
            {
                printf("\n❌ ERROR: ENTER A VALID 10-DIGIT PHONE NUMBER STARTING FROM 6 TO 9.\n");
                valid = 0;
            }

            for (int i = 0; temp.phone[i] != '\0'; i++)
            {
                if (!isdigit((unsigned char)temp.phone[i]))
                {
                    printf("\n❌ ERROR: PHONE NUMBER SHOULD CONTAIN DIGITS ONLY.\n");
                    valid = 0;
                    break;
                }
            }

            // CHECK DUPLICATE PHONE
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (i != selected && strcmp(temp.phone, addressBook->contacts[i].phone) == 0) // check whether the phone number already exists
                {
                    printf("\n❌ ERROR: PHONE NUMBER ALREADY EXISTS!\n");
                    valid = 0;
                    break;
                }
            }

            if (valid)
                break;

            attempts++;
            printf("⚠️ ATTEMPTS LEFT: %d\n", 5 - attempts); // allow up to 5 attempts to enter a valid phone number
        }

        if (!valid)
        {
            printf("\n❌ ERROR: PHONE UPDATE FAILED!\n");
            return;
        }
    }

    // EDIT EMAIL
    if (editChoice == 3 || editChoice == 4)
    {
        int attempts = 0;

        while (attempts < 5)
        {
            valid = 1;
            int atCount = 0;
            int atPos = -1;
            int dotFound = 0;

            printf("\n📧 ENTER NEW EMAIL: ");
            scanf(" %49[^\n]", temp.email);

            for (int i = 0; temp.email[i] != '\0'; i++)
            {
                if (temp.email[i] == '@')
                {
                    atCount++;
                    atPos = i;
                }

                if (!islower((unsigned char)temp.email[i]) && !isdigit((unsigned char)temp.email[i]) && temp.email[i] != '.' && temp.email[i] != '@')
                {
                    printf("\n❌ ERROR: EMAIL SHOULD CONTAIN LOWERCASE LETTERS, DIGITS, DOT AND @ ONLY.\n");
                    valid = 0;
                    break;
                }
            }

            if (atCount != 1 || atPos == 0 || temp.email[atPos + 1] == '\0')
            {
                printf("\n❌ ERROR: EMAIL MUST CONTAIN EXACTLY ONE @ WITH TEXT BEFORE AND AFTER IT.\n");
                valid = 0;
            }

            for (int i = atPos + 1; valid && temp.email[i] != '\0'; i++)
            {
                if (temp.email[i] == '.' && i > atPos + 1 && temp.email[i + 1] != '\0')
                {
                    dotFound = 1;
                    break;
                }
            }

            if (valid && dotFound == 0)
            {
                printf("\n❌ ERROR: EMAIL MUST CONTAIN A DOT AFTER @.\n");
                valid = 0;
            }

            // CHECK DUPLICATE EMAIL
            for (int i = 0; valid && i < addressBook->contactCount; i++)
            {
                if (i != selected && strcmp(temp.email, addressBook->contacts[i].email) == 0)
                {
                    printf("\n❌ ERROR: EMAIL ALREADY EXISTS!\n");
                    valid = 0;
                    break;
                }
            }

            if (valid)
                break;

            attempts++;
            printf("⚠️ ATTEMPTS LEFT: %d\n", 5 - attempts); // allow up to 5 attempts to enter a valid email
        }

        if (!valid)
        {
            printf("\n❌ ERROR: EMAIL UPDATE FAILED!\n");
            return;
        }
    }

    // UPDATE CONTACT
    addressBook->contacts[selected] = temp;

    printf("\n============ 🎉 SUCCESS ===========\n"); // update the selected contact with the new details
    printf("✅ CONTACT UPDATED SUCCESSFULLY!\n");
    printf("--------------------------------------\n");
    printf("👤 NAME  : %s\n", temp.name);
    printf("📱 PHONE : %s\n", temp.phone);
    printf("📧 EMAIL : %s\n", temp.email);
    printf("=====================================\n");
}
//============================  DELETE CONTACT  ===================================

void deleteContact(AddressBook *addressBook) // function definition
{
    int choice;
    int found = 0;
    int selected = -1;
    int matches[MAX_CONTACTS];

    char searchValue[50];
    char confirmation[10];

    printf("\n==========  🗑️  DELETE CONTACT ==========\n"); // declare variables for searching and deletion
    printf("1. 👤 SEARCH BY NAME\n");
    printf("2. 📱 SEARCH BY PHONE\n");
    printf("3. 📧 SEARCH BY EMAIL\n");
    printf("--------------------------------------------\n");
    printf("👉 ENTER YOUR CHOICE: ");

    if (scanf("%d", &choice) != 1) // get the user's search choice
    {
        printf("\n❌  ERROR: INVALID INPUT! ENTER A NUMBER.\n");
        while (getchar() != '\n')
            ;
        return;
    }

    if (choice < 1 || choice > 3)
    {
        printf("\n❌  ERROR: INVALID CHOICE! SELECT 1, 2 OR 3.\n"); // check whether the user entered a valid number
        return;
    }

    if (addressBook->contactCount == 0)
    {
        printf("\n⚠️  NO CONTACTS AVAILABLE TO DELETE!\n"); // check whether contacts are available
        return;
    }

    // GET OLD VALUE
    if (choice == 1)
        printf("\n👤  ENTER NAME TO DELETE: ");
    else if (choice == 2)
        printf("\n📱  ENTER PHONE NUMBER TO DELETE: ");
    else
        printf("\n📧  ENTER EMAIL TO DELETE: ");

    scanf(" %49[^\n]", searchValue); // get the name, phone number or email from the user

    // SEARCH CONTACT
    for (int i = 0; i < addressBook->contactCount; i++) // search for matching contacts
    {
        if ((choice == 1 && strcmp(searchValue, addressBook->contacts[i].name) == 0) || (choice == 2 && strcmp(searchValue, addressBook->contacts[i].phone) == 0) ||
            (choice == 3 && strcmp(searchValue, addressBook->contacts[i].email) == 0))
        {
            matches[found] = i;
            found++;
        }
    }

    // CHECK CONTACT FOUND
    if (found == 0)
    {
        printf("\n❌  CONTACT NOT FOUND! 🚨\n");
        printf("⚠️  PLEASE CHECK THE DETAILS AND TRY AGAIN.\n");
        return;
    }

    // DISPLAY MATCHING CONTACTS
    printf("\n========== ✅  CONTACT FOUND ==========\n");

    for (int i = 0; i < found; i++)
    {
        int index = matches[i]; // ask the user to select an index if multiple contacts are found

        printf("\n📌  INDEX : %d\n", index);
        printf("👤  NAME  : %s\n", addressBook->contacts[index].name);
        printf("📱  PHONE : %s\n", addressBook->contacts[index].phone);
        printf("📧  EMAIL : %s\n", addressBook->contacts[index].email);
        printf("--------------------------------------\n");
    }

    // SELECT CONTACT
    if (found == 1)
    {
        selected = matches[0];
    }
    else
    {
        int enteredIndex;
        int validIndex = 0;

        printf("\n⚠️  MULTIPLE CONTACTS FOUND!\n");
        printf("👉  ENTER THE INDEX YOU WANT TO DELETE: "); // ask the user to select an index if multiple contacts are found

        if (scanf("%d", &enteredIndex) != 1)
        {
            printf("\n❌  ERROR: INVALID INDEX INPUT!\n");
            while (getchar() != '\n')
                ;
            return;
        }

        for (int i = 0; i < found; i++)
        {
            if (enteredIndex == matches[i])
            {
                selected = matches[i]; // validate the selected index
                validIndex = 1;
                break;
            }
        }

        if (validIndex == 0)
        {
            printf("\n❌  ERROR: INVALID INDEX!\n");
            printf("⚠️  PLEASE SELECT A DISPLAYED INDEX.\n");
            return;
        }
    }

    // CONFIRM DELETE
    printf("\n⚠️  ARE YOU SURE YOU WANT TO DELETE THIS CONTACT?\n");
    printf("👉  TYPE YES TO DELETE OR NO TO CANCEL: ");

    scanf(" %9s", confirmation);

    if (strcmp(confirmation, "YES") == 0 || strcmp(confirmation, "Yes") == 0 || strcmp(confirmation, "yes") == 0)
    {
        // DELETE SELECTED CONTACT
        for (int i = selected; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }

        addressBook->contactCount--;

        printf("\n========== 🎉 SUCCESS ==========\n");
        printf("✅  CONTACT DELETED SUCCESSFULLY!\n");
        printf("================================\n");
    }
    else if (strcmp(confirmation, "NO") == 0 || strcmp(confirmation, "No") == 0 || strcmp(confirmation, "no") == 0)
    {
        printf("\n❎  CONTACT DELETION CANCELLED!\n");
    }
    else
    {
        printf("\n❌  INVALID CONFIRMATION! TYPE YES OR NO.\n"); // cancel deletion if the user enters no.
        printf("⚠️  CONTACT NOT DELETED.\n");                     // display an error for invalid confirmation
    }
}
