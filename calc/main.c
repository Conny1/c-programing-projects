#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

enum
{
    TOK_NUMBER,
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_NAME,
    TOK_EQUALS,
    TOK_END
};

typedef struct Token
{
    int type;     // math operators
    double value; // used when its a number
    char name;
} Token;

typedef struct Node
{
    Token *val;
    struct Node *left;
    struct Node *right;
} Node;

double dfscalculate(Node *tree)
{
    if (!tree || !tree->left)
        return tree->val->value;
    double leftVal = dfscalculate(tree->left);
    // printf("running %lf \n", tree->right->val->value );

    double righttVal = dfscalculate(tree->right);

    switch (tree->val->name)
    {
    case '+':
        double total = leftVal + righttVal;
        return total;
    case '-':
        total = leftVal - righttVal;
        return total;
    case '*':
        total = leftVal * righttVal;
        return total;
    case '/':
        total = leftVal / righttVal;
        return total;

    default:
        return 0;
    }
}

Node *dfsLastNode(Node *tree, Node **last)
{
    if (!tree)
        return NULL;

    dfsLastNode(tree->left, last);
    *last = tree;
    return dfsLastNode(tree->right, last);
}

Node *parse_factor(Token *token)
{

    if (token == NULL)
    {
        return NULL;
    }

    Node *n = malloc(sizeof(Node));
    if (n == NULL)
    {
        printf("error assigning memory");
        return NULL;
    }

    n->val = token;
    n->left = NULL;
    n->right = NULL;

    return n;
}
Node *parse_term(Token *token, Token *leftToken, Token *rightToken)
{
    Node *n = malloc(sizeof(Node));
    if (n == NULL)
    {
        printf("error assigning memory");
        return NULL;
    }

    n->val = token;

    n->left = parse_factor(leftToken);
    n->right = parse_factor(rightToken);
    return n;
}
Node *parse_expression(Token *tokens, size_t *count)
{
    Node *tree = NULL;

    for (size_t i = 0; i <= *count; i++)
    {
        if (tokens[i].type != TOK_NUMBER)
        {
            if (tree == NULL)
            {

                if (i == *count - 2) // i never reaches the last value only the last operator.So we use -2 intstead of 1
                {
                    tree = parse_term(&tokens[i], &tokens[i - 1], &tokens[i + 1]);
                }
                else
                {

                    tree = parse_term(&tokens[i], &tokens[i - 1], NULL);
                }
            }
            else
            {
                // loop to the last Node and attache the new Node.

                Node *prevNode = NULL;
                dfsLastNode(tree, &prevNode);

                if (i == *count - 2) // i never reaches the last value only the last operator.So we use -2 intstead of 1
                {
                    prevNode->right = parse_term(&tokens[i], &tokens[i - 1], &tokens[i + 1]);
                }
                else
                {

                    prevNode->right = parse_term(&tokens[i], &tokens[i - 1], NULL);
                }
            }
        }
    }
    // update the last value in the token whc is a leaf node

    return tree;
}
void tokenizer(Token *tokens, size_t *count, char *input)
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
            p = endPtr;
            tokens[*count].value = value;
            tokens[*count].type = TOK_NUMBER;
            tokens[*count].name = '\0';
            (*count)++;
            // printf("Number: %g\n", value);

            continue;
        }
        if (isalpha((unsigned char)*p))
        {
            // printf("Letter:   %c\n", *p);
            tokens[*count].type = TOK_NAME;
            tokens[*count].name = *p;
            (*count)++;

            p++;
            continue;
        }

        // printf("Operator: %c\n", *p);
        if (*p == '+')
        {
            tokens[*count].type = TOK_PLUS;
            tokens[*count].name = *p;
        }
        else if (*p == '-')
        {
            tokens[*count].type = TOK_MINUS;
            tokens[*count].name = *p;
        }
        else if (*p == '*')
        {
            tokens[*count].type = TOK_STAR;
            tokens[*count].name = *p;
        }
        else if (*p == '/')
        {
            tokens[*count].type = TOK_SLASH;
            tokens[*count].name = *p;
        }
        else if (*p == '(')
        {
            tokens[*count].type = TOK_LPAREN;
            tokens[*count].name = *p;
        }
        else if (*p == ')')
        {
            tokens[*count].type = TOK_RPAREN;
            tokens[*count].name = *p;
        }
        (*count) += 1;
        p++;
    }
}

int main()
{
    Token tokens[257];
    size_t count = 0;
    Node *Tree = NULL;
    char *input = NULL;
    size_t bufferSize = 0;
    printf("Claculater\n eg input( > 2 +3 *4) >> ");
    ssize_t charatersRead = getline(&input, &bufferSize, stdin);
    if (charatersRead != -1)
    {
        input[strcspn(input, "\n")];
        printf("Your input > %s", input);
        tokenizer(tokens, &count, input);
    }
    // Loop thou the tokens
    Tree = parse_expression(tokens, &count);
    // update the  last value in the array Token
    double total = dfscalculate(Tree);
    printf("Total:> %.2lf\n", total);
    free(input);

    return 0;
}