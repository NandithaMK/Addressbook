#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
    // Opening file in write mode
    int i;
    FILE* fp = fopen("contact.csv","w");

    if(fp == NULL)
    {
        printf("File not found");
    }
    //saving vontact details
    fprintf(fp,"#%d\n",addressBook->contactCount);

    for(i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    fclose(fp); //closing file
}

void loadContactsFromFile(AddressBook *addressBook) 
{
    // Opening file in read mode
    int i;
    FILE* fptr = fopen("contact.csv","r");
    
    if(fptr == NULL)
    {
        printf("File not found");
    }
    // read and loading contacts
    fscanf(fptr,"#%d\n",&addressBook->contactCount);

    for(i=0;i<addressBook->contactCount;i++)
    {
        fscanf(fptr,"%[^,],%[^,],%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    fclose(fptr); //close file
    
}
