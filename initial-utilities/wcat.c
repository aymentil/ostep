#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char const *argv[])
{
    if (argc >= 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0))
    {
        printf(
            "wcat - concatenate files and print to stdout\n\n"
            "USAGE:\n"
            "  ./wcat [file...]\n\n"
            "EXAMPLES:\n"
            "  ./wcat file.txt              cat a single file\n"
            "  ./wcat a.txt b.txt c.txt     concatenate multiple files\n"
            "  ./wcat *.c                   cat all C source files\n"
            "  echo hello | ./wcat          read from stdin\n"
            "  ./wcat file.txt -            cat file then stdin\n"
        );
        return EXIT_SUCCESS;
    }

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
