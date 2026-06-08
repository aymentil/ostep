#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char const *argv[])
{
    if (argc >= 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0))
    {
        printf(
            "wgrep - search for a pattern in files or stdin\n\n"
            "USAGE:\n"
            "  ./wgrep pattern [file...]\n\n"
            "EXAMPLES:\n"
            "  ./wgrep TODO *.c             find TODO in all C files\n"
            "  ./wgrep 'int main' wgrep.c   find exact phrase in a file\n"
            "  cat file.txt | ./wgrep foo   search stdin for 'foo'\n"
            "  ./wgrep error *.log          find errors across log files\n"
        );
        return EXIT_SUCCESS;
    }

    if (argc < 2)
    {
        printf("Usage: ./wgrep search_term [file...]\n");
        printf("Try './wgrep --help' for examples.\n");
        return EXIT_FAILURE;
    }

    const char *search_pattern = argv[1];

    if (argc == 2)
    {
        char buffer[4096];
        while (fgets(buffer, sizeof(buffer), stdin) != NULL)
        {
            if (strstr(buffer, search_pattern) != NULL)
                printf("%s", buffer);
        }
        return EXIT_SUCCESS;
    }

    for (int i = 2; i < argc; i++)
    {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL)
        {
            perror(argv[i]);
            continue;
        }

        char buffer[4096];
        while (fgets(buffer, sizeof(buffer), fp) != NULL)
        {
            if (strstr(buffer, search_pattern) != NULL)
                printf("%s", buffer);
        }

        fclose(fp);
    }

    return EXIT_SUCCESS;
}
