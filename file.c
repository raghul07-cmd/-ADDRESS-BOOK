#include <stdio.h>
#include "contact.h"

//======================== SAVECONTACTS TO CSV ===================================
void saveContactsToCSV(AddressBook *addressBook)// save all contacts to the csv file
{
    FILE *fp = fopen("contacts.csv", "w");// open the csv file in write mode

    if (fp == NULL)
    {
        printf("❌ ERROR OPENING CSV FILE!\n");
        return;
    }

    fprintf(fp, "NAME,PHONE,EMAIL\n");

    for (int i = 0; i < addressBook->contactCount; i++) // loop through all stored contacts
    {
        fprintf(fp, "%s,%s,%s\n",addressBook->contacts[i].name, addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    fclose(fp); // close the csv file
    printf("\n✅ CONTACTS SAVED TO CSV SUCCESSFULLY!\n");
}

void loadContactsFromCSV(AddressBook *addressBook)// load contacts from the csv file
{
    FILE *fp = fopen("contacts.csv", "r"); // open the csv file in read mode

    if (fp == NULL)
    {
        addressBook->contactCount = 0;
        return;
    }

    char line[150]; // declare an array to store each line from the csv file

    fgets(line, sizeof(line), fp);

    addressBook->contactCount = 0;// reset the contact count before loading contacts

    while (addressBook->contactCount < MAX_CONTACTS &&
           fgets(line, sizeof(line), fp) != NULL)
    {
        Contact *temp = &addressBook->contacts[addressBook->contactCount];

        if (sscanf(line, " %49[^,],%19[^,],%49[^\n]",temp->name, temp->phone, temp->email) == 3)// read the name, phone number and email from the current line
        {
            addressBook->contactCount++;
        }
    }

    fclose(fp);  // close the csv file
}