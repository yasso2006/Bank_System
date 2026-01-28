#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "bank.h"
#include "colours.h"

void printSorted(account sorted[], int n)
{
    green();
    for(int i = 0; i < n; i++)
    {
        printf("Account number: %s\n", sorted[i].number);
        printf("Name: %s\n", sorted[i].name);
        printf("E-mail: %s\n", sorted[i].mail);
        printf("Balance: %.2f\n", sorted[i].balance);
        printf("Mobile: %s\n", sorted[i].mobile);
        printf("Date Opened: %d-%d\n", sorted[i].date.month, sorted[i].date.year);
        printf("Status: %s\n", sorted[i].status);
        printf("\n");
    }
}

void sortByName()
{
    int n;
    account *sorted = load(&n);
    account temp;
    char s1[100];
    char s2[100];

    for(int i = 0; i < n-1; i++)
    {
        for(int j = 0; j < n-1-i; j++)
        {
            strcpy(s1, sorted[j].name);
            strcpy(s2, sorted[j+1].name);
            toLower(s1);
            toLower(s2);
            if(strcmp(s1, s2) > 0)
            {
                temp = sorted[j];
                sorted[j] = sorted[j+1];
                sorted[j+1] = temp;
            }
        }
    }
    printSorted(sorted, n);
    free(sorted);
}

void sortByBalance()
{
    int n;
    account *sorted = load(&n);
    account temp;

    for(int i = 0; i < n-1; i++)
    {
        for(int j = 0; j < n-1-i; j++)
        {
            if(sorted[j].balance < sorted[j+1].balance)
            {
                temp = sorted[j];
                sorted[j] = sorted[j+1];
                sorted[j+1] = temp;
            }
        }
    }
    printSorted(sorted, n);
    free(sorted);
}

void sortBystatus()
{
    int n;
    account *sorted = load(&n);
    account temp;

    for(int i = 0; i < n-1; i++)
    {
        for(int j = 0; j < n-1-i; j++)
        {
            if(strcmp(sorted[j].status, sorted[j+1].status) > 0)
            {
                temp = sorted[j];
                sorted[j] = sorted[j+1];
                sorted[j+1] = temp;
            }
        }
    }
    printSorted(sorted, n);
    free(sorted);
}

void sortByDate()
{
    int n;
    account *sorted = load(&n);
    account temp;

    for(int i = 0; i < n-1; i++)
    {
        for(int j = 0; j < n-1-i; j++)
        {
            if(sorted[j].date.year > sorted[j+1].date.year)
            {
                temp = sorted[j];
                sorted[j] = sorted[j+1];
                sorted[j+1] = temp;
            }
            else if(sorted[j].date.year == sorted[j+1].date.year)
            {
                if(sorted[j].date.month > sorted[j+1].date.month)
                {
                    temp = sorted[j];
                    sorted[j] = sorted[j+1];
                    sorted[j+1] = temp;
                }
            }
        }
    }
    printSorted(sorted, n);
    free(sorted);
}


void print()
{
    printf("How do you want the data printed as?\n");
    yellow();
    printf("1)Sort by name\n");
    orange();
    printf("2)Sort by Date\n");
    blue();
    printf("3)Sort by balance\n");
    purple();
    printf("4)Sort by status\n");
    int key;
    original();
    printf("Choose one: ");
    printf("enter the number of the function: ");
    original();
    char choice[10];
    int i,isnum=1;
    fgets(choice,sizeof(choice),stdin);
    if (choice[strlen(choice) - 1] == '\n')
    {
        choice[strlen(choice) - 1] = '\0';
    }


    for(i=0;i<strlen(choice);i++)
    {
        if(!isdigit(choice[i]))
        {
            isnum=0;
            break;
        }

    }

    if(isnum==0)
    {   red();
        printf("YOUR CHOICE MUST BE A NUMBER\n");
        original();
       print();
    }
    else if(isnum==1)
    {
        key=atoi(choice);
    }
    switch(key)
    {
    case 1:
        sortByName();
        break;
    case 2:
        sortByDate();
        break;
    case 3:
        sortByBalance();
        break;
    case 4:
        sortBystatus();
        break;
    default:
        {   red();
            printf("INVAILD CHOICE\n");
            original();
            print();
        }
    }
    menu_quit();
}

