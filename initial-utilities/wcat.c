#include <stdio.h>
#include <stdlib.h>

int main(int argc, char const *argv[])
{
    if (argc < 2)
    {
        char buffer[4096];
        while (fgets(buffer, sizeof(buffer), stdin) != NULL)
            printf("%s", buffer);
        return EXIT_SUCCESS;
    }

    for (int i = 1; i < argc; i++)
    {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL)
        {
            perror(argv[i]);
            continue;
        }

        char buffer[4096];
        while (fgets(buffer, sizeof(buffer), fp) != NULL)
            printf("%s", buffer);

        fclose(fp);
    }

    return EXIT_SUCCESS;
}
