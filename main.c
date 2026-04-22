#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "multiheader.h"
void title();
void end();
void menu(int opie);
void separators(void);

int main()
{
    title();
    char opie;

    do
    {
        printf("   __  ________  ____  __\n  /  |/  / __/ |/ / / / /\n / /|_/ / _//    / /_/ / \n/_/  /_/___/_/|_/\\____/  \n\n");
        printf("1 - Secure File\n2 - To Do list\n3 - Minigames\n4 - Calendar\n5 - Currency Converter\n6 - Exit\n");
        printf("\nSelect a function : ");
        scanf(" %c", &opie);
        if (isdigit(opie))
        {
            system("cls");
            separators();
            menu(opie - '0');
            system("cls");
            separators();
        }
        else
        {
            printf("Error. Only *Integers* accepted\n");
            fflush(stdin);
        }
    } while (opie != 6);

    return 0;
}

void title()
{
    printf("    __  ___      ____  _    __  ____  _ ___ __           ____                                       \n"
           "   /  |/  /_  __/ / /_(_)  / / / / /_(_) (_) /___  __   / __ \\_________  ____ __________ _____ ___ \n"
           "  / /|_/ / / / / / __/ /  / / / / __/ / / / __/ / / /  / /_/ / ___/ __ \\/ __ `/ ___/ __ `/ __ `__ \\ \n"
           " / /  / / /_/ / / /_/ /  / /_/ / /_/ / / / /_/ /_/ /  / ____/ /  / /_/ / /_/ / /  / /_/ / / / / / / \n"
           "/_/  /_/\\__,_/_/\\__/_/   \\____/\\__/_/_/_/\\__/\\__, /  /_/   /_/   \\____/\\__, /_/   \\__,_/_/ /_/ /_/  \n"
           "                                            /____/                    /____/                        \n");

    return;
}

void end()
{
    printf(" _________  ____  ____       _       ____  _____  ___  ____    ____  ____   ___   _____  _____  \n\
|  _   _  ||_   ||   _|     / \\     |_   \\|_   _||_  ||_  _|  |_  _||_  _|.'   `.|_   _||_   _| \n\
|_/ | | \\_|  | |__| |      / _ \\      |   \\ | |    | |_/ /      \\ \\  / / /  .-.  \\ | |    | |   \n\
    | |      |  __  |     / ___ \\     | |\\ \\| |    |  __'.       \\ \\/ /  | |   | | | '    ' |   \n\
   _| |_    _| |  | |_  _/ /   \\ \\_  _| |_\\   |_  _| |  \\ \\_     _|  |_  \\  `-'  /  \\ \\__/ /    \n\
  |_____|  |____||____||____| |____||_____\\____||____||____|   |______|  `.___.'    `.__.'     \n");
}

void separators(void)
{
    printf("\n------------x------------\n\n");
}

void menu(int opie)
{
    switch (opie)
    {
    case 1:
        printf("Secure File Selected.\n");
        securefile();
        break;

    case 2:
        printf("To Do List Selected.\n");
        todolist();
        break;

    case 3:
        printf("Mini Game Selected.\n");
        RNG();
        break;

    case 4:
        printf("Calender Selected.\n");
        calendar();
        break;

    case 5:
        currency();
        break;

    case 6:
        end();
        for (int i = 0; i < 300000000; i++)
            ;
        exit(0);
        break;

    default:
        printf("Not a valid option.\n");
    }
    return;
}
