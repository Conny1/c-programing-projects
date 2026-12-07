#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum type
{
    NUMBER,
    PLUS,
    MINUS,
    STAR,
    SLASH,
    LPAREN,
    RPAREN,
    IDENT,
    EQUALS,
    END
} type;
typedef struct token
{
    enum type;
    char *value;
} token;

void tokenizer(char *input)
{

    char *p = input;

    while (*p != '\0')
    {
        if (isspace((unsigned char)*p))
        {
            p++;
            continue;
        }
        if (isdigit((unsigned char)*p) || *p == "." && isdigit((unsigned char)*(p + 1)))
        {
            char *endPtr;
            double value = strtod(p, &endPtr);
            printf("Number: %g\n", value);
            p = endPtr;
            continue;
        }
        if (isalpha((unsigned char)*p))
        {
            printf("Letter:   %c\n", *p);
            p++;
            continue;
        }

        printf("Operator: %c\n", *p);
        p++;
    }
}

int main()
{

    char *input = NULL;
    size_t bufferSize = 0;
    printf("Claculater\n eg input( > 2 +3 *4) >> ");
    ssize_t charatersRead = getline(&input, &bufferSize, stdin);
    if (charatersRead != -1)
    {
        input[strcspn(input, "\n")];
        printf("Your input > %s", input);
        tokenizer(input);
    }
    free(input);

    return 0;
}