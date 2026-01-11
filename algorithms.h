
#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#define ALPHABET_SIZE 256


typedef int (*search_function)(char *texte, int n, char *motif, int m);

/**
 * Structure représentant un algorithme de recherche
 */
typedef struct {
    char *name;              
    search_function func;    
    char *description;       
} algorithm_t;


int naif_basic(char *texte, int n, char *motif, int m);

int naif_fast_loop(char *texte, int n, char *motif, int m);

int naif_fast_sentinel(char *texte, int n, char *motif, int m);

int naif_strncmp(char *texte, int n, char *motif, int m);

int naif_strncmp_fast(char *texte, int n, char *motif, int m);

int naif_strncmp_fast_sentinel(char *texte, int n, char *motif, int m);

int morris_pratt(char *texte, int n, char *motif, int m);

int knuth_morris_pratt(char *texte, int n, char *motif, int m);

int boyer_moore(char *texte, int n, char *motif, int m);

int horspool(char *texte, int n, char *motif, int m);

int quick_search(char *texte, int n, char *motif, int m);

void compute_mp_next(char *motif, int m, int *next);

void compute_kmp_next(char *motif, int m, int *next);

void compute_bad_char(char *motif, int m, int *bad_char);

const algorithm_t* get_all_algorithms(int *count);

#endif 