#include "../include/string_utils.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

void build_full_name(int argc, char **argv, char *buffer, int buffer_size)
{
    if (!buffer || buffer_size <= 0) return;

    buffer[0] = '\0';

    if (argc < 2) return;

    for (int i = 1; i < argc; i++) {
        if (argv[i] == NULL) continue;

        int current_len = strlen(buffer);
        int to_add_len = strlen(argv[i]);

        if (current_len + to_add_len + 2 > buffer_size) break;

        if (i > 1) strcat(buffer, " ");
        strcat(buffer, argv[i]);
    }
}

void split_two_words(const char *input, char *word1, char *word2, int max_len)
{
    if (!input || !word1 || !word2 || max_len <= 0) return;

    word1[0] = '\0';
    word2[0] = '\0';

    int word1_idx = 0;
    int word2_idx = 0;
    int found_space = 0;

    for (int i = 0; i < strlen(input) && i < max_len - 1; i++) {
        if (input[i] == ' ' && !found_space) {
            found_space = 1;
            word1[word1_idx] = '\0';
        } else if (!found_space) {
            word1[word1_idx++] = input[i];
        } else {
            word2[word2_idx++] = input[i];
        }
    }

    word1[word1_idx] = '\0';
    word2[word2_idx] = '\0';
}

int parse_integer_arg(const char *arg)
{
    if (!arg) return -1;
    return atoi(arg);
}

int is_valid_integer(const char *str)
{
    if (!str || strlen(str) == 0) return 0;

    int start = 0;
    if (str[0] == '-') start = 1;

    if (start == 1 && strlen(str) == 1) return 0;

    for (int i = start; i < strlen(str); i++) {
        if (!isdigit(str[i])) return 0;
    }

    return 1;
}
