#include "tree.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum
{
    TOK_NUMBER,
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_NAME,
    TOK_EQUALS
} TokenType;

double dfscalculate(Node *tree)
{
    if (!tree || !tree->val)
        return 0.0;

    if (!tree->left && !tree->right)
        return tree->val->value;

    double leftVal = tree->left ? dfscalculate(tree->left) : 0.0;
    double rightVal = tree->right ? dfscalculate(tree->right) : 0.0;

    switch (tree->val->type)
    {
    case TOK_PLUS:
        return leftVal + rightVal;
    case TOK_MINUS:
        return leftVal - rightVal;
    case TOK_STAR:
        return leftVal * rightVal;
    case TOK_SLASH:
        return (rightVal != 0.0) ? (leftVal / rightVal) : 0.0;
    default:
        return tree->val->value;
    }
}

static Node *parse_factor(Token *token)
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
static Node *parse_term(Token *token, Token *leftToken, Token *rightToken)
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
    if (!tokens || !count || *count == 0)
        return NULL;

    Node *stack[256];
    size_t sp = 0;

    for (size_t i = 0; i < *count; i++)
    {
        if (tokens[i].type == TOK_NUMBER || tokens[i].type == TOK_NAME)
        {
            Node *leaf = parse_factor(&tokens[i]);
            if (leaf && sp < 256)
                stack[sp++] = leaf;
        }
        else
        {
            Node *right = (sp > 0) ? stack[--sp] : NULL;
            Node *left = (sp > 0) ? stack[--sp] : NULL;

            Node *op = parse_term(&tokens[i], NULL, NULL);
            if (!op)
                return NULL;

            op->left = left;
            op->right = right;

            if (sp < 256)
                stack[sp++] = op;
        }
    }

    return (sp > 0) ? stack[sp - 1] : NULL;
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

void parseTokensBODMAS(Token *tokens, size_t *size)
{
    if (!tokens || !size || *size == 0)
        return;

    Token stack[256];
    Token out[256];
    size_t sp = 0;
    size_t oi = 0;

    for (size_t i = 0; i < *size; i++)
    {
        Token t = tokens[i];

        if (t.type == TOK_NUMBER || t.type == TOK_NAME)
        {
            if (oi < 256)
                out[oi++] = t;
        }
        else if (t.type == TOK_LPAREN)
        {
            if (sp < 256)
                stack[sp++] = t;
        }
        else if (t.type == TOK_RPAREN)
        {
            while (sp > 0 && stack[sp - 1].type != TOK_LPAREN)
            {
                if (oi < 256)
                    out[oi++] = stack[--sp];
                else
                    sp--;
            }
            if (sp > 0)
                sp--;
        }
        else if (t.type == TOK_PLUS || t.type == TOK_MINUS ||
                 t.type == TOK_STAR || t.type == TOK_SLASH ||
                 t.type == TOK_EQUALS)
        {
            int p = (t.type == TOK_STAR || t.type == TOK_SLASH) ? 3 : (t.type == TOK_PLUS || t.type == TOK_MINUS) ? 2
                                                                                                                  : 1;

            while (sp > 0 && stack[sp - 1].type != TOK_LPAREN)
            {
                int top_p = (stack[sp - 1].type == TOK_STAR || stack[sp - 1].type == TOK_SLASH) ? 3 : (stack[sp - 1].type == TOK_PLUS || stack[sp - 1].type == TOK_MINUS) ? 2
                                                                                                                                                                          : 1;

                if (top_p > p || (top_p == p && t.type != TOK_EQUALS))
                {
                    if (oi < 256)
                        out[oi++] = stack[--sp];
                    else
                        sp--;
                }
                else
                {
                    break;
                }
            }
            if (sp < 256)
                stack[sp++] = t;
        }
    }

    while (sp > 0)
    {
        if (oi < 256)
            out[oi++] = stack[--sp];
        else
            sp--;
    }

    for (size_t i = 0; i < oi; i++)
        tokens[i] = out[i];

    *size = oi;
}

void freeTree(Node *tree)
{

    if (!tree)
        return;
    freeTree(tree->left);
    freeTree(tree->right);
    free(tree);
    tree = NULL;
}
