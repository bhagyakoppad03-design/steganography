#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *fp = fopen("contacts.txt", "w");
    
    if(fp == NULL)
    {
        perror("Error: ");
        return ;
    }
    fprintf(fp, "#%d\n", addressBook -> contactCount);
    
    for(int i = 0 ; i < addressBook -> contactCount ; i++)
    
    {
        fprintf(fp, "%s,%s,%s\n", addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
    }
        fclose(fp);
        printf("All contacts saved to file successfully.....\n");
  
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fp = fopen("contacts.txt","r");
    if(fp == NULL)
    {
        perror("Error: ");
        return ;
    }
    int count = 0;
    fscanf(fp, "#%d\n", &count);

    for(int i = 0 ; i < count ; i++)
    {
        fscanf(fp, "%[^,],%[^,],%[^\n]\n", addressBook -> contacts[i].name, addressBook -> contacts[i].phone, addressBook -> contacts[i].email);
    }
    addressBook -> contactCount = count;
    printf("Total contacts loaded: %d\n", count);
    fclose(fp);
}