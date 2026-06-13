#include "../include/error.h"

void print_error(const char *context, const char *message)
{
    if (!context || !message) return;
    fprintf(stderr, "\n\t______________________________________\n");
    fprintf(stderr, "\tERROR [%s]\n", context);
    fprintf(stderr, "\t%s\n", message);
    fprintf(stderr, "\t______________________________________\n\n");
}

void print_info(const char *context, const char *message)
{
    if (!context || !message) return;
    printf("\n\t______________________________________\n");
    printf("\t[%s]\n", context);
    printf("\t%s\n", message);
    printf("\t______________________________________\n\n");
}

void print_separator(void)
{
    printf("\t- - - - - - -\n\n");
}
