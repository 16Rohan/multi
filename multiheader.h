#ifndef MULTIHEADER_H
#define MULTIHEADER_H

//STURCTURES
typedef struct {
    int index;
    char task[256];
    char status;
} TODO;

// Function declarations
void RNG();
void securefile();
void encrypt();
void decrypt();
void viewfile();
void clearandwrite();
void appendfile();

void calendar();
void printMonth(int opie);

void currency();
float currencymult(int in, int out);
void currencyopts(int option);

void todolist();
void checkexistence(TODO tlist[10]);
void optionstodo(int opie, TODO tlist[10], int *empty);

// End of function declarations

// MUSTAAAAAAAAAARRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRD
#endif
