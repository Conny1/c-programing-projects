#ifndef TREE_H
#define TREE_H

#include <stddef.h>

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

double dfscalculate(Node *tree);

Node *parse_expression(Token *tokens, size_t *count);

void tokenizer(Token *tokens, size_t *count, char *input);

void parseTokensBODMAS(Token *tokens, size_t *size);

void freeTree(Node *tree);

#endif