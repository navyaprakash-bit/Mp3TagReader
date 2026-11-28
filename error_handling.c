#include <stdio.h>
#include <string.h>
#include "error_handling.h"

void display_error(const char *message)
{
    printf("ERROR: %s\n", message);
}

int check_id3_tag_presence(const char *filename)
{
    FILE *fp;
    char tag[4];

    fp = fopen(filename, "rb");

    if (fp == NULL)
    {
        perror("fopen");
        return 0;
    }

    if (fread(tag, 1, 3, fp) != 3)
    {
        fclose(fp);
        return 0;
    }

    tag[3] = '\0';

    fclose(fp);

    if (strcmp(tag, "ID3") == 0)
    {
        return 1;
    }

    return 0;
}
