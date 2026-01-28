#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "colours.h"
#include "bank.h"
#include <ctype.h>

void login(void)
{
    pale_green();
    char username[50];
    char password[50];
    printf("Enter the user name: ");
    original();
    fgets(username,50,stdin);
    if (username[strlen(username) - 1] == '\n')
    {
        username[strlen(username) - 1] = '\0';
    }
    pale_green();
    printf("Enter the password: ");
    original();
    fgets(password,50,stdin);
    if (password[strlen(password) - 1] == '\n')
    {
        password[strlen(password) - 1] = '\0';
    }

    original();
    int found=0;
    FILE *f=fopen("users.txt","r");
    if(f==NULL)
    {
        red();
        printf("ERROR FILE NOT FOUND.\n");
        original();
        exit(1);
    }
    char user_pass[100];
    char line[100];
    strcpy(user_pass,username);
    strcat(user_pass," ");
    strcat(user_pass,password);
    while(!found&&!feof(f))
    {
        fgets(line,100,f);
        if (line[strlen(line) - 1] == '\n')
            line[strlen(line) - 1] = '\0';

        if(!(strcmp(user_pass,line)))
        {
            found=1;
            break;
        }
    }
    if(found)
    {
        green();
        printf("ACCESS GRANTED.\n");
        original();
        menu();
    }
    else
    {
        red();
        printf("INCORRECT USERNAME OR PASSWORD.\n");
        original();
        blue();
        printf("\nTRY AGAIN? (y/n) ");
        original();
        char again;
        again = getchar();
        getchar();
        if(again=='y'||again=='Y')
            login();
        else
            exit(1);
    }
    fclose(f);
}

void menu(void)
{
    int num;
    printf("\n");
    pale_green();
    printf("Choose one of the following:\n");
    cyan();
    printf("1)ADD\n2)DELETE\n3)DELETE MULTIPLE\n4)MODIFY\n5)CHANGE STATUS\n6)SEARCH\n7)ADVANCED SEARCH\n8)WITHDRAW\n9)DEPOSIT\n10)TRANSFER\n11)REPORT\n12)PRINT\n13)QUIT\n");
    pale_green();
    printf("ENTER YOUR CHOICE (1<->13): ");
    original();
    char choice[10];
    int i,isnum=1;
    fgets(choice,sizeof(choice),stdin);
    if (choice[strlen(choice) - 1] == '\n')
    {
        choice[strlen(choice) - 1] = '\0';
    }
    printf("\n");

    for(i=0; i<strlen(choice); i++)
    {
        if(!isdigit(choice[i]))
        {
            isnum=0;
            break;
        }

    }

    if(isnum==0)
    {
        red();
        printf("YOUR CHOICE MUST BE A NUMBER\n");
        original();
        menu();
    }
    else if(isnum==1)
    {
        num=atoi(choice);
    }

    if(num==1)
    {
        addaccount();
    }
    else if(num==2)
    {
        deleteAccount();
    }
    else if(num==3)
    {
        delete_multiple();
    }

    else if(num==4)
    {
        modifyAccount();
    }
    else if(num==5)
    {
        changeStatus();
    }
    else if(num==6)
    {
        querySearch();
    }
    else if(num==7)
    {
        advanceSearch();
    }
    else if(num==8)
    {
        Withdraw();
    }
    else if(num==9)
    {
        Deposit();
    }
    else if(num==10)
    {
        Transfer();
    }
    else if(num==11)
    {
        report();
    }
    else if(num==12)
    {
        print();
    }
    else if(num==13)
    {
        quit();
    }
    else
    {
        red();
        printf("INVALID CHOICE\nTRY AGAIN\n\n");
        original();
        menu();
    }
}

void menu_quit(void)
{
    printf("\n");
    pale_green();
    printf("Choose one of the following:\n");
    cyan();
    printf("1)MENU\n2)QUIT\n");
    pale_green();
    printf("ENTER YOUR CHOICE (1 or 2): ");
    original();
    int choice;

    char choice1[10];
    int i,isnum=1;
    fgets(choice1,sizeof(choice1),stdin);
    if (choice1[strlen(choice1) - 1] == '\n')
        choice1[strlen(choice1) - 1] = '\0';

    for(i=0; i<strlen(choice1); i++)
    {
        if(!isdigit(choice1[i]))
        {
            isnum=0;
            break;
        }

    }

    if(isnum==0)
    {
        red();
        printf("YOUR CHOICE MUST BE A NUMBER\n");
        original();
        menu_quit();

    }
    else if(isnum==1)
        choice=atoi(choice1);

    if(choice==1)
        menu();
    else if(choice==2)
        exit(1);
    else
    {
        red();
        printf("INCORRECT INPUT\n");
        original();
        menu_quit();
    }
    printf("\n");
}

void try_menu_quit(void)
{
    char choice1[10];
    int choice = 0;

    while(1)
    {
        printf("\n");
        pale_green();
        printf("Choose one of the following:\n");
        cyan();
        printf("1)MENU\n2)QUIT\n3)TRY AGAIN\n");
        pale_green();
        printf("ENTER YOUR CHOICE(1<->3): ");
        original();

        if(fgets(choice1, sizeof(choice1), stdin) == NULL) continue;

        if(choice1[strlen(choice1) - 1] == '\n')
            choice1[strlen(choice1) - 1] = '\0';

        if(strlen(choice1) == 0) continue;

        int isnum = 1;
        for(int i = 0; i < strlen(choice1); i++)
        {
            if(!isdigit(choice1[i]))
            {
                isnum = 0;
                break;
            }
        }

        if(!isnum)
        {
            red();
            printf("YOUR CHOICE MUST BE A NUMBER\n");
            original();
            continue;
        }

        choice = atoi(choice1);
        if(choice==1)
            menu();
        else if(choice == 2)
            quit();
        else if(choice == 3)
            return;
        else
        {
            red();
            printf("INCORRECT INPUT (Select 1, 2, or 3)\n");
            original();
            try_menu_quit();
        }
        printf("\n");
    }
}

void quit(void)
{
    exit(0);
}
