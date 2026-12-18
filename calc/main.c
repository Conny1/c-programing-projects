#include "tree.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int main()
{
    Token tokens[257];
    size_t count = 0;
    Node *Tree = NULL;
    char *input = NULL;
    size_t bufferSize = 0;
    while (true)
    {
        printf("Expression(Press ctr + z to cancel > 2 +3 *4) >> ");
        ssize_t charatersRead = getline(&input, &bufferSize, stdin);
        if (charatersRead != -1)
        {
            input[strcspn(input, "\n")];
            printf("Your input > %s", input);
            tokenizer(tokens, &count, input);

            // printf("%ld %ld\n", charatersRead, count);
            // rearange the array for the reqired math arrangement
            parseTokensBODMAS(tokens, &count);
            printf("count = %zu\n", count);
            Tree = parse_expression(tokens, &count);
            // update the  last value in the array Token
            double total = dfscalculate(Tree);
            printf("Total:> %.2lf\n", total);
            freeTree(Tree);
            count = 0;
            // free(input);
        }
    }

    // free(Tree);

    return 0;
}