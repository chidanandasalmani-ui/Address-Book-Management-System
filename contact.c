#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
void listContacts(AddressBook *addressBook) 
{
    for (int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for (int j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            if (strcmp(addressBook->contacts[j].name,
                       addressBook->contacts[j + 1].name) > 0)
            {
                Contact temp;

                temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }
    // if(addressBook->contactCount==0)
    // {
    //     printf("No Contacts Found");
    //     return;
    // }
    // else{
        printf("\n");
        printf("===========================================================================\n");
        printf("|                              CONTACT LIST                               |\n");
        printf("===========================================================================\n");
        printf("+----------------------+--------------------+-----------------------------+\n");
        printf(BLUE "|        NAME          |      MOBILE NO     |          EMAIL ID           |\n" RESET);
        printf("+----------------------+--------------------+-----------------------------+\n");

        for(int i=0;i<addressBook->contactCount;i++)
        {
            printf(YELLOW "|%-22s|%-20s|%-29s|\n" RESET,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            printf("+----------------------+--------------------+-----------------------------+\n");
        }
        // printf("+----------------------+--------------------+-----------------------------+\n");
        printf("\n");
        printf(MAGENTA "Total Number of Contacts-> " RESET "%d",addressBook->contactCount);
        printf("\n");

        // for(int i=0;i<addressBook->contactCount;i++)
        // {
        //     printf("%s\t%s\t%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        // }
        // printf("Total Number of Contacts:%d",addressBook->contactCount);
// }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}
int is_valid_name(char* name)
{
    int char_count=0;
    while(*name!='\0')
    {
        if((*name>='A'&&*name<='Z')||(*name>='a'&&*name<='z')||*name==' ')
        {
            char_count++;
        }
        else
        {
            return 0;
        }
        name++;
    }
        if(char_count>=3)
        {
            return 1;
        }
        else
        {
            return 0;
        }
}
int is_phone_valid(char *phone)
{
    int len=0;
    int repeat =0;
    while(*phone != '\0')
    {
        if(phone[0]=='0')
        {
            return 0;
        }
        if(*phone < '0' || *phone > '9')
        {
            return 0;
        }
        if(*(phone+1) !='\0' && *phone==*(phone+1))
        {
            repeat++;
        }
        len++;
        phone++;
    }
    if(len==10 && repeat<6)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
int is_phone_unique(AddressBook *addressBook, char *phone, int index)
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0)
        {
            return 0;
        }
    }
    return 1;
}
int is_email_unique(AddressBook *addressBook, char *email, int index)
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,email)==0)
        {
            return 0;
        }
    }
    return 1;
}
int is_email_valid(char* email)
{
    // int len=strlen( email);
    int at=0;
    // int dot=0;
    // int length=0;
    int length = strlen(email);
    char *ptr=email;
    while(*ptr!='\0')
    {
        if( *ptr>='A'&& *ptr<='Z')
        {
            return 0;
        }
        if( *ptr=='@')
        {
            at++;
        }
        // if(*email=='.')
        // {
        //     dot++;
        // }
        // length++;
        ptr++;
    }
    if(at==1 &&
        length>=8 &&
        email[length-1]=='m'&&
        email[length-2]=='o'&&
        email[length-3]=='c'&&
        email[length-4]=='.')
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    int flag_name=1;
    do{
        printf(CYAN "Enter the name: " RESET);
        scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
        if(is_valid_name(addressBook->contacts[addressBook->contactCount].name))
        {
            flag_name=0;
        }
        else
        {
            printf(RED "Invalid Name!!\n" RESET);
            flag_name=1;
        }
    }while(flag_name);

    int flag_phone=1;
    do{
        printf(CYAN "Enter Phone Number: " RESET);
        scanf("%14s",addressBook->contacts[addressBook->contactCount].phone);
        if(!is_phone_valid(addressBook->contacts[addressBook->contactCount].phone))
        {
            printf(RED "Invalid Mobile Number!!\n" RESET);
            flag_phone=1;
        }
        else if(!is_phone_unique(addressBook,addressBook->contacts[addressBook->contactCount].phone, -1))
        {
            printf(RED "Mobile Number alraedy Exits!!\n" RESET);
        }
        else
        {
            flag_phone=0;
        }
    }while(flag_phone);

    int flag_email=1;
    do{
        printf(CYAN "Enter Email id: " RESET);
        scanf("%s",addressBook->contacts[addressBook->contactCount].email);
        if(!is_email_valid(addressBook->contacts[addressBook->contactCount].email))
        {
            printf(RED "Invalid Email id!!\n" RESET);
            flag_email=1;
        }
        else if(!is_email_unique(addressBook,addressBook->contacts[addressBook->contactCount].email, -1))
        {
            printf(RED "Email ID already exits!!\n" RESET);
        }
        else
        {
            flag_email=0;
        }
    }while(flag_email);

    addressBook->contactCount++;
    printf(GREEN "Contact created successfully!!\n" RESET);
}

int search_by_name(AddressBook*addressBook, int* j, int* found)
{
    char name[50];
    printf(CYAN "Enter the name you wanted to search: " RESET);
    scanf(" %[^\n]",name);
    int flag=0;
    for(int i=0; i<addressBook->contactCount;i++)
    {
        if(strstr(addressBook->contacts[i].name,name)!=NULL)
        {
            flag++;
            printf("%d %s %s %s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            *found=1;
        }
    }
    if(flag==0)
    {
        printf(RED "Contact not found!!" RESET);
    }
    printf(BLUE "Do you want to Continue(1-Yes/0-No)" RESET);
    scanf("%d",j);
}
int search_by_phone(AddressBook*addressBook, int* j, int* found)
{
    char phone[15];
    printf(CYAN "Enter the phone N0. you wanted to search: " RESET);
    scanf("%s",phone);
    int flag=0;
    for(int i=0; i<addressBook->contactCount;i++)
    {
        if(strstr(addressBook->contacts[i].phone,phone)!=NULL)
        {
            flag++;
            printf("%d %s %s %s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            *found=1;
        }
    }
    if(flag==0)
    {
        printf(RED "Contact not found!!" RESET);
    }
    printf(BLUE "Do you want to Continue(1-Yes/0-No)" RESET);
    scanf("%d",j);
}
int search_by_email(AddressBook*addressBook, int* j, int* found)
{
    char email[50];
    printf(CYAN "Enter the Email ID you wanted to search: " RESET);
    scanf("%s",email);
    int flag=0;
    for(int i=0; i<addressBook->contactCount;i++)
    {
        if(strstr(addressBook->contacts[i].email,email)!=NULL)
        {
            flag++;
            printf("%d %s %s %s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            *found=1;
        }
    }
    if(flag==0)
    {
        printf(RED "Contact not found!!" RESET);
    }
    printf(BLUE "Do you want to Continue(1-Yes/0-No)" RESET);
    scanf("%d",j);
}
int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int j=1;
    int found=0;
    while(j)
    {
        int opt;
        printf(YELLOW "1. Search by name\n" RESET);
        printf(YELLOW "2. Search by number\n" RESET);
        printf(YELLOW "3. Search by email\n" RESET);
        scanf("%d",&opt);

        switch(opt)
        {
            case 1: search_by_name(addressBook,&j,&found);
                break;
            case 2: search_by_phone(addressBook,&j,&found);
                break;
            case 3: search_by_email(addressBook,&j,&found);
                break;
            default: printf(RED "Invalid option entry!!" RESET);
                break;
        }
    
    if(found!=0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
    }
}

// int is_phone_unique_edit(AddressBook *addressBook, char*phone, int index)
// {
//     for(int i=0;i<addressBook->contactCount;i++)
//     {
//         if(i!=index&&strcmp(addressBook->contacts[i].phone,phone)==0)
//         {
//             return 0;
//         }
//     }
//     return 1;
// }
// int is_email_unique_edit(AddressBook *addressBook, char*email, int index)
// {
//     for(int i=0;i<addressBook->contactCount;i++)
//     {
//         if(i!=index&&strcmp(addressBook->contacts[i].email,email)==0)
//         {
//             return 0;
//         }
//     }
//     return 1;
// }
void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    printf(BLUE "Search by name/phone no./Email id which you want to edit: \n" RESET);
    int ret=searchContact(addressBook);
    if(ret==0)
    {
        return;
    }
    else
    {
        int index;

        printf(CYAN "Enter the contact Si.No you want to edit: " RESET);
        scanf("%d",&index);
        index=index-1;
        int opt;
        printf(BLUE "1. Edit name\n");
        printf("2. Edit phone No.\n");
        printf("3. Edit Email ID\n" RESET);
        printf(CYAN "\nEnter a option what you want to edit: " RESET);
        scanf("%d",&opt);
        switch(opt)
        {
            case 1:
            {
                int flag_name=0;
                do{
                    char name[20];
                    printf(CYAN "Enter new name: " RESET);
                    scanf(" %[^\n]",name);
                    int ret_n=is_valid_name(name);
                    if(ret_n==0)
                    {
                        printf(RED "Invalid name!!\n" RESET);
                        flag_name=1;
                    }
                    else
                    {
                        strcpy(addressBook->contacts[index].name,name);
                    }
                }while(flag_name);
                break;
            }
            case 2:
            {
                int flag_phone=1;
                do{
                    char phone[15];
                    printf(CYAN "Enter new Phone No.: " RESET);
                    scanf("%s",phone);
                    // int ret_p=is_phone_valid(phone);
                    // for(int i=0; i<addressBook->contactCount;i++)
                    // {
                    //     if(strcmp(addressBook->contacts[i].phone,phone))
                    //     {
                    //         printf("This Mobile Number is already exits Try different email id!!");
                    //     }
                    // flag_phone=1;
                    // }
                    if(!is_phone_valid(phone))
                    {
                        printf(RED "Invalid Phone No.!!\n" RESET);
                        flag_phone=1;
                    }
                    else if(!is_phone_unique(addressBook, phone, index))
                    {
                        printf(RED "Mobile Number alraedy Exits!!\n" RESET);
                    }
                    else
                    {
                        strcpy(addressBook->contacts[index].phone,phone);
                        flag_phone=0;
                    }
                }while(flag_phone);
                break;
            }
            case 3:
            {
                int flag_email=1;
                do{
                    char email[50];
                    printf(CYAN "Enter new Email ID: " RESET);
                    scanf("%s",email);
                    // int ret_e=is_email_valid(email);
                    if(!is_email_valid(email))
                    {
                        printf(RED "Invalid Email ID!!\n" RESET);
                        flag_email=1;
                    }
                    else if(!is_email_unique(addressBook, email, index))
                    {
                        printf(RED "This Email already Exists!!\n" RESET);
                    }
                    else
                    {
                        strcpy(addressBook->contacts[index].email,email);
                        flag_email=0;
                    }
                }while(flag_email);
                break;
            }
            default:
                printf(RED "Invalid Choice: " RESET);
        }
    }
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
   printf(BLUE "Search by name/Phone No./Email id which you want to delete:\n" RESET);
   int ret=searchContact(addressBook);
    if(ret==0)
    {
        return;
    }
    else
    {
        int index;
        printf(CYAN "Enter the contact Si.No you want to delete: " RESET);
        scanf("%d",&index);
        index = index-1;
        for(int i = index; i < addressBook->contactCount - 1; i++)
         {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
         }
        // decrement the contactcount of addressbook
         addressBook->contactCount = addressBook->contactCount - 1;
         printf(GREEN "Contact deleted\n" RESET);
    }
}