#include "lexical.h"

// List of C keywords recognized by this lexer.
const char *keywords[32] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do","double",
     "else", "enum", "extern", "float", "for", "goto", "if","int", "long", "register",
    "return", "short", "signed", "sizeof", "static", "struct", "switch", "typedef", "union",
     "unsigned", "void", "volatile", "while"
};

// Operators represented by one character.
const char single_operators[16] = {
    '+', '-', '*', '/', '%', '=', '>', '<',
    '&', '|', '^', '~', '!', '?', ':', '.'
};

// Multi-character operators, including <<= and >>=.
const char *double_operators[21] = {
    "++", "--", "+=", "-=", "*=", "/=", "%=",
    "==", "!=", ">=", "<=", "&&", "||",
    "<<", ">>", "&=", "|=", "^=", "<<=", ">>=", "->"
};

const char punctuators[8] = {'(', ')', '{', '}', '[', ']', ';', ','};

// Check whether the text is a C keyword
Status is_key(char* temp)
{
    // Compare the input with each keyword.
    for(int i = 0;i < 32;i++)
    {
        // A zero result means the strings match.
        if(strcmp(temp,keywords[i]) == 0)
        {
            return e_success;
        }
    }
    return e_failure;
}


// Check for a single-character operator
Status is_single_operator(char ch)
{
    // Search the single-character operator list.
    for(int i = 0; i < 16;i++)
    {
        if(ch == single_operators[i])
        {
            return e_success;
        }
    }
    return e_failure;
}

// Check for a punctuator
Status is_punctuator(char ch)
{
    for(int i = 0;i < 8;i++)
    {
        if(ch == punctuators[i])
        {
            return e_success;
        }
    }
    return e_failure;
}




// Store opening delimiters for matching later.
char open_symbols[100];
// Record the line where each delimiter opened.
int open_lines[100];
// Number of currently unmatched opening delimiters.
int count = 0;

// Normalize spaces and remove comments while preserving line numbers
char* removespace(Token* token,char* buffer)
{
    // Use i for the output buffer and j for the input.
    int i=0,j=0;

    while(token->data[j] != '\0')
    {
        // Skip carriage returns in Windows line endings.
        if(token->data[j] == '\r')
        {
            j++;
            continue;
        }

        // Preserve newlines inside block comments.
        if(token->data[j] == '\n')
        {
            buffer[i++] = '\n';
            j++;
            continue;
        }

        // Collapse consecutive spaces.
        if(token->data[j] == ' ')
        {
            if(i>0 && buffer[i-1]!=' ' && buffer[i-1]!='\n')
            {
                buffer[i++] = ' ';
            }
            j++;
            continue;
        }

        // Skip a single-line comment until the newline.
        if(token->data[j] =='/' && token->data[j+1]=='/')
        {
            j=j+2;
            while(token->data[j]!='\n' && token->data[j]!='\0')
            {
                j++;
            }
            continue;
        }

        // Skip a block comment until its closing marker.
        if(token->data[j]=='/' && token->data[j+1] =='*')
        {
            j = j+2;
            while(token->data[j]!='\0' && !(token->data[j]=='*' && token->data[j+1]=='/'))
            {
                // Preserve newlines inside block comments.
                if(token->data[j] == '\n')
                    buffer[i++] = '\n';
                j++;
            }
            // Advance past the closing block-comment marker if present.
            if(token->data[j] != '\0')
            {
                j = j+2;
            }
            continue;
        }

        // Copy the current character into the output.
        buffer[i++] = token->data[j++];
    }

    // Terminate the output as a C string.
    buffer[i] = '\0';
    return buffer;
}

// Identify and print tokens from the source text
void tokenize(const char* str)
{
    // Reset delimiter tracking for this input.
    count = 0;
    int i = 0;
    // Start source line numbering at one.
    int line = 1;

    // Print the token table headings.
    printf(GREEN "\n%-10s  %-20s  %-20s\n" RESET, "LINE NO", "TOKEN TYPE", "LEXEME");
    printf(ORANGE "--------------------------------------------------\n" RESET);

    // Scan the source until the string terminator.
    while(str[i] != '\0')
    {
        // Update the source line number.
        if(str[i] == '\n')
        {
            line++;
            i++;
            continue;
        }

        // Ignore whitespace between tokens.
        if(isspace((unsigned char)str[i]))
        {
            i++;
            continue;
        }

        // Handle preprocessor directives
        // Read a preprocessor directive through the end of the line.
        if(str[i] == '#')
        {
            char temp[128];
            int k = 0;

            while(str[i] != '\0' && str[i]!='\n')
            {
                if(k<127)
                {
                    temp[k++] = str[i++];
                }
                else
                {
                    i++;
                }
            }

            temp[k] = '\0';

            // Check the delimiters of an include directive.
            if(strncmp(temp,"#include",8) == 0)
            {
                char* open  = strchr(temp,'<');
                char* close =strchr(temp,'>');
                char* first_quote = strchr(temp,'"');
                char* second_quote = first_quote ? strchr(first_quote+1,'"') : NULL;

                // Report a missing closing angle bracket.
                if(open && !close)
                {
                    printf(RED "Error [Line %d]: Lexical error - Missing closing '>' in #include\n" RESET,line);

                }
                // Report a missing closing quote.
                else if(first_quote && !second_quote)
                {
                    printf(RED "Error [Line %d]: Lexical error - Missing closing '\"' in #include\n" RESET, line);
                }
                // An include needs an angle bracket or quote.
                else if(!open && !first_quote)
                {
                    printf(RED "Error [Line %d]: Lexical error - Expected '<' or '\"' in #include\n" RESET, line);
                }
                else 
                {
                    printf(GREEN "%-10d  %-20s  %-20s\n" RESET, line, "PREPROCESSOR", temp);
                }
            }
            else
            {
                printf(GREEN "%-10d  %-20s  %-20s\n" RESET, line, "PREPROCESSOR", temp);
            }
            continue; 
        }

        // Read a string literal beginning with a double quote.
        if(str[i] == '"')
        {
            char temp[128];
            int k = 0;
            temp[k++] = str[i++];

            while(str[i]!='\0' && str[i]!='"' && str[i]!='\n')
            {
                if(k < (int)sizeof(temp) - 2)
                    temp[k++] = str[i];
                i++;
            }

            // Check whether the string has a closing quote.
            if(str[i]!='"')
            {
                printf(RED "Error [Line %d]: Lexical error - Unterminated string literal\n" RESET,line);
            }
            else
            {
                if(k < (int)sizeof(temp) - 1)
                     temp[k++] = str[i];
                 i++;
                temp[k] = '\0';
                printf(GREEN "%-10d | %-20s  %-20s\n" RESET, line, "STRING LITERAL", temp);
            }
            continue;
        }

        // Read a character constant.
        if(str[i] == '\'')
        {
            char temp[32];
            int k = 0;
            temp[k++] = str[i++];

            // Read a character constant.
            if(str[i] == '\'')
            {
                i++;
                printf(RED "Error [Line %d]: Lexical error - Empty character constant\n" RESET, line);
                continue;
            }

            // Handle an escaped character in the constant.
            if(str[i] == '\\')
            {
                temp[k++] = str[i++];
                // Read hexadecimal digits after the escape prefix.
                if(str[i] == 'x')
                {
                    temp[k++] = str[i++];
                    while(isxdigit((unsigned char)str[i]))
                    {
                        if(k < 30)
                            temp[k++] = str[i];
                        i++;
                    }
                }
                else if(str[i] != '\0' && str[i]!='\n')
                {
                    temp[k++] = str[i++];
                }
            }
            else if(str[i]!='\'' && str[i]!='\0' && str[i]!='\n')
            {
                temp[k++] = str[i++];
            }
            
            if(str[i] != '\'')
            {
                while(str[i]!='\0' && str[i]!='\'' && str[i]!='\n')
                {
                    if(k < 30)
                    {
                        temp[k++] = str[i];
                    }
                    i++;
                }
                // Read a character constant.
                if(str[i] == '\'')
                {
                    temp[k++] = str[i++];
                    temp[k] = '\0';
                    printf(RED "Error [Line %d]: Lexical error - Multi-character constant '%s'\n" RESET,line,temp);
                }
                else 
                {
                    printf(RED "Error [Line %d]: Lexical error - Unterminated character literal\n" RESET,line);
                }
            }
            else
            {
                temp[k++] = str[i++];
                temp[k] = '\0';
                printf(GREEN "%-10d  %-20s  %-20s\n" RESET, line, "CHARACTER CONSTANT", temp);
            }
            continue;
        }

        // Identifiers may start with a letter or underscore.
        if(isalpha((unsigned char)str[i]) || str[i] == '_')
        {
            char temp[128];
            int k = 0;

            // Collect the remaining identifier characters.
            while(isalnum((unsigned char)str[i]) || str[i] == '_')
            {
                if(k < (int)sizeof(temp) - 1)
                    temp[k++] = str[i];
                i++;
            }
            temp[k] = '\0';
        

            // Classify the word as a keyword when it matches the list.
            if(is_key(temp))
            {
                printf(GREEN "%-10d  %-20s  %-20s\n" RESET, line, "KEYWORD", temp);
            }
            else
            {
                int peek = i;
                while(str[peek] == ' ')
                peek++;

                // Collect array dimensions following an identifier.
                if(str[peek] == '[')
                {
                    char arr[128];
                    snprintf(arr,sizeof(arr),"%s",temp);
                    int index = strlen(arr);

                    // Handle multiple array dimensions.
                    while(str[peek] == '[')
                    {
                        if(index < (int)sizeof(arr) - 1)
                            arr[index++] = str[peek];
                        peek++;

                        // Collect the array index until a closing bracket.
                        while(str[peek] != '\0' && str[peek] != ']' && str[peek] != ';')
                        {
                            if(str[peek] != ' ')
                            {
                                if(index < (int)sizeof(arr) - 1)
                                    arr[index++] = str[peek];
                            }
                            peek++;
                        }
                        if(str[peek] == ']')
                        {
                             if(index < (int)sizeof(arr) - 1)
                                arr[index++] = str[peek];
                            peek++;
                        }
                    }
                    arr[index] = '\0';
                    printf(GREEN "%-10d  %-20s  %-20s\n" RESET, line, "ARRAY", arr);
                    i = peek;
                    continue;
                }
                printf(GREEN "%-10d  %-20s  %-20s\n" RESET, line, "IDENTIFIER", temp);
            }
            continue;
        }


        // Handle numeric constants
        // Recognize a number beginning with a digit or decimal point.
        if(isdigit((unsigned char)str[i]) || (str[i] == '.' && isdigit((unsigned char)str[i+1])))
        {
            char temp[64];
            int k = 0,is_float = 0,dot_count = 0;

            // Collect digits and count decimal points.
            while(isdigit(str[i]) || str[i] == '.')
            {
                if(str[i] == '.')
                {
                    is_float = 1;
                    dot_count++;
                }
                if(k < 63)
                {
                    temp[k++] = str[i++];
                }
                else
                    i++;
            }

            // Handle scientific notation.
            if(str[i] == 'e' || str[i] == 'E')
            {
                is_float = 1;
                if(k < 63)
                    temp[k++] = str[i];
                i++;

                // An exponent may contain a sign.
                if(str[i] == '+' || str[i] == '-')
                {
                    if(k < 63)
                        temp[k++] = str[i];
                    i++;
                }

                // An exponent must contain at least one digit.
                if(!isdigit((unsigned char)str[i]))
                {
                    printf(RED "Error [Line %d]: Lexical error - Invalid exponent\n" RESET, line);
                    continue;
                }

                while(isdigit((unsigned char)str[i]))
                {
                    if(k < 63)
                        temp[k++] = str[i];
                    i++;
                }
            }

            // Check floating-point suffixes or select the token type.
            if(is_float)
            {
                if(str[i] == 'f' || str[i] == 'F' ||
                   str[i] == 'l' || str[i] == 'L')
                {
                    if(k < 63)
                        temp[k++] = str[i];
                    i++;
                }
            }
            else
            {
                while(str[i] == 'u' || str[i] == 'U' ||
                      str[i] == 'l' || str[i] == 'L')
                {
                    if(k < 63)
                        temp[k++] = str[i];
                    i++;
                }
            }

            // Identifiers may start with a letter or underscore.
            if(isalpha((unsigned char)str[i]) || str[i] == '_')
            {
                while(isalnum((unsigned char)str[i]) || str[i]=='_')
                {
                    if(k < 63)
                        temp[k++] = str[i];
                    i++;
                }
                temp[k] = '\0';

                printf(RED "Error [Line %d]: Lexical error - Invalid Identifier '%s'\n" RESET,line,temp);
                continue;
            }
            temp[k] = '\0';

            // Reject numbers containing multiple decimal points.
            if(dot_count > 1)
            {
                printf(RED "Error [Line %d]: Lexical error - Invalid float literal '%s'\n" RESET,line,temp);
                continue;
            }

            // Check floating-point suffixes or select the token type.
            if(is_float)
                printf(GREEN "%-10d  %-20s  %-20s\n" RESET, line, "FLOAT CONSTANT", temp);
            else
                printf(GREEN "%-10d  %-20s  %-20s\n" RESET, line, "DECIMAL CONSTANT", temp);

            continue;   
        }

        // Match longer operators first
        // Track whether a multi-character operator was found.
        int matched_double = 0;

        // Try longer operators first to avoid splitting them.
        for(int length = 3; length >= 2 && !matched_double; length--)
        {
            for(int d = 0; d < 21; d++)
            {
                if(strlen(double_operators[d]) == (size_t)length &&
                   strncmp(&str[i], double_operators[d], length) == 0)
                {
                    printf(GREEN "%-10d  %-20s  %s\n" RESET, line, "DOUBLE OPERATOR", double_operators[d]);
                    i += length;
                    matched_double = 1;
                    break;
                }
            }
        }
        if(matched_double)
            continue;

        // Check for a single-character operator.
        if(is_single_operator(str[i]))
        {
            printf(GREEN "%-10d  %-20s  %c\n" RESET, line, "OPERATOR", str[i]);
                i++;
                continue;
        }

        // Track matching brackets, braces and parentheses
        // Handle punctuation and check delimiter pairs.
        if(is_punctuator(str[i]))
        {
            char ch  = str[i];
            // Push an opening delimiter onto the stack.
            if(ch == '(' || ch == '{' || ch == '[')
            {
                if(count < 100)
                {
                    open_symbols[count] = ch;
                    open_lines[count] = line;
                    count++;
                }
            }
            // Match a closing delimiter against the latest opening one.
            else if(ch ==')' || ch =='}' || ch == ']')
            {
                // A closing delimiter needs a corresponding opening one.
                if(count == 0)
                {
                    printf(RED "Error [Line %d]: Unmatched closing delimiter '%c'\n" RESET, line, ch);
                }
                else 
                {
                    // Pop the most recent opening delimiter.
                    count--;
                    char last_open = open_symbols[count];
                    int last_line = open_lines[count];

                    if((ch == ')' && last_open != '(') ||
                    (ch == ']' && last_open != '[') ||
                    (ch == '}' && last_open != '{'))
                    {
                        printf(RED "Error [Line %d]: Mismatched delimiter '%c' (opened '%c' at Line %d)\n" RESET,line, ch, last_open, last_line);
                    }
                }
            }
            printf(GREEN "%-10d  %-20s  %c\n" RESET, line, "SPECIAL SYMBOL", ch);
            i++;
            continue;
        }
        printf(GREEN "%-10d  %-20s  %c\n" RESET, line, "UNKNOWN", str[i]);
        // Report an unrecognized character.
        printf(RED "Error [Line %d]: Lexical error - Unrecognized symbol '%c'\n" RESET, line, str[i]);
        i++;
    }
    // Report any opening delimiters left on the stack.
    for (int k = 0; k < count; k++)
    {
        printf(RED "Error [Line %d]: Missing closing delimiter for '%c'\n" RESET, open_lines[k], open_symbols[k]);
    }
}



