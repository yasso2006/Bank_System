#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "bank.h"
#include "colours.h"

void toLower(char* name)
{
    int i = 0;
    while(name[i] != '\0')
    {
        name[i] = tolower(name[i]);
        i++;
    }
}
int checkName(char* name)
{
    int i = 0;
    while(name[i] != '\0')
    {
        if(isalpha(name[i]) || name[i] == ' ')
        {
            i++;
            continue;
        }
        return 0;
    }
    return 1;
}

/*Enter to it an array and its size it return the index of account if it find the account and -1 if not*/
int searchNumber(account acc[], int n)
{
    char number[20];
    int count = 0;
    blue();
    printf("Enter account number: ");
    original();
    gets(number);

    while (number[count] != '\0')
    {
        if (number[count] < '0' || number[count] > '9')
        {
            red();
            printf("The account number must contain only digits.\n");
            original();
            return -1;
        }
        count++;
    }

    if (count != 10)
    {
        red();
        printf("The account number must be 10 digits.\n");
        original();
        return -1;
    }

    for (int i = 0; i < n; i++)
        if (strcmp(acc[i].number, number) == 0)
            return i;

    red();
    printf("Account not found.\n");
    original();
    return -1;
}


void querySearch(void)
{
    account *result;
    int n, i;
    result = load(&i);
    n = searchNumber(result, i);

    while(n == -1)
    {
        try_menu_quit();
        n = searchNumber(result, i);
    }
    /*print account details*/
    cyan();
    printf("Account number:");
    original();
    printf(" %s\n", result[n].number);
    cyan();
    printf("Name:");
    original();
    printf(" %s\n", result[n].name);
    cyan();
    printf("E-mail:");
    original();
    printf(" %s\n", result[n].mail);
    cyan();
    printf("Balance:");
    original();
    printf(" %.2f\n", result[n].balance);
    cyan();
    printf("Mobile:");
    original();
    printf(" %s\n", result[n].mobile);
    cyan();
    printf("Date Opened:");
    original();
    printf(" %d-%d\n", result[n].date.month, result[n].date.year);
    cyan();
    printf("Status:");
    original();
    printf(" %s\n", result[n].status);
    original();
    free(result);
    menu_quit();
}

void advanceSearch(void)
{
    int n, find = 0;
    char keyword[100];
    account *acc = load(&n);
    while(1)
    {
        purple();
        printf("Enter a keyword: ");
        gets(keyword);
        if(checkName(keyword) == 0)
        {
            red();
            printf("The input MUST be only letters.\n");
            original();
            try_menu_quit();
        }
        else
            break;
    }
    toLower(keyword);
    printf("search results:\n");
    for (int i = 0; i < n; i++)
    {
        char nameCopy[100];
        strcpy(nameCopy, acc[i].name);
        toLower(nameCopy);
        char *result = strstr(nameCopy, keyword);
        if (result != NULL)
        {
            find = 1;
            pink();
            printf("Account number: %s\n", acc[i].number);
            printf("Name: %s\n", acc[i].name);
            printf("E-mail: %s\n", acc[i].mail);
            printf("Balance: %.2f\n", acc[i].balance);
            printf("Mobile: %s\n", acc[i].mobile);
            printf("Date Opened: %d-%d\n", acc[i].date.month, acc[i].date.year);
            printf("Status: %s\n", acc[i].status);
            printf("\n");
            original();
        }
    }
    while (!find)
    {
        red();
        printf("no account with that name");
        original();
        free(acc);
        try_menu_quit();
        while(getchar() != '\n');
        advanceSearch();
    }
    free(acc);
    menu_quit();
    while(getchar() != '\n');
}
