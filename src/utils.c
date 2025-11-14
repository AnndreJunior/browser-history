#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

void clean()
{
#if defined(__WIN32) || defined(__WIN64)
    system("cls");
#else
    system("clear");
#endif
}

void next()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    printf("Pressione ENTER para continuar...");
    getchar();
}