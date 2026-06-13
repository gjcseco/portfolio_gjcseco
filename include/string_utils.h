#ifndef STRING_UTILS_H
#define STRING_UTILS_H

void build_full_name(int argc, char **argv, char *buffer, int buffer_size);
void split_two_words(const char *input, char *word1, char *word2, int max_len);
int parse_integer_arg(const char *arg);
int is_valid_integer(const char *str);

#endif /* STRING_UTILS_H */
