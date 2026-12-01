#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
//#include "populate.h"

void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria

    // Bubble sort in alphabetical order
    for(int i=0;i<addressBook->contactCount-1;i++)
    {
        for(int j=0;j <addressBook->contactCount-1-i ;j++)
        {
            // Compare adjacent names (case-insensitive)
            if(strcasecmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
            {
                // Swap the contacts
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j+1];
                addressBook->contacts[j+1] = temp;
            }
        }
    }
    printf("\n+------------------------------------------------------------------------------+\n");
    printf("                                 CONTACT LIST                                    \n");
    printf("+------------------------------------------------------------------------------+\n");
    printf("\n");
    printf("+-----+----------------------+------------------+------------------------------+\n"); 
    printf("  No.   Name                    Phone              Email                        \n"); 
    printf("+-----+----------------------+------------------+------------------------------+\n");
    int n =1;
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("  %-3d   %-20s   %-16s   %-28s  \n", n++, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        //printf("%s, %s, %s\n", addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        printf("+-----+----------------------+------------------+------------------------------+\n");
    }  
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

int validate_name(char *str) //validate name
{
    // Check each character of the string
    if(!(str[0]>='A' && str[0] <='Z' || str[0]>='a' && str[0] <= 'z'))
    {
        return 0;
    }
    for(int i=0;str[i]!=0;i++)
    {
        // Allow only uppercase/lowercase letters, space, and dot
        if( ! (str[i]>='A' && str[i]<='Z' || str[i]>='a' && str[i]<= 'z' || str[i]==' ' || str[i]=='.')) // not valid
        {
            return 0; //Invalid character found
        }
    }

    return 1; // All characters are valid
}

int unique_phone(AddressBook *addressBook,char *s) // checking uniqueness of phone number
{
    // Compare the entered number with all existing numbers
    for(int i=0 ; i<addressBook->contactCount ; i++)
    {
        if(strcmp(addressBook->contacts[i].phone,s)==0)
        {
            return 0; // Phone number already exists
        }
    }
    return 1; // Phone number is unique
}
int validate_phone(char *s) //validate phone number
{
    // Phone number must contain 10 digits
    int l=strlen(s);
    if(l!=10)
    {
        return 0; //invalid length
    }
    // Check that every character is a digit
    for(int i=0;s[i]!=0;i++)
    {
        if(!(s[i]>='0' && s[i]<='9'))
        {
            return 0; // Invalid character found
        }
    }
    return 1; // Valid phone number
}

int unique_mail(AddressBook *addressBook,char *s) //checking uniqueness of email
{
    // Compare the entered email with all existing email addresses
    for(int i=0 ; i<addressBook->contactCount ; i++)
    {
        if(strcmp(addressBook->contacts[i].email,s)==0)
        {
            return 0;// Email already exists
        }
    }
    return 1;// Email is unique
}

int validate_mail(char *s) //validate email
{
    int atpos,dotpos;
    int at=0,dot=0;
    //must start with a lowercase letter
    if(!(s[0]>='a' && s[0]<='z'))
    {
        return 0; //invalid
    }
    int i;
    for(i=0;s[i]!=0;i++)
    {
        if(s[i]=='@')
        {
            at++;
            atpos=i;
        }
    
        if(s[i]=='.')
        {
            dot++;
            dotpos=i;
        }
        // Allow only lowercase letters, digits, '@' and '.'
        if(!(s[i]>='a' && s[i]<='z'||s[i]>='0' &&s[i]<='9'||s[i]=='@'||s[i]=='.'))
        {
            return 0; //invalid
        }
    }
    if(at !=1)
    {
        return 0; //invalid
    }
    if(dot != 1)
    {
        return 0; //invalid
    }
    if(atpos>dotpos || dotpos-atpos<=1)
    {
        return 0; //invalid
    }
    if(strcmp(s+dotpos,".com")!=0)
    {
        return 0; //inavlid
    }
    if(s[dotpos+4]!=0)
    {
        return 0; //invalid
    }
    return 1;  //valid
}



void createContact(AddressBook *addressBook)
{
	// logic to create a Contacts

    char str1[30], str2[20], str3[30];
    int res = 0;
    int ind = 0;

    do
    {
        printf("\n+------------------------------------------------------------------------------+\n");
        printf("                                    CREATE CONTACT                                \n");
        printf("+------------------------------------------------------------------------------+\n");
        //get valid name
        printf("Enter the name :");
        scanf(" %[^\n]", str1);

        res = validate_name(str1);
        if(res==0)
        {
            printf("Invalid name\n");
        }
    }while(res == 0); // 0 means invalid

    do
    {
        //get valid phone number 
        printf("Enter the phone number :");
        scanf(" %s",str2);

        res = validate_phone(str2);
        if(res==0)
        {
            printf("Invalid phone number\n");
        }
        else if(unique_phone(addressBook,str2)==0)
        {
            printf("This phone number already exists try again\n");
            res=0;
        }
    }while(res==0);

    do
    {
        //get valid email
        printf("Enter the email :");
        scanf(" %s",str3);
        
        res = validate_mail(str3);
        if(res==0)
        {
            printf("Invalid email id\n");
        }
        else if(unique_mail(addressBook,str3)==0)
        {
            printf("This email id already exists try again\n");
            res=0;
        }
    }while(res==0);

    ind = addressBook->contactCount;

    strcpy(addressBook->contacts[ind].name, str1);
    strcpy(addressBook->contacts[ind].phone, str2);
    strcpy(addressBook->contacts[ind].email, str3);

    addressBook->contactCount++;
}

int search_by_phone(AddressBook *ab) //search phone number
{
   char str1[20];
   int i;
    printf("Enter the phone number to search: ");
    scanf(" %s",str1);
    for(i=0;i<ab->contactCount;i++)
    {
       if(strcmp(ab->contacts[i].phone,str1)==0)
        {
            return i;
        }
    }
    return -1;
}

int search_by_name(AddressBook *addressBook) //search name
{
    char s1[30];
    int count=0,index,i;
    printf("Enter the name :");
    scanf(" %[^\n]",s1);
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strncasecmp(addressBook->contacts[i].name,s1,strlen(s1))==0)
        {
            count++;
            index=i;
        }
    }
    if(count == 0)
    {
        return -1; // invalid not found
    }
    else if(count==1)
    {
        return index; // valid found 1 contact
    }
    else // if multiple contacts found search by entering phone number
    {
        printf("\n+------------------------------------------------------------------------------+\n"); 
        printf("|                       Multiple contacts found!                               |\n"); 
        printf("+------------------------------------------------------------------------------+\n");
        printf("\n");
        printf("+-----+----------------------+------------------+------------------------------+\n"); 
        printf("  No.   Name                   Phone              Email                         \n"); 
        printf("+-----+----------------------+------------------+------------------------------+\n");
        int n =1;
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strncasecmp(addressBook->contacts[i].name,s1, strlen(s1))==0)
            {
                printf("  %-3d   %-20s   %-16s   %-28s  \n", n++, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                //printf("Name  : %s\n",addressBook->contacts[i].name);
                //printf("Phone : %s\n",addressBook->contacts[i].phone);
                //printf("Email : %s\n",addressBook->contacts[i].email);
            }
        }
        printf("+-----+----------------------+------------------+------------------------------+\n");
        return search_by_phone(addressBook);
    }
}



int search_by_email(AddressBook *a) // search email
{
    char s3[30];
    printf("Enter the email :");
    scanf(" %s",s3);
    for(int i=0;i<a->contactCount;i++)
    {
        if(strcmp(a->contacts[i].email,s3)==0)
        {
            return i; // valid found
        }
    }
    return -1; // invalid not found
}

void searchContact(AddressBook *addressBook) 
{
    // logic for search 
    while(1)
    {
    printf("\n+------------------------------------------------------------------------------+\n");
    printf("                                    SEARCH CONTACT                                \n");
    printf("\n+------------------------------------------------------------------------------+\n");
        
    printf("Search by\n1.Name\n2.Phone\n3.Email\n4.Exit\n");

    int choice,ret;

    // print promt
    printf("Enter the choice :");
    while(scanf("%d", &choice)!=1)
        {
            printf("Invalid choice.Enter again:");
            while(getchar()!='\n');
        }

    switch(choice)
    {
        case 1:
            ret=search_by_name(addressBook);
            if(ret == -1)
            {
                printf("Name not found\n");
            }
            else 
            {
                printf(" Name  : %s\n",addressBook->contacts[ret].name);
                printf(" Phone : %s\n",addressBook->contacts[ret].phone);
                printf(" Email : %s\n",addressBook->contacts[ret].email);
            }
            break;
        case 2:
            ret= search_by_phone(addressBook);
            if(ret==-1)
            {
                printf("Phone number not found\n");
            }
            else
            {
                printf("%s\n %s\n %s\n",addressBook->contacts[ret].name,addressBook->contacts[ret].phone,addressBook->contacts[ret].email);
            }
            break;
        case 3:
            ret=search_by_email(addressBook);
            if(ret == -1)
            {
                printf("Email ID not found\n");
            }
            else
            {
                printf("Name  : %s\n",addressBook->contacts[ret].name);
                printf("Phone : %s\n",addressBook->contacts[ret].phone);
                printf("Email : %s\n",addressBook->contacts[ret].email);
            }
            break;
        case 4:
            return;
            
        default:
            printf("Invalid");
    }
    }
}

void editContact(AddressBook *addressBook) // editing contact logic
{
    int editchoice;
    do
    {
    printf("\n+------------------------------------------------------------------------------+\n");
    printf("                                    EDIT CONTACT                                  \n");
    printf("\n+------------------------------------------------------------------------------+\n");
	/* Define the logic for Editcontact */
    int choice,ind=0,res;
    printf("1.Name\n2.Phone\n3.Email\n4.Exit\n");
    printf("Enter the choice :");
    while(scanf("%d", &choice)!=1)
        {
            printf("Invalid choice.Enter again:");
            while(getchar()!='\n');
        }
    // Search for the contact
    switch(choice)
    {
        case 1:
            ind=search_by_name(addressBook);
            break;
        case 2:
            ind=search_by_phone(addressBook);
            break;
        case 3:
            ind=search_by_email(addressBook);
            break;
        case 4:
            return;
        default :
            printf("Invalid choice");
            break;
    }
    if(ind == -1)
    {
        printf("Contact not found\n");
        continue;
    }
    do
    {

    editchoice; // entering new contact and validating
    char new[100];
    printf("Enter what to edit :\n");
    printf("1.Name\n2.Phone\n3.Email\n4.Exit\n");
    printf("Enter Choice:");
    while(scanf("%d", &editchoice)!=1)
        {
            printf("Invalid choice.Enter again:");
            while(getchar()!='\n');
        }
        // validate edited choice and update
    switch(editchoice)
    {
        case 1:
            do
            {
                printf("Enter new name: ");
                scanf(" %[^\n]",new);
                res=validate_name(new);
            }while(res==0);
            strcpy(addressBook->contacts[ind].name,new);
            break;
        case 2:
            do
            {
                printf("Enter new phone: ");
                scanf(" %s",new);
                res=validate_phone(new);   
            }while(res==0);
            strcpy(addressBook->contacts[ind].phone,new);
            break;
        case 3:
            do
            {
                printf("Enter new email: ");
                scanf(" %s",new);
                res=validate_mail(new);
            }while(res==0);
            strcpy(addressBook->contacts[ind].email,new);
            break;
        case 4:
            break ;    // Exit editing
        default:
            printf("Invalid choice\n");
    }
}while(editchoice!=4);
    }while(1);
    
}

void deleteContact(AddressBook *addressBook) // logic for deleting contact
{
    do
    {
    printf("\n+------------------------------------------------------------------------------+\n");
    printf("                                    DELETE CONTACT                                \n");
    printf("\n+------------------------------------------------------------------------------+\n");
	/* Define the logic for deletecontact */
    int choice,ind=0;
    printf("1.Name\n2.Phone\n3.Email\n4.Exit\n");
    printf("Enter the choice :");
    while(scanf("%d", &choice)!=1)
        {
            printf("Invalid choice.Enter again:");
            while(getchar()!='\n');
        }
    // Search for the contact 
    switch(choice)
    {
        case 1:
            ind=search_by_name(addressBook);
            break;
        case 2:
            ind=search_by_phone(addressBook);
            break;
        case 3:
            ind=search_by_email(addressBook);
            break;
        case 4:
            return;
        default :
            printf("Invalid choice");
            return;
    }
    if(ind == -1)
    {
        printf("Contact not found\n");
        continue;
    }
    // Shift all contacts after the deleting to 1 position left
    for(int i = ind; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i+1];
    }
    addressBook->contactCount--;
    printf("Deleted successfully...");
}while(1);
   
}
