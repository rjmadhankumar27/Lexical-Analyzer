#include "lexical.h"

Token token;

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if(argc != 2)
    {
        printf(YELLOW "Usage: ./a.out <filename.c>\n" RESET);
        return 1;
    }

    if(!validatefile(argv[1]))
    {
        printf(RED "Invalid file format. Please provide a .c file\n" RESET);
        return 1;
    }

    token.fptr = fopen(argv[1], "r");

    if(token.fptr == NULL)
    {
        printf(RED "Unable to open file\n" RESET);
        return 1;
    }

    // Find the file size
    fseek(token.fptr, 0, SEEK_END);
    token.filesize = ftell(token.fptr);
    rewind(token.fptr);

    token.data = malloc(token.filesize + 1);

    if(!token.data)
    {
        printf(RED "Memory allocation failed\n" RESET);
        fclose(token.fptr);
        return 1;
    }

    size_t size = fread(token.data, 1, token.filesize, token.fptr);

    token.data[size] = '\0';
    fclose(token.fptr);

    char *buffer = malloc(token.filesize + 1);

    if(buffer == NULL)
    {
        printf(RED "Memory allocation failed\n" RESET);
        free(token.data);
        return 1;
    }

    // Remove whitespace before tokenization
    if(removespace(&token, buffer))
    {
        free(token.data);
        token.data = buffer;
    }
    else
    {
        free(buffer);
    }

    printf(GREEN "File loaded successfully\n" RESET);
    tokenize(token.data);

    free(token.data);
    return 0;
}

// Check whether the filename ends with .c
Status validatefile(char *str)
{
    int len = strlen(str);

    if(len >= 2 && !strcmp(&str[len - 2], ".c"))
    {
        return e_success;
    }

    return e_failure;
}