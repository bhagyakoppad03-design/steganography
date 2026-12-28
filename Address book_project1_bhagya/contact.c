#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
//#include "populate.h"

void listContacts(AddressBook *addressBook) 
 // Sort contacts based on the chosen criteria
{
    for(int i = 0 ; i < addressBook -> contactCount - 1 ; i++)
    {
        for(int j = 0 ; j < addressBook -> contactCount - 1 - i ; j++)
        {
            if(strcasecmp(addressBook -> contacts[j].name, addressBook -> contacts[j + 1].name) > 0)
            {
                Contact temp = addressBook -> contacts[j];
                addressBook -> contacts[j] = addressBook -> contacts[j + 1];
                addressBook -> contacts[j + 1] = temp;
            }
        }
    }
    if((addressBook -> contactCount) == 0)
    {
        printf("No contacts available!!\n");
        return ;
    }
    //list
    printf("\n----------------------------------------------------------------------------\n");
    printf("%-5s %-20s %-15s %-25s\n\n", "S.No", "Name", "Phn.No", "Email");
    printf("\n----------------------------------------------------------------------------\n");
    for(int i = 0 ; i < addressBook -> contactCount ; i++)
    {
        printf("%-5d %-20s %-15s %-25s\n\n", i + 1, addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
    }
    printf("\n----------------------------------------------------------------------------\n");
    return ;
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
 //   populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

int validate_name(char *name)
{

    int i = 0;
    int len;
    if(name[0] == '\0')
    {
        printf("Invaild!! Name cannot be empty");
        return 0;
    }
    len = strlen(name);
    if(len < 4)
    {
        printf("Name should contain more than 4 characters\n");
        return 0;
    }
    for(i = 0 ; name[i] != '\0' ; i++)
    {
    if(!((name[i] >= 'A' && name[i] <= 'Z')||
(name[i] >= 'a' && name[i] <= 'z')) ||
(name[i] >= '0' && name[i] <= '9'))
{
    printf("Name must contain only alphabets\n");
    return 0;
}
}// invalid

    return 1;
}// valid.

int validate_phone(char *mobile, AddressBook *addressBook)
{
    int len, i;
    len = strlen(mobile);
    if(len < 10 || len > 10)
    {
        printf("Nmuber should contain 10 didgits\n");
        return 0;
    }//check the length
         // != 10  ==> return 0 (invalid)
    for(i = 0 ; mobile[i] != '\0' ; i++)
    {
        if(!((mobile[i] >= '0' && mobile[i] <= '9')))
        {
            printf("Invalid!!Phone number must contain only digits\n");
            return 0;
        }
    }
    for(i = 0 ;mobile[i] != '\0' ; i++)
    {
        if(!((mobile[0] >= '6' && mobile[0] <= '9')))
        {
            printf("Invalid!!phone number should start with 6 7 8 9\n");
            return 0;
        }
    }
    //Duplicate check
    for(i = 0 ; i < addressBook -> contactCount ; i++)
    {
        if(strcmp(mobile , addressBook -> contacts[i].phone) == 0)
        {
            printf("Invalid!! Number already exists\n");
            return 0;
        }
    }
    // Loop till str[i] != '\0'
    //     check the str[i] is not in the rage '0' to '9'
    //         return 0; invalid

    // check unique or not
    //     not => return 0;

     return 1; // valid;
}

int validate_email(char *email, AddressBook *addressBook)
{
    int i;
    int at_count = 0;
    int at_pos = -1;
    int dot_pos = -1;
    
    if(email[0] >= 'A' && email[0] <= 'Z')
    {
        printf("Invalid!!No uppercase are used\n");
        return 0;
    }

    if(!(email[0] >= 'a' && email[0] <= 'z'))
    {
        return 0;
    }

    for(i = 0 ; email[i] != '\0' ; i++)
    {
        if(!((email[i] >= 'a' && email[i] <= 'z') ||
        (email[i] >= '0' && email[i] <= '9') ||
        (email[i] == '@') ||
        (email[i] == '.')))
        {
            printf("Invalid symbols\n");
            return 0;
        }
        if(email[i] == '@')
        {
            at_count++;
            at_pos = i;
        }
    }
    if(at_count != 1)
    {
        printf("Invalid!!Email should have only one '@'\n");
        return 0;
    }
    
    for(i = at_pos + 1 ; email[i] != '\0' ; i++)
    {
        if(email[i] == '.')
        {
            dot_pos = i;
            break;
        }
    }
        if(dot_pos == -1)
            {
                printf("Invalid!! Missing '.' after '@'\n");
                return 0;
            }

        if(dot_pos == at_pos + 1)
        {
            printf("Invalid!!mail should contain characters between '@' and '.'\n");
            return 0;
        }
    
    for(i = at_pos + 1 ; i < dot_pos ; i++)
    {
        if(!((email[i] >= 'a' && email[i] <= 'z')) ||
       (email[i] >= '0' && email[i] <= '9'))
        {
            printf("Invalid domain name\n");
            return 0;
        }
    }
    for(i = dot_pos + 1 ; email[i] != '\0' ; i++)
    {
        if(!((email[i] >= 'a' && email[i] <= 'z') ||
        (email[i] >= '0' && email[i] <= '9')))
        {
            printf("Invalid character after '.'\n");
        }
    }
    for(i = 0 ; i < addressBook -> contactCount ; i++)
    {
        if(strcmp(email, addressBook -> contacts[i].email) == 0)
        {
            printf("Invalid!! Mail already exists\n");
            return 0;
        }
    }
    return 1;
}

void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */

    char name[20];
    int valid;

    while(1)
    {
        printf("Enter the name : ");
        scanf(" %[^\n]", name);

        valid = validate_name(name);
        if(valid == 1)// valid
            break;
    }

    char mobile[11];

    while(1)
    {
        printf("Enter the phone : ");
        scanf(" %[^\n]", mobile);

        valid = validate_phone(mobile, addressBook);
        if(valid == 1)// valid
            break;
    }
     
    char email[30];

    while(1)
    {
        printf("Enter the email : ");
        scanf(" %[^\n]", email);

        valid = validate_email(email, addressBook);
        if(valid == 1)//valid
        break;
    }
      
    strcpy(addressBook->contacts[addressBook->contactCount].name, name);

    strcpy(addressBook->contacts[addressBook->contactCount].phone, mobile);

    strcpy(addressBook->contacts[addressBook->contactCount].email, email);

    addressBook->contactCount++;

    printf("Contact created successfully!!\n");
}

int search_by_phone(AddressBook *addressBook)
{
    char phone[11];
    int count = 0;
    printf("Enter the phone number: ");
    scanf(" %[^\n]", phone);

    for(int i = 0 ; i < addressBook -> contactCount ; i++)
    {
        if(strcmp(phone, addressBook -> contacts[i].phone) == 0)
        {
            printf("\n----------------------------------------------------------------------------\n");
            printf("%-5s %-20s %-15s %-25s\n", "S.No", "Name", "Phn.No", "Email");
            printf("\n----------------------------------------------------------------------------\n");
            printf("%-5d %-20s %-15s %-25s\n\n", i + 1 , addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
            count = 1;
            printf("\n----------------------------------------------------------------------------\n");
            return i;
        }
    }

    if(count == 0)
        {
            printf("No matchs found\n");
            return -1;
        }
        return -1;
}


int search_by_name(AddressBook *addressBook)
{
    int i, count = 0;
    char name[20];
    int index = -1;
    printf("Enter the name: ");
    scanf(" %[^\n]",name);

    for(i = 0 ; i < addressBook -> contactCount ; i++)
        {   
            if(strcmp(name, addressBook -> contacts[i].name) == 0)
            {
                if(count == 0)
                {
                printf("\n----------------------------------------------------------------------------\n");
                printf("%-5s %-20s %-15s %-25s\n", "S.No", "Name", "Phn.No", "Email");
                printf("\n----------------------------------------------------------------------------\n");
                }
                
                printf("%-5d %-20s %-15s %-25s\n\n", i + 1, addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
                count++;
                index = i;
            }
        }

        if(count == 0)
        {
            printf("No matchs found!!\n");
            return -1;
        }
        printf("\n----------------------------------------------------------------------------\n");

        if(count > 1)
        {
            printf("There are multiple names!!\n");
            return search_by_phone(addressBook);
        }
        return index;
    }

int search_by_mail(AddressBook *addressBook)
{
    char email[30];
    int count = 0;

    printf("Enter the Email: ");
    scanf(" %[^\n]", email);

    for(int i = 0 ; i < addressBook -> contactCount ; i++)
    {
        if(strcmp(email, addressBook -> contacts[i].email) == 0)
        {
            printf("\n----------------------------------------------------------------------------\n");
            printf("%-5s %-20s %-15s %-25s\n", "S.No", "Name", "Phn.No", "Email");
            printf("\n----------------------------------------------------------------------------\n");
            printf("%-5d %-20s %-15s %-25s\n\n", i + 1, addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
            count = 1;
            printf("\n----------------------------------------------------------------------------\n");
            return i;
        }
    }
   
    if(count == 0)
        {
            printf("No matchs found\n");
            return -1;
        }
        return -1;
}

void searchContact(AddressBook *addressBook) 
{
    int option;
    printf("Search menu :\n 1. Search by name\n 2. Search by phone number\n 3. Search by email\n");
    printf("Enter the option: ");
    scanf("%d",&option);

    switch(option)
    {
        case 1:
        search_by_name(addressBook);
        break;

        case 2:
        search_by_phone(addressBook);
        break;

        case 3:
        search_by_mail(addressBook);
        break;

        default:
        printf("Invalid input\n");
    }
}

void edit_name(AddressBook *addressBook, int result)
{
    int valid, i;
    int count = 0;
    int index = -1;
    char name[20];
    
    while(1)
    {
        printf("Enter the name : ");
        scanf(" %[^\n]", name);

        valid = validate_name(name);
        if(valid == 1)// valid
            break;
    }
    strcpy(addressBook -> contacts[result].name, name);
    printf("\n----------------------------------------------------------------------------\n");
    printf("%-5s %-20s %-15s %-25s\n", "S.No", "Name", "Phn.No", "Email");
    printf("\n----------------------------------------------------------------------------\n");
    
    for(i = 0 ; i < addressBook -> contactCount ; i++)
        {
            if(strcmp(name, addressBook -> contacts[i].name) == 0)
            {
                printf("%-5d %-20s %-15s %-25s\n\n", i + 1, addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
                count++;
                index = i;
            }
        }
        printf("\n----------------------------------------------------------------------------\n");
    return ;
}

void edit_phone(AddressBook *addressBook, int result)
{
    int valid;
    int count = 0;
    int index = -1;
    int i;
    char phone[11];
    
    while(1)
    {
        printf("Enter the phone number : ");
        scanf(" %[^\n]", phone);

        valid = validate_phone(phone, addressBook);
        if(valid == 1)// valid
            break;
    }
    strcpy(addressBook -> contacts[result].phone, phone);
    printf("\n----------------------------------------------------------------------------\n");
    printf("%-5s %-20s %-15s %-25s\n", "S.No", "Name", "Phn.No", "Email");
    printf("\n----------------------------------------------------------------------------\n");

    for(int i = 0 ; i < addressBook -> contactCount ; i++)
    {
        if(strcmp(phone, addressBook -> contacts[i].phone) == 0)
        {
            printf("%-5d %-20s %-15s %-25s\n\n", i + 1 , addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
            count = 1;
            index = i;
            printf("\n----------------------------------------------------------------------------\n");
        }
    }
    return ;
}

void edit_email(AddressBook *addressBook, int result)
{
    int valid;
    int index = -1;
    int i;
    int count = 0;
    char email[20];
    
    while(1)
    {
        printf("Enter the email : ");
        scanf(" %[^\n]", email);

        valid = validate_email(email, addressBook);
        if(valid == 1)// valid
            break;
    }
    strcpy(addressBook -> contacts[result].email, email);
    printf("\n----------------------------------------------------------------------------\n");
    printf("%-5s %-20s %-15s %-25s\n", "S.No", "Name", "Phn.No", "Email");
    printf("\n----------------------------------------------------------------------------\n");

    for(int i = 0 ; i < addressBook -> contactCount ; i++)
    {
        if(strcmp(email, addressBook -> contacts[i].email) == 0)
        {
            printf("%-5d %-20s %-15s %-25s\n\n", i + 1, addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
            count = 1;
            index = i;
            printf("\n----------------------------------------------------------------------------\n");
        }
    }
    return ;
}

void editContact(AddressBook *addressBook)
{
	int option;
    int result;
    printf("Search menu :\n 1. Search by name\n 2. Search by phone number\n 3. Search by email\n");
    printf("Enter the option: ");
    scanf("%d",&option);

    switch(option)
    {
        case 1:
        result = search_by_name(addressBook);
        break;

        case 2:
        result = search_by_phone(addressBook);
        break;

        case 3:
        result = search_by_mail(addressBook);
        break;

        default:
        printf("Invalid input\n");
    }
    
    if(result == -1)
    {
        printf("Contact not found\n");
        return ;
    }

    printf("Search menu :\n 1. Edit the name\n 2. Edit the phone number\n 3. Edit the email\n");
    printf("Enter the option: ");
    scanf("%d",&option);

    switch(option)
    {
        case 1:
        edit_name(addressBook, result);
        break;

        case 2:
        edit_phone(addressBook, result);
        break;

        case 3:
        edit_email(addressBook, result);
        break;

        default:
        printf("Invalid input\n");
    }
}


void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */

    int option;
    int result;
    int i;
    printf("Search menu :\n 1. Search by name\n 2. Search by phone number\n 3. Search by email\n");
    printf("Enter the option: ");
    scanf("%d",&option);

    switch(option)
    {
        case 1:
        result = search_by_name(addressBook);
        break;

        case 2:
        result = search_by_phone(addressBook);
        break;

        case 3:
        result = search_by_mail(addressBook);
        break;

        default:
        printf("Invalid input\n");
    }

    for(i = result ; i < addressBook -> contactCount - 1 ; i++)
    {
        (addressBook -> contacts[i] = addressBook -> contacts[i + 1]);
    }
    addressBook -> contactCount--;
    printf("Contact deleted successfully!!\n");
}