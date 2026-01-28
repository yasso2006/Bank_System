#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "bank.h"
#include "colours.h"

account *load(int *count)
{
    FILE *f = fopen("accounts.txt", "r");
    if (!f)
    {
        red();
        printf("Error finding file.\n");
        original();
        *count = 0;
        return NULL;
    }
    char s[200];
    char *token;
    int i = 0;
    account *acc = NULL;
    /*looping in file*/
    while (fgets(s, sizeof(s), f))
    {
        acc = realloc(acc, (i + 1) * sizeof(account)); /*changiz size of array*/
        /*separete words from string*/
        token = strtok(s, ",");
        strcpy(acc[i].number, token);
        token = strtok(NULL, ",");
        strcpy(acc[i].name, token);
        token = strtok(NULL, ",");
        strcpy(acc[i].mail, token);
        token = strtok(NULL, ",");
        acc[i].balance = atof(token); /*change string to double*/
        token = strtok(NULL, ",");
        strcpy(acc[i].mobile, token);
        token = strtok(NULL, "-");
        acc[i].date.month = atoi(token);
        token = strtok(NULL, ",");
        acc[i].date.year = atoi(token);
        token = strtok(NULL, "\n");
        strcpy(acc[i].status, token);
        i++;
    }
    fclose(f);
    *count = i;
    return acc;
}

void save(account acc[], int n)
{
    char result;
    blue();
    printf("\nDo you want to save? (y/n)\n");
    original();
    while(1)
    {
        scanf(" %c", &result);
        if(result == 'y' || result == 'Y')
        {
            FILE *f = fopen("accounts.txt", "w");
            for(int i = 0; i < n; i++)
            {
                fprintf(f,"%s,%s,%s,%.2f,%s,%d-%d,%s\n", acc[i].number,acc[i].name,acc[i].mail,acc[i].balance,acc[i].mobile,acc[i].date.month,acc[i].date.year,acc[i].status);
            }
            fclose(f);
            green();
            printf("Changes saved.\n");
            original();
            break;
        }
        else if(result == 'n' || result == 'N')
        {
            orange();
            printf("Changes not saved.\n");
            original();
            break;
        }
        else
        {
            red();
            printf("Wrong input please enter either y or n: ");
            original();
            continue;
        }
    }
}
