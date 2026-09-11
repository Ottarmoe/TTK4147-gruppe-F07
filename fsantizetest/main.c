#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    printf("Before malloc\n");

    int *p = malloc(10 * sizeof(int));

    printf("After malloc: %p\n", (void *)p);

    free(p);
    return 0;
}