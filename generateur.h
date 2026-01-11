#ifndef GENERATOR_H
#define GENERATOR_H


int generate_text(const char *filename, int length, int alphabet_size);

int generate_words(const char *filename, int num_words, int word_length, int alphabet_size);

int build_alphabet(char *alphabet, int size);

#endif 