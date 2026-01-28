#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "bank.h"
#include "colours.h"

int isValidEmail(char email[])
{
    int at = -1, dot = -1;
    int len = strlen(email);

    for (int i = 0; i < len; i++)
    {
        if (email[i] == ' ')
            return 0;

        if (email[i] == '@')
            at = i;

        if (email[i] == '.')
            dot = i;
    }

    if (at > 0 && dot > at + 1 && dot < len - 1)
        return 1;

    return 0;
}

void addaccount()
{
    int n, index;
    account *arr=load(&n);
    account newacc;
    int flag;
    while(1)
    {
        flag=1;
        purple();
        printf("Enter the account number (10 digits): ");
        original();
        scanf("%s",newacc.number);
        while(getchar() != '\n');

        if(strlen(newacc.number)!=10)
            flag=0;
        for(int i=0; i<strlen(newacc.number); i++)
        {
            if(!isdigit(newacc.number[i]))
            {
                flag=0;
                break;
            }
        }
        if(!flag)
        {
            red();
            printf("Wrong account number.\n\n");
            original();
            try_menu_quit();
            continue;
        }
        int unique=1;
        for(int i=0; i<n; i++)
        {
            if (strcmp(arr[i].number,newacc.number)==0)
            {
                unique=0;
                break;
            }
        }
        if(!unique)
        {
            red();
            printf("The account is already exist.\n\n");
            original();
            try_menu_quit();
            continue;
        }
        break;
    }

    purple();
    printf("Enter name: ");
    original();
    fgets(newacc.name,sizeof(newacc.name),stdin);
    if (newacc.name[strlen(newacc.name) - 1] == '\n')
        newacc.name[strlen(newacc.name) - 1] = '\0';
    while(!checkName(newacc.name))
    {
        red();
        printf("Invalid name.\n\n");
        try_menu_quit();
        purple();
        printf("Please re-enter your name using only characters: ");
        original();
        fgets(newacc.name,sizeof(newacc.name),stdin);
        if (newacc.name[strlen(newacc.name) - 1] == '\n')
            newacc.name[strlen(newacc.name) - 1] = '\0';
    }

    purple();
    printf("Enter e-mail: ");
    original();
    scanf("%s",newacc.mail);
    while(getchar() != '\n');
    int check = isValidEmail(newacc.mail);
    while(!check)
    {
        red();
        printf("Invalid email.\n\n");
        try_menu_quit();
        purple();
        printf("Please re-enter the e-mail: ");
        original();
        scanf("%s",newacc.mail);
        while(getchar() != '\n');
        check = isValidEmail(newacc.mail);
    }
    purple();
    printf("Enter balance: ");
    original();
    while(scanf("%lf",&newacc.balance)!=1)
    {
        red();
        printf("Invalid balance.\n\n");
        while(getchar()!='\n');
        try_menu_quit();
        purple();
        printf("Please re-enter the balance using numbers: ");
        original();
    }
    while(getchar() != '\n');

    purple();
    printf("Enter a phone number: ");
    original();
    scanf("%s",newacc.mobile);
    while(getchar() != '\n');
    while(1)
    {
        flag=1;
        if(strlen(newacc.mobile)!=11)
            flag=0;
        for(int i=0; i<strlen(newacc.mobile); i++)
        {
            if(!isdigit(newacc.mobile[i]))
            {
                flag=0;
                break;
            }
        }
        if(flag==0)
        {
            red();
            printf("Invalid phone number.\n\n");
            try_menu_quit();
            purple();
            printf("Please re-enter the phone number: ");
            original();
            scanf("%s",newacc.mobile);
            while(getchar() != '\n');
            continue;
        }
        else
            break;
    }
    time_t t=time(NULL);
    struct tm tm=*localtime(&t);
    int month=tm.tm_mon+1;
    int year=tm.tm_year+1900;
    newacc.date.month = month;
    newacc.date.year = year;
    strcpy(newacc.status," active");

    account *temp = realloc(arr, (n + 1) * sizeof(account));
    arr = temp;
    arr[n] = newacc;

    green();
    printf("Account added successfully.\n");
    original();
    save(arr,n+1);
    free(arr);
    while(getchar() != '\n');
    menu_quit();
}

void modifyAccount()
{
    int n,index,choice;
    char temp[200];
    account*acc=load(&n);
    index=searchNumber(acc,n);
    while(index==-1)
    {
        red();
        printf("Please enter a correct account number.\n");
        original();
        try_menu_quit();
        index=searchNumber(acc,n);
        if(index!=-1)
            break;
    }
    purple();
    printf("\nPlease choose the content you want to modify:\n");
    pink();
    printf("1) for name\n2) for email\n3) for mobile number\n");
    original();
    char choicec[10];
    int i,isnum=1;
    fgets(choicec,sizeof(choicec),stdin);
    if (choicec[strlen(choicec) - 1] == '\n')
        choicec[strlen(choicec) - 1] = '\0';

    for(i=0; i<strlen(choicec); i++)
    {
        if(!isdigit(choicec[i]))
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
        try_menu_quit();
        modifyAccount();
    }
    else if(isnum==1)
        choice=atoi(choicec);

    if(choice==1)
    {
        orange();
        printf("\nOld Name:");
        original();
        printf(" %s\n",acc[index].name);
        green();
        printf("New Name: ");
        original();
        fgets(temp,200,stdin);
        if(temp[strlen(temp) - 1] == '\n')
            temp[strlen(temp) - 1] = '\0';
        while(!checkName(temp))
        {
            red();
            printf("Invalid name.\n");
            try_menu_quit();
            purple();
            printf("\nPlease re-enter your name using only characters: ");
            original();
            fgets(temp,200,stdin);
            if(temp[strlen(temp) - 1] == '\n')
                temp[strlen(temp) - 1] = '\0';
        }
        if (strlen(temp)>0)
            strcpy(acc[index].name,temp);
    }

    else if(choice==2)
    {
        while (1)
        {
            orange();
            printf("\nOld Email:");
            original();
            printf(" %s\n",acc[index].mail);
            green();
            printf("New Email: ");
            original();
            fgets(temp,200,stdin);
            if(temp[strlen(temp) - 1] == '\n')
                temp[strlen(temp) - 1] = '\0';

            if(strlen(temp) == 0)
                break;

            int check = isValidEmail(temp);
            if(check)
            {
                strcpy(acc[index].mail,temp);
                break;
            }
            else
            {
                red();
                printf("Wrong email\n");
                original();
                try_menu_quit();

            }
        }
    }

    else if(choice==3)
    {
        orange();
        printf("\nOld phone number:");
        original();
        printf(" %s\n",acc[index].mobile);
        green();
        printf("New phone number: ");
        original();
        fgets(temp,200,stdin);
        if(temp[strlen(temp) - 1] == '\n')
            temp[strlen(temp) - 1] = '\0';
        while(1)
        {
            int flag=1;
            if(strlen(temp)!=11)
                flag=0;
            for(int i=0; i<strlen(temp); i++)
            {
                if(!isdigit(temp[i]))
                {
                    flag=0;
                    break;
                }
            }
            if(flag==0)
            {
                red();
                printf("Invalid phone number.\n");
                yellow();
                try_menu_quit();
                yellow();
                printf("\nPlease re-enter the phone number: ");
                original();
                fgets(temp,200,stdin);
                if(temp[strlen(temp) - 1] == '\n')
                    temp[strlen(temp) - 1] = '\0';
                continue;
            }
            else
                break;
        }
        if (strlen(temp)>0)
            strcpy(acc[index].mobile,temp);
    }
    green();
    printf("\nAccount modified successfully.\n");
    save(acc,n);
    original();
    free(acc);
    while(getchar() != '\n');
    menu_quit();
}

void changeStatus()
{
    int n, index;
    account*acc=load(&n);

    index=searchNumber(acc,n);
    while(index==-1)
    {
        red();
        printf("Please enter a correct account number.\n");
        original();
        try_menu_quit();
        index=searchNumber(acc,n);
        if(index!=-1)
            break;
    }

    green();
    printf("Current Status:");
    original();
    printf(" %s\n",acc[index].status);
    orange();
    printf("Choose new status: \n");
    green();
    printf("1) Activate\n");
    red();
    printf("2) Deactivate\n");
    orange();
    printf("Enter choice: ");
    original();

    int choice;
    char choice1[10];
    int i,isnum=1;
    fgets(choice1,sizeof(choice1),stdin);
    if (choice1[strlen(choice1) - 1] == '\n')
        choice1[strlen(choice1) - 1] = '\0';
    printf("\n");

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
        try_menu_quit();
        changeStatus();
    }
    else if(isnum==1)
        choice=atoi(choice1);

    if(choice==1)
    {
        if (strcmp(acc[index].status," active")==0)
        {
            green();
            printf("This account is already active.\n");
            original();
        }
        else
        {
            strcpy(acc[index].status," active");
            green();
            printf("The account now is active.\n");
            original();
        }
    }
    else if(choice==2)
    {
        if (strcmp(acc[index].status," inactive")==0)
        {
            red();
            printf("This account is already inactive.\n");
            original();
        }
        else
        {
            strcpy(acc[index].status," inactive");
            red();
            printf("The account now is inactive\n");
            original();
        }
    }
    else
    {
        red();
        printf("Please choose from the choices.\n");
        original();
    }
    save(acc, n);
    free(acc);
    while(getchar() != '\n');
    menu_quit();
}

void deleteAccount()
{
    int n, index;
    account*acc=load(&n);
    index=searchNumber(acc,n);
    while(index==-1)
    {
        red();
        printf("Please enter a correct account number.\n");
        original();
        try_menu_quit();
        getchar();
        index=searchNumber(acc,n);
        if(index!=-1)
            break;
    }
    if (acc[index].balance>0)
    {
        red();
        printf("Account cannot be deleted, balance must be zero.\n");
        original();
        free(acc);
        menu_quit();
    }

    for (int i=index; i<n-1; i++)
        acc[i]=acc[i+1];
    n--;
    green();
    printf("Account deleted successfully.\n");
    original();
    save(acc, n);
    free(acc);
    while(getchar() != '\n');
    menu_quit();
}

void delete_multiple()
{
    int choice;
    pale_green();
    printf("Choose one of the following:\n");
    cyan();
    printf("1)DELETE ACCOUNTS USING DATE\n2)DELETE INACTIVE ACCOUNTS\n");
    pale_green();
    printf("ENTER YOUR CHOICE (1 or 2): ");
    original();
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
        delete_multiple();
    }
    else if(isnum==1)
    {
        choice=atoi(choice1);
    }

    if(choice==1)
    {
        pale_green();
        int month,year,count=0;
        printf("\nENTER THE MONTH: ");
        original();
        char choice[10];
        int x,isnum=1;
        fgets(choice,sizeof(choice),stdin);
        if (choice[strlen(choice) - 1] == '\n')
        {
            choice[strlen(choice) - 1] = '\0';
        }


        for(x=0; x<strlen(choice); x++)
        {
            if(!isdigit(choice[x]))
            {
                isnum=0;
                break;
            }
        }

        if(isnum==0)
        {
            red();
            printf("MONTH MUST BE A NUMBER\n");
            original();
            try_menu_quit();
            delete_multiple();
        }
        else if(isnum==1)
        {
            month=atoi(choice);
        }
        pale_green();
        printf("ENTER THE YEAR: ");
        original();
        char choice1[10];
        int z,isnum1=1;
        fgets(choice1,sizeof(choice1),stdin);
        if (choice1[strlen(choice1) - 1] == '\n')
        {
            choice1[strlen(choice1) - 1] = '\0';
        }


        for(z=0; z<strlen(choice1); z++)
        {
            if(!isdigit(choice1[z]))
            {
                isnum1=0;
                break;
            }

        }

        if(isnum1==0)
        {
            red();
            printf("YEAR MUST BE A NUMBER\n");
            original();
            try_menu_quit();
            delete_multiple();
        }
        else if(isnum1==1)
        {
            year=atoi(choice1);
        }
        int i;
        account *acc=NULL;
        account *nacc=NULL;
        int n,j=0;
        acc = load(&n);
        char ch[100];
        int found=0;
        for(i=0; i<n; i++)
        {
            if((acc[i].date.month==month && acc[i].date.year==year)&&(acc[i].balance==0.0))
            {
                found=1;
                count++;
            }
            else
            {
                nacc = realloc(nacc, (j + 1) * sizeof(account));
                nacc[j]=acc[i];
                j++;
            }

        }
        if(found)
        {
            green();
            printf("%d ACCOUNTS DELETED SUCCESSFULLY\n",count);
            save(nacc,j);
            original();
        }
        else if(found==0)
        {
            red();
            printf("NO ACCOUNT WAS FOUND\n");
            original();
        }

    }

    else if(choice==2)
    {
        account *acc1=NULL;
        account  *acc2=NULL;
        int n,j,i,count=0,found=0;
        acc1=load(&n);
        time_t t=time(NULL);
        struct tm tm=*localtime(&t);
        int month =tm.tm_mon+1;
        int year =tm.tm_year+1900;
        int now= month+year*12;
        int date_diff;
        for(i=0; i<n; i++)
        {
            int creation=acc1[i].date.month+acc1[i].date.year*12;
            date_diff=now-creation;
            if((strcmp(acc1[i].status," inactive")==0&&date_diff>3)&&acc1[i].balance==0.0)
            {
                count++;
                found=1;
            }
            else
            {
                acc2 = realloc(acc2, (j + 1) * sizeof(account));
                acc2[j]=acc1[i];
                j++;
            }
        }

        if(found==1)
        {
            orange();
            printf("\nACCOUNTS THAT HAS BEEN INACTIVE FOR MORE THAN 90 DAYS AND BALANCE =ZERO WILL BE DELETED\n");
            green();
            printf("%d ACCOUNT(S) DELETED SUCCESSFULLY\n",count);
            save(acc2,j);
        }
        else if(found==0)
        {
            red();
            printf("NO ACCOUNT HAS BEEN INACTIVE FOR MORE THAN 90 DAYS AND BALANCE =ZERO\n");
            original();
        }
    }

    else
    {
        red();
        printf("INVALID INPUT\n");
        original();
        try_menu_quit();
        delete_multiple();
    }
    while(getchar()!='\n');
    menu_quit();
}
