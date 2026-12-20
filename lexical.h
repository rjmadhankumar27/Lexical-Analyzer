#ifndef LEXI_H
#define LEXI_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// Terminal colours
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define ORANGE  "\033[38;5;208m"
#define RESET   "\033[0m"

// Stores file information
typedef struct
{
    FILE *fptr;
    char *data;
    long filesize;
} Token;

typedef enum
{
    e_failure,
    e_success
} Status;

// Function declarations
void tokenize(const char *str);
char *removespace(Token *token, char *buffer);
Status validatefile(char *str);

#endif