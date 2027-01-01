#include <stdio.h>
// #include <std_ext.h>
#include "contact.h"

int main() 
{
    int choice;
    int ch;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do 
    {
        printf(CYAN "\n----:Address Book Menu:----\n" RESET);
        printf(BLUE "1. Create contact\n" RESET);
        printf(BLUE "2. Search contact\n" RESET);
        printf(BLUE "3. Edit contact\n" RESET);
        printf(BLUE "4. Delete contact\n" RESET);
        printf(BLUE "5. List all contacts\n" RESET);
    	printf(BLUE "6. Save and Exit\n" RESET);		
        // printf("7. Exit\n");
        printf(GREEN "Enter your choice: " RESET);
        scanf("%d", &choice);
        // __fpurge(stdin);
        while((ch = getchar()) != '\n' && ch != EOF)
        {
            choice=7;
        }
        switch (choice) 
        {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:          
                listContacts(&addressBook);
                break;
            case 6:
                printf(GREEN "Saving and Exiting...\n" RESET);
                saveContactsToFile(&addressBook);
                break;
            default:
                printf(RED "Invalid choice. Please try again.\n" RESET);
        }
    } while (choice != 6);
    
    return 0;
}
