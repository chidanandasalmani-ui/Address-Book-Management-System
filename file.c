#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE* fptr = fopen("contacts.txt","w");
    if(fptr==NULL)
    {
        printf("File opening Error");
        return;
    }
    fprintf(fptr, "%d\n",addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fptr, "%s,%s,%s\n",addressBook->contacts[i].name,
                                    addressBook->contacts[i].phone,
                                    addressBook->contacts[i].email);
    }
    fclose(fptr);
    printf(GREEN "Contacts Saved Successfully!!\n" RESET);
}

void loadContactsFromFile(AddressBook *addressBook) {
    //int file_contacts;

    FILE* fp = fopen("contacts.txt","r");
    if(fp==NULL)
    {
        printf("file Opening Error");
        return;
    }
    if(fscanf(fp, "%d\n", &addressBook->contactCount)!=1)
    {
        addressBook->contactCount=0;
    }
        for(int i=0; i<addressBook->contactCount; i++)
        {
            fscanf(fp, "%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,
                                            addressBook->contacts[i].phone,
                                            addressBook->contacts[i].email);
        }
    fclose(fp);
}