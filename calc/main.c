#include <stdio.h>
#include <string.h>

int main()
{

    char *input = NULL;
    size_t bufferSize = 0;
    printf("Claculater\n eg input( > 2 +3 *4) >> ");
    ssize_t charatersRead = getline(&input, &bufferSize, stdin);
    if(charatersRead != -1){
        input[strcspn(input, "\n")];
        printf("Your input > %s",input);

    }
    free(input);

     return 0;
}