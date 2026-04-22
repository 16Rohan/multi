//INCLUSIONS
#include <stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include"multiheader.h"
#define PASS_CREATE "P4BF7G060NYjWDD8isqnEOrZ2xYRr8rWa"


//DECLARATIONS 
void RNG();
void securefile();
    void encrypt();
    void decrypt();
    void viewfile();
    void clearandwrite();
    void appendfile();
;

void calendar();
void printMonth(int opie);

void currency();
float currencymult(int in,int out);
void currencyopts(int option);

void checkexistence(TODO tlist[10]);
void optionstodo(int opie, TODO tlist[10], int *empty);
void todolist();



//DEFINITIONS

void RNG()
{
    int num, guess = 0, tries = 4;
    char playAgain;

    srand(time(0)); // Seed the random number generator

    printf("RANDOM NUMBER GUESSER GAME\n");

    do {
        num = (rand() % 50) + 1;  // Generate a random number between 1 and 50
        printf("Guess a Number from 1 to 50: ");

        for (int i = 0; i <= tries; i++) {
            scanf("%d", &guess);

            if (guess == num) {
                printf("You guessed the right number!\n");
                break;
            } else {
                if ((tries - i) > 0) {
                    printf("Wrong Guess, Try again!\n");
                }
                printf("You have %d tries left\n", tries - i);

                if (guess < num && (tries - i) >= 0) {
                    printf("HINT: The actual number is greater than the guess\n");
                } else if (guess > num && (tries - i) >= 0) {
                    printf("HINT: The actual number is lesser than the guess\n");
                }
            }
        }

        printf("The actual number was %d\n", num);
        printf("Would you like to try again? (y): ");
        scanf(" %c", &playAgain);

    } while (playAgain == 'y' || playAgain == 'Y');

    printf("Game over\n");

    return;
}

void securefile()
{
    FILE *pwd = fopen("storage.dat","r");
    if(pwd==NULL)
    {
        fclose(pwd);
        pwd = fopen("storage.dat","w");
        fputs("P4BF7G060NYjWDD8isqnEOrZ2xYRr8rWas",pwd);
        fclose(pwd);
    }

    if((pwd = fopen("securefile.dat","r"))==NULL)
    {
        fclose(pwd);
        pwd=fopen("securefile.dat","w");
        fclose(pwd);
    }

    pwd = fopen("storage.dat","r");

    char pass[14],temp[14],auth[34];
    int choice,tries=3,f=1;
    
    fgets(auth, sizeof(auth), pwd);
    auth[strcspn(auth, "\n")] = '\0';  // Remove the newline if present
    fclose(pwd);

    while ((strcmp(auth,PASS_CREATE) == 0) && tries > 0) 
    {
        printf("Create your password (8 to 13 characters): ");
        scanf(" %[^\n]", pass);  
        f = 1;
        tries--;
        
        // Validate the password length
        if (strlen(pass) < 8 || strlen(pass) > 13) {
            printf("Password must be between 8 and 13 characters.\n");
            printf("%d tries left.\n", tries);
            f = 0;
        } else {
            pwd = fopen("storage.dat","w");
            fprintf(pwd, "%s", pass);
            fclose(pwd);
            break;
        }

        if (tries == 0) {
            printf("Password creation failed.\n");
            fclose(pwd);  // Close the file before returning
            return;
        }
    }

    tries = 3;

    while ((strcmp(auth,"PASSWORDNOTCREATEDYET") != 0) && tries > 0) 
    {
        if(tries==3)
        {
        pwd = fopen("storage.dat","r");
            fscanf(pwd,"%s",pass);
            fclose(pwd);
        }

        printf("Enter your current password: ");
        scanf(" %[^\n]", temp);

        if (strcmp(pass, temp) == 0) 
        {
            printf("Authenticated.\n");
            break;
        }
        else if(tries==1)
        {
            printf("Authentication Failed.\n");
            return;
        } 
        else 
        {
            printf("Passwords do not match.\n");
            tries--;
        }
    }   

    printf("\n1 - View\n2 - Append\n3 - Clear and Write\n4 - Change your password\n5 - Exit\n\nEnter the function you want to perform : ");
    scanf("%d",&choice);
 
    switch (choice) {
        case 1:
                decrypt();
                viewfile();
                printf("\n------------x------------\nPress any key to exit.\n");
                getchar();
                getchar();
                encrypt();
                break;
            
        case 2:
                decrypt();
                appendfile();
                encrypt();
                break;
            
        case 3:
                clearandwrite();
                encrypt();
                break;
            
        case 4:
                // Changing password (authentication process)
                pwd = fopen("storage.dat","r");
                fscanf(pwd,"%s",pass);
                fclose(pwd);
                printf("Enter your current password: ");
                scanf(" %[^\n]", temp);

            if (strcmp(pass, temp) == 0) 
            {
                pwd = fopen("storage.dat","w");
                printf("Authenticated.\n");
                printf("Create your new password (8 to 13 characters): ");
                scanf(" %[^\n]", pass);

                // Validate the new password length
                if (strlen(pass) < 8 || strlen(pass) > 13) {
                    printf("New password must be between 8 and 13 characters.\n");
                    fclose(pwd);
                    break;
                }
                else
                {
                    printf("Password Changed.\n");
                    fprintf(pwd,"%s",pass);
                    fclose(pwd);
                }
            } 
            else 
            {
                printf("Passwords do not match.\n");
            }
            break;
            
        case 5:
            printf("Exiting...\n");
            return;
            break;
            
        default:
            printf("Invalid option. Please try again.\n");
            break;
        }
}

void viewfile() {
    FILE *fp;
    char ch;

    fp = fopen("securefile.dat", "r");
    if (fp == NULL) {
        fclose(fp);
        printf("Error.\n");
        return;
    }

    if ((ch = fgetc(fp)) == EOF) {
        printf("File is empty. Write something.\n");
    } 
    else {
        //read
        fseek(fp, 0, SEEK_SET);
        printf("\nFile contents:\n------------x------------\n");
        while ((ch = fgetc(fp)) != EOF) {
            putchar(ch);
        }
    }

    fclose(fp);
}


void appendfile() {
    FILE *fp = fopen("securefile.dat", "a");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return;
    }

    char buffer[256]; 
    printf("Enter text to append :\n");

    // Read input
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        fputs(buffer, fp);
    }

    fclose(fp);
}

void clearandwrite() {
    FILE *fp = fopen("securefile.dat", "w");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return;
    }

    char buffer[256];
    printf("Enter text to overwrite the file :\n");

    // Read input
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        fputs(buffer, fp);
    }

    fclose(fp);
}


void encrypt() {
    FILE *fp = fopen("securefile.dat", "r+");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    char *buffer = malloc(fileSize + 1);
    if (buffer == NULL) {
        printf("Memory allocation failed.\n");
        fclose(fp);
        return;
    }

    fread(buffer, 1, fileSize, fp);
    for (long i = 0; i < fileSize; i++) {
        buffer[i] += 2;  // Shift characters by 2 for encryption
    }

    fseek(fp, 0, SEEK_SET);
    fwrite(buffer, 1, fileSize, fp);
    free(buffer);
    fclose(fp);
}

void decrypt() {
    FILE *fp = fopen("securefile.dat", "r+");
   

    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    char *buffer = malloc(fileSize + 1);
    if (buffer == NULL) {
        printf("Memory allocation failed.\n");
        fclose(fp);
        return;
    }

    fread(buffer, 1, fileSize, fp);
    for (long i = 0; i < fileSize; i++) {
        buffer[i] -= 2;  // Shift characters by 2 for decryption
    }

    fseek(fp, 0, SEEK_SET);
    fwrite(buffer, 1, fileSize, fp);
    free(buffer);
    fclose(fp);
}

void calendar()
{
    {

        int opie=0;
        printf("1 - Print Current Month\n2 - Enter custom month & year\n");
        printf("Select an option : ");

        while(opie!=0||opie!=1||opie!=2)
        {
            scanf("%d",&opie);

            if(opie==0)
            {
                break;
            }
            else
            {
                printMonth(opie);
                break;
            }
        }
    }
}

void printMonth(int opie) {

    int year, month;
    char leave;
    if(opie==2)
    {
    printf("Enter the year: ");
    scanf("%d", &year);
    printf("Enter the month (1-12): ");
    scanf("%d", &month);
    if(month<1||month>12){
        printf("Invalid Month Entered.\n");
        return;
    }
    }
    else
    {
        time_t t;
        struct tm tinfo;
        time(&t);
        localtime_s(&tinfo,&t);
        month = tinfo.tm_mon+1;
        year = tinfo.tm_year+1900;
    }

    char *months[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    //checking for leap year
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
        daysInMonth[1] = 29; 
    }

    printf("%s %d\n", months[month - 1], year);

    printf("Su Mo Tu We Th Fr Sa\n");

    time_t currentTime = time(NULL);
    struct tm *currentDate = localtime(&currentTime);
    struct tm firstDay = {0};

    firstDay.tm_year = year - 1900;
    firstDay.tm_mon = month - 1;
    firstDay.tm_mday = 1;

    mktime(&firstDay);
    int firstDayOfWeek = firstDay.tm_wday;

    int day = 1;
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            if (i == 0 && j < firstDayOfWeek) {
                printf("   ");  // Print spaces for the first week
            } else if (day <= daysInMonth[month - 1]) {
                printf("%2d ", day);
                day++;
            } else {
                printf("   ");  // Print spaces for the last week
            }
        }
        printf("\n");
    }

    printf("Enter E to exit : ");
    scanf(" %c",&leave);
    fflush(stdin);

    if(leave=='E'||leave=='e')
    return;
    else
    calendar();
}

void currency()
{
    FILE *currency;
    char *CLIST[] = {"INR","USD","EUR","AUD","KWD","GBP","JPY","CNY"};
    int in,out,option;
    float inamt,outamt,multiplier;

    if((currency = fopen("conversion.dat","r"))==NULL)
    {
        fclose(currency);
        currency = fopen("conversion.dat","w");
        fclose(currency);
    }

    printf("Currency Converter Selected.\n");

    printf("1 - Read Previous Transactions\n2 - Clear Transactions\n3 - Convert Currencies\nChoose an Option : ");
    scanf("%d",&option);
    if(option<1||option>3)
    {
        printf("Invalid Option Chosen.\n");
        return;
    }
    else
    {
        currencyopts(option);
        if(option!=3)
        return;
    }
    

    for(int i=0;i<8;i++)
    {
        printf("%d - %s\n",i+1,CLIST[i]);
    }
    printf("Enter input and output currencies : ");
    scanf("%d%d",&in,&out);

    if(in<1||in>8||out<1||out>8)
    {
        printf("Invalid Indexes.\n");
        return;
    }

    printf("Enter input amount in %s : ",CLIST[in-1]);
    scanf("%f",&inamt);

    if(inamt < 0)
    {
        printf("Invalid amount entered.\n");
        return;
    }

    currency = fopen("conversion.dat","a");
    outamt = inamt*currencymult(in,out);
    printf("The converted amount is %.2f %s.\n",outamt,CLIST[out-1]);
    fprintf(currency,"%.2f %s -> %.2f %s\n",inamt,CLIST[in-1],outamt,CLIST[out-1]);
    fclose(currency);
    printf("\n------------x------------\nPress any key to exit.\n");
    getchar();
    getchar();
    
    return;

}

float currencymult(int in,int out)
{
    float conversionRates[8][8] = {
    // INR    USD     EUR     AUD     KWD     GBP     JPY     CNY
    {1.0,   0.012,  0.011,  0.019,  0.0037, 0.010,  1.68,  0.093},    // INR
    {83.0,  1.0,    0.91,   1.42,   0.31,   0.81,   139.0, 7.74},     // USD
    {89.0,  1.1,    1.0,    1.56,   0.34,   0.89,   153.0, 8.5},      // EUR
    {52.0,  0.71,   0.64,   1.0,    0.22,   0.56,   98.0,  5.4},      // AUD
    {272.0, 3.2,    2.9,    4.5,    1.0,    2.5,    450.0, 25.0},     // KWD
    {99.0,  1.23,   1.12,   1.78,   0.4,    1.0,    177.0, 9.9},      // GBP
    {0.6,   0.007,  0.0065, 0.01,   0.0022, 0.0056, 1.0,   0.056},    // JPY
    {10.7,  0.13,   0.12,   0.18,   0.04,   0.1,    18.0,  1.0}       // CNY
    };

    return conversionRates[in-1][out-1];
}

void currencyopts(int option)
{
    FILE *cfp = fopen("conversion.dat","r");
    char ch;
    switch(option)
    {
        case 1:
        printf("-------CONVERSIONS-------\n");
        while((ch=fgetc(cfp))!=EOF)
        {
            putchar(ch);
        }
        fclose(cfp);
        printf("\n------------x------------\nPress any key to exit.\n");
        getchar();
        getchar();
        return;

        case 2:
        fclose(cfp);
        cfp = fopen("conversion.dat","w");
        fclose(cfp);
        printf("Transactions cleared.\n");
        return;
        
        case 3:
        fclose(cfp);
        break;
    }
    return;
}

void todolist() {
    FILE *todo;
    int empty = 1, opie;
    TODO tlist[10];

    checkexistence(tlist);
    todo = fopen("diaryfile.dat", "rb");

    for (int i = 0; i < 10; i++) {
        fread(&tlist[i], sizeof(TODO), 1, todo);
        if (strcmp(tlist[i].task, "<empty>") != 0)
            empty = 0;
    }

    fclose(todo);

    do {
        printf("1 - View Tasks\n2 - Mark Task\n3 - Clear Tasks\n4 - Add Tasks\n5 - Exit\nSelect your choice : ");
        scanf("%d", &opie);

        if (opie < 1 || opie > 5) {
            printf("Invalid Operator.\n");
        } 
        else if (opie == 5) {
            break;
        } 
        else {
            optionstodo(opie, tlist, &empty);
        }
    } while (opie != 5);

    return;
}

void checkexistence(TODO tlist[10]) {
    FILE *todo;
    char ch;
    todo = fopen("diaryfile.dat", "rb");

    if (todo == NULL || (ch = fgetc(todo)) == EOF) {
        fclose(todo);
        todo = fopen("diaryfile.dat", "wb");

        for (int i = 0; i < 10; i++) {
            tlist[i].index = i + 1;
            strcpy(tlist[i].task, "<empty>");
            tlist[i].status = '0';
            fwrite(&tlist[i], sizeof(TODO), 1, todo);
        }
    }
    fclose(todo);
}

void optionstodo(int opie, TODO tlist[10], int *empty) {
    FILE *todo;
    int mark;

    switch (opie) {
        case 1:  // View Tasks
            if (*empty) {
                printf("To Do List Empty.\n");
                return;
            }
            printf("-----TASKS-----\n");
            for (int i = 0; i < 10; i++) {
                printf("%d - ", tlist[i].index);
                if (strcmp(tlist[i].task, "<empty>") != 0) {
                    printf("%s [%c]\n", tlist[i].task, tlist[i].status);
                } else {
                    printf("Unassigned task\n");
                }
            }
            printf("---------------\n");
            break;

        case 2:  // Mark Task
            printf("Enter the index of task you want to mark (1-10) : ");
            scanf("%d", &mark);
            mark--;

            if (mark < 0 || mark > 9) {
                printf("Invalid Index.\n");
                return;
            } else if (strcmp(tlist[mark].task, "<empty>") == 0) {
                printf("Task is not assigned.\n");
                return;
            } else if (tlist[mark].status == '1') {
                printf("Task already marked.\n");
                return;
            } else {
                tlist[mark].status = '1';
                printf("Marked task.\n");
            }
            break;

        case 3:  // Clear Tasks
            todo = fopen("diaryfile.dat", "wb");
            fclose(todo);
            *empty = 1;
            checkexistence(tlist);
            printf("Cleared.\n");
            break;

        case 4:  // Add Task
            printf("Enter the index of the task to assign (1-10) : ");
            scanf("%d", &mark);
            mark--;  

            if (mark < 0 || mark > 9) {
                printf("Invalid Index.\n");
                return;
            } else if (strcmp(tlist[mark].task, "<empty>") != 0) {
                printf("Task is already assigned.\n");
                return;
            } else {
                printf("Enter task to assign : ");
                fflush(stdin);  
                scanf("%[^\n]", tlist[mark].task);  
                tlist[mark].status = '0';  
                *empty = 0;  
            }

            
            todo = fopen("diaryfile.dat", "wb");
            for (int i = 0; i < 10; i++) {
                fwrite(&tlist[i], sizeof(TODO), 1, todo);  
            }
            fclose(todo);  
            break;
    }

    return;
}