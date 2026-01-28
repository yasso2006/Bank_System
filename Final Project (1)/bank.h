typedef struct
{
    int day;
    int month;
    int year;
    double amount;
    char transaction[10];
} last;

typedef struct
{
    char number[11];
    char name[100];
    char mail[100];
    double balance;
    char mobile[12];
    last date;
    char status[10];
} account;

void toLower(char* name);
int checkName(char* name);
account *load(int *count);
int searchNumber(account acc[], int n);
void querySearch(void);
void advanceSearch(void);
void save(account acc[], int n);

int DailyLimit(account acc, double amount);
void Withdraw(void);
void Deposit(void);
void Transfer(void);
void report(void);

int isValidEmail(char email[]);
void addaccount(void);
void modifyAccount(void);
void changeStatus(void);
void deleteAccount(void);
void delete_multiple(void);

void login(void);
void menu(void);
void menu_quit(void);
void try_menu_quit(void);
void quit(void);

void print(void);
void sortByDate(void);
void sortBystatus(void);
void sortByBalance(void);
void sortByName(void);
