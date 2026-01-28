#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bank.h"
#include "colours.h"
#define limit 50000

int DailyLimit(account acc, double amount)
{
    last date;
    time_t t=time(NULL);
    struct tm tm=*localtime(&t);
    date.day=tm.tm_mday;
    date.month=tm.tm_mon+1;
    date.year=tm.tm_year+1900;

    char filename[20];
    strcpy(filename,acc.number);
    strcat(filename,".txt");
    FILE *f=fopen(filename,"r");

    char s[200];
    char *token;
    int i=0;
    last *tr=NULL;
    while(fgets(s,sizeof(s),f))
    {
        if(s[0]=='\n'||s[0]=='\0')
            continue;
        tr=realloc(tr,(i+1)*sizeof(last));
        token=strtok(s,"-");
        tr[i].day=atoi(token);
        token=strtok(NULL,"-");
        tr[i].month=atoi(token);
        token=strtok(NULL,",");
        tr[i].year=atoi(token);
        token=strtok(NULL,",");
        tr[i].amount=atof(token);
        token=strtok(NULL," ,\n");
        strcpy(tr[i].transaction,token);
        i++;
    }
    fclose(f);

    double totalamount = 0;
    for (int j=i-1; j>=0; j--)
    {
        if(tr[j].day==date.day&&tr[j].month==date.month&&tr[j].year==date.year)
        {
            if (strcmp(tr[j].transaction, "WITHDRAW") == 0)
                totalamount += tr[j].amount;
        }
        else
            break;
    }
    free(tr);

    if (totalamount+amount>limit)
        return 0;
    return 1;
}

void Withdraw(void)
{
    last date;
    time_t t=time(NULL);
    struct tm tm=*localtime(&t);
    date.day=tm.tm_mday;
    date.month=tm.tm_mon+1;
    date.year=tm.tm_year+1900;

    account *acc=NULL;
    int n,i;
    double amount;
    acc=load(&n);

    i=searchNumber(acc,n);
    while(i==-1)
    {
        red();
        printf("Please enter a correct account number.\n");
        original();
        try_menu_quit();
        i=searchNumber(acc,n);
    }

    if(strcmp(acc[i].status," inactive")==0)
    {
        red();
        printf("Your account is inactive.\n");
        original();
        free(acc);
        while(getchar() != '\n');
        menu_quit();
    }
    else
    {
        blue();
        printf("Enter withdrawl amount: ");
        original();

        while(scanf("%lf",&amount)!=1)
        {
            red();
            printf("Invalid amount.\n");
            while(getchar()!='\n');
            try_menu_quit();
            blue();
            printf("\nPlease re-enter the amount using numbers: ");
            original();
        }
        while(amount<=0)
        {
            red();
            printf("Invalid numbers.\n");
            while(getchar() != '\n');
            try_menu_quit();
            blue();
            printf("\nEnter a VALID amount to withdraw: ");
            original();
            scanf("%lf",&amount);
        }
        while(amount>acc[i].balance)
        {
            red();
            printf("Not enough funds.\n");
            while(getchar() != '\n');
            try_menu_quit();
            blue();
            printf("\nEnter a smaller amount to withdraw: ");
            original();
            scanf("%lf",&amount);
        }
        while(amount>10000)
        {
            red();
            printf("You have exceeded the maximum withdrawl limit (10,000 per transaction).\n");
            while(getchar() != '\n');
            try_menu_quit();
            blue();
            printf("\nEnter the amount to deposit: ");
            original();
            scanf("%lf",&amount);
        }

        if(DailyLimit(acc[i],amount)==0)
        {
            red();
            printf("You have exceeded your daily withdrawal limit.\n");
            while(getchar() != '\n');
            try_menu_quit();
            blue();
            printf("\nEnter less amount: ");
            original();
            scanf("%lf",&amount);
        }

        acc[i].balance-=amount;
        green();
        printf("The transaction was sucessful.\n");
        original();

        char filename[20];
        strcpy(filename,acc[i].number);
        strcat(filename,".txt");
        FILE *f=fopen(filename,"a");
        fprintf(f,"\n%2d-%2d-%4d,%.2lf,WITHDRAW",date.day,date.month,date.year,amount);
        fclose(f);
        save(acc,n);
        free(acc);
        while(getchar() != '\n');
        menu_quit();
    }
}

void Deposit(void)
{
    last date;
    time_t t=time(NULL);
    struct tm tm=*localtime(&t);
    date.day=tm.tm_mday;
    date.month=tm.tm_mon+1;
    date.year=tm.tm_year+1900;

    account *acc=NULL;
    int n,i;
    double amount;
    acc=load(&n);

    i=searchNumber(acc,n);
    while(i==-1)
    {
        red();
        printf("Please enter a correct account number.\n");
        original();
        try_menu_quit();
        i=searchNumber(acc,n);
    }

    if(strcmp(acc[i].status," inactive")==0)
    {
        red();
        printf("Your account is inactive.\n");
        original();
        free(acc);
        menu_quit();
    }
    else
    {
        blue();
        printf("Enter the amount to deposit: ");
        original();

        while(scanf("%lf",&amount)!=1)
        {
            red();
            printf("Invalid amount.\n");
            try_menu_quit();
            blue();
            printf("\nPlease re-enter the amount using numbers: ");
            original();
        }
        while(amount<=0)
        {
            red();
            printf("Invalid numbers.\n");
             while(getchar() != '\n');
            try_menu_quit();
            blue();
            printf("\nEnter a VALID amount to deposit: ");
            original();
            scanf("%lf",&amount);
        }
        while(amount>10000)
        {
            red();
            printf("You have exceeded the maximum deposit limit (10,000 per transaction).\n");
            while(getchar() != '\n');
            try_menu_quit();
            blue();
            printf("\nEnter the amount to deposit: ");
            original();
            scanf("%lf",&amount);
        }

        acc[i].balance+=amount;
        green();
        printf("The deposit was successful.\n");
        original();

        char filename[20];
        strcpy(filename,acc[i].number);
        strcat(filename,".txt");
        FILE *f=fopen(filename,"a");
        fprintf(f,"\n%2d-%2d-%4d,%.2lf,DEPOSIT",date.day,date.month,date.year,amount);
        fclose(f);
        save(acc,n);
        free(acc);
        while(getchar() != '\n');
        menu_quit();
    }
}

void Transfer(void)
{
    last date;
    time_t t=time(NULL);
    struct tm tm=*localtime(&t);
    date.day=tm.tm_mday;
    date.month=tm.tm_mon+1;
    date.year=tm.tm_year+1900;

    account *acc=NULL;
    int n,i,j;
    double amount;
    acc=load(&n);

    blue();
    printf("For the sender\n");
    original();
    i=searchNumber(acc,n);
    while(i==-1)
    {
        red();
        printf("Please enter a correct account number.\n");
        original();
        try_menu_quit();
        i=searchNumber(acc,n);
    }

    if(strcmp(acc[i].status," inactive")==0)
    {
        red();
        printf("The sender account is inactive.\n");
        original();
        free(acc);
        menu_quit();
    }
    else
    {
        blue();
        printf("\nFor the receiver\n");
        original();
        j=searchNumber(acc,n);
        while(j==-1)
        {
            red();
            printf("Please enter a correct account number.\n");
            original();
            try_menu_quit();
            j=searchNumber(acc,n);
        }

        if(strcmp(acc[j].status," inactive")==0)
        {
            red();
            printf("The receiver account is inactive.\n");
            original();
            menu_quit();
        }

        else
        {
            blue();
            printf("\nEnter the amount you want to transfer: ");
            original();

            while(scanf("%lf",&amount)!=1)
            {
                red();
                printf("Invalid amount.\n");
                //while(getchar()!='\n');
                try_menu_quit();
                blue();
                printf("\nPlease re-enter the amount using numbers: ");
                original();
            }

            while(amount<=0)
            {
                red();
                printf("Invalid numbers.\n");
                while(getchar() != '\n');
                try_menu_quit();
                blue();
                printf("\nEnter a VALID amount to transfer: ");
                original();
                scanf("%lf",&amount);
                if(amount>0)
                    break;
            }
            while(acc[i].balance<amount||acc[i].balance<=0)
            {
                red();
                printf("There's not enough funds.\n");
                while(getchar() != '\n');
                try_menu_quit();
                blue();
                printf("\nEnter the amount you want to transfer: ");
                original();
                scanf("%lf",&amount);
            }

            acc[i].balance-=amount;
            acc[j].balance+=amount;
            green();
            printf("The transaction was sucessful.\n");
            original();

            char filename1[20],filename2[20];
            strcpy(filename1,acc[i].number);
            strcat(filename1,".txt");
            strcpy(filename2,acc[j].number);
            strcat(filename2,".txt");
            FILE *f1=fopen(filename1,"a");
            fprintf(f1,"\n%2d-%2d-%4d,%.2lf,TRANSFER SENDER,%s",date.day,date.month,date.year,amount,acc[j].number);
            fclose(f1);
            FILE *f2=fopen(filename2,"a");
            fprintf(f2,"\n%2d-%2d-%4d,%.2lf,TRANSFER RECEIVER,%s",date.day,date.month,date.year,amount,acc[i].number);
            fclose(f2);
            save(acc,n);
            free(acc);
            while(getchar() != '\n');
            menu_quit();
        }
    }
}

void report(void)
{
    int n;
    account *acc = load(&n);
    int i = searchNumber(acc, n);
    while(i == -1)
    {
        try_menu_quit();
        i = searchNumber(acc, n);
    }

    char filename[20];
    strcpy(filename, acc[i].number);
    strcat(filename, ".txt");
    FILE *f=fopen(filename,"r");
    char s[50][100];
    int count = 0;
    while (fgets(s[count], sizeof(s[count]), f))
        count++;

    fclose(f);
    blue();
    printf("Your 5 last transactions:\n");
    int prints=0;
    green();
    printf("%s\n", s[count-1]);
    for(int j = count-2; prints < 5; j--)
    {
        printf("%s", s[j]);
        prints++;
    }
    original();
    free(acc);
    menu_quit();
}
