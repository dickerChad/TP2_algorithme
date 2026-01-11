#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "algorithms.h"


/**
 * Algorithme naïf basique
 * Avec boucle interne, sans boucle rapide, sans sentinelle
 */
int naif_basic(char *texte, int n, char *motif, int m) {
    int count = 0;
    
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && texte[i + j] == motif[j]) {
            j++;
        }
        if (j == m) {
            count++;
        }
    }
    
    return count;
}

/**
 * Algorithme naïf avec boucle rapide
 */
int naif_fast_loop(char *texte, int n, char *motif, int m) {
    int count = 0;
    
    for (int i = 0; i <= n - m; i++) {
        if (texte[i] == motif[0]) {  
            int j = 1;
            while (j < m && texte[i + j] == motif[j]) {
                j++;
            }
            if (j == m) {
                count++;
            }
        }
    }
    
    return count;
}

/**
 * Algorithme naïf avec boucle rapide et sentinelle
 */
int naif_fast_sentinel(char *texte, int n, char *motif, int m) {
    int count = 0;
    char save = texte[n];
    texte[n] = motif[0];  
    
    int i = 0;
    while (i <= n - m) {
        while (texte[i] != motif[0]) {
            i++;
        }
        
        if (i <= n - m) {
            int j = 1;
            while (j < m && texte[i + j] == motif[j]) {
                j++;
            }
            if (j == m) {
                count++;
            }
            i++;
        }
    }
    
    texte[n] = save; 
    return count;
}

/**
 * Algorithme naïf avec strncmp
 * Sans boucle rapide, sans sentinelle
 */
int naif_strncmp(char *texte, int n, char *motif, int m) {
    int count = 0;
    
    for (int i = 0; i <= n - m; i++) {
        if (strncmp(texte + i, motif, m) == 0) {
            count++;
        }
    }
    
    return count;
}

/**
 * Algorithme naïf avec strncmp et boucle rapide
 */
int naif_strncmp_fast(char *texte, int n, char *motif, int m) {
    int count = 0;
    
    for (int i = 0; i <= n - m; i++) {
        if (texte[i] == motif[0] && strncmp(texte + i, motif, m) == 0) {
            count++;
        }
    }
    
    return count;
}

/**
 * Algorithme naïf avec strncmp, boucle rapide et sentinelle
 */
int naif_strncmp_fast_sentinel(char *texte, int n, char *motif, int m) {
    int count = 0;
    char save = texte[n];
    texte[n] = motif[0];
    
    int i = 0;
    while (i <= n - m) {
        while (texte[i] != motif[0]) {
            i++;
        }
        if (i <= n - m && strncmp(texte + i, motif, m) == 0) {
            count++;
        }
        i++;
    }
    
    texte[n] = save;
    return count;
}



/**
 * Calcule la fonction next pour Morris-Pratt
 */
void compute_mp_next(char *motif, int m, int *next) {
    int i = 0, j = -1;
    next[0] = -1;
    
    while (i < m) {
        while (j >= 0 && motif[i] != motif[j]) {
            j = next[j];
        }
        i++;
        j++;
        next[i] = j;
    }
}

/**
 * Algorithme de Morris-Pratt
 */
int morris_pratt(char *texte, int n, char *motif, int m) {
    int *next = (int*)malloc((m + 1) * sizeof(int));
    if (next == NULL) return 0;
    
    compute_mp_next(motif, m, next);
    
    int count = 0;
    int i = 0, j = 0;
    
    while (i <= n - m) {
        while (j < m && texte[i + j] == motif[j]) {
            j++;
        }
        if (j == m) {
            count++;
        }
        i += j - next[j];
        j = (next[j] > 0) ? next[j] : 0;
    }
    
    free(next);
    return count;
}



/**
 * Calcule la fonction next  pour KMP
 */
void compute_kmp_next(char *motif, int m, int *next) {
    int i = 0, j = -1;
    next[0] = -1;
    
    while (i < m) {
        while (j >= 0 && motif[i] != motif[j]) {
            j = next[j];
        }
        i++;
        j++;
        if (i < m && motif[i] == motif[j]) {
            next[i] = next[j];
        } else {
            next[i] = j;
        }
    }
}

/**
 * Algorithme de Knuth-Morris-Pratt
 */
int knuth_morris_pratt(char *texte, int n, char *motif, int m) {
    int *next = (int*)malloc((m + 1) * sizeof(int));
    if (next == NULL) return 0;
    
    compute_kmp_next(motif, m, next);
    
    int count = 0;
    int i = 0, j = 0;
    
    while (i <= n - m) {
        while (j < m && texte[i + j] == motif[j]) {
            j++;
        }
        if (j == m) {
            count++;
        }
        i += j - next[j];
        j = (next[j] > 0) ? next[j] : 0;
    }
    
    free(next);
    return count;
}



/**
 * Calcule la table des caractères
 */
void compute_bad_char(char *motif, int m, int *bad_char) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        bad_char[i] = m;
    }
    
    for (int i = 0; i < m - 1; i++) {
        bad_char[(unsigned char)motif[i]] = m - 1 - i;
    }
}

/**
 * Algorithme de Boyer-Moore
 */
int boyer_moore(char *texte, int n, char *motif, int m) {
    int bad_char[ALPHABET_SIZE];
    compute_bad_char(motif, m, bad_char);
    
    int count = 0;
    int i = 0;
    
    while (i <= n - m) {
        int j = m - 1;
        while (j >= 0 && motif[j] == texte[i + j]) {
            j--;
        }
        if (j < 0) {
            count++;
            i++;
        } else {
            int shift = bad_char[(unsigned char)texte[i + j]] - m + 1 + j;
            i += (shift > 1) ? shift : 1;
        }
    }
    
    return count;
}


/**
 * Algorithme de Horspool
 */
int horspool(char *texte, int n, char *motif, int m) {
    int bad_char[ALPHABET_SIZE];
    
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        bad_char[i] = m;
    }
    
    for (int i = 0; i < m - 1; i++) {
        bad_char[(unsigned char)motif[i]] = m - 1 - i;
    }
    
    int count = 0;
    int i = 0;
    
    while (i <= n - m) {
        int j = m - 1;
        
        while (j >= 0 && motif[j] == texte[i + j]) {
            j--;
        }
        
        if (j < 0) {
            count++;
        }
        
        /* Décalage basé sur le dernier caractère de la fenêtre */
        i += bad_char[(unsigned char)texte[i + m - 1]];
    }
    
    return count;
}



/**
 * Algorithme Quick Search
*/
int quick_search(char *texte, int n, char *motif, int m) {
    int bad_char[ALPHABET_SIZE];
    
    
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        bad_char[i] = m + 1;
    }
    
    for (int i = 0; i < m; i++) {
        bad_char[(unsigned char)motif[i]] = m - i;
    }
    
    int count = 0;
    int i = 0;
    
    while (i <= n - m) {
        int j = 0;
        
        while (j < m && motif[j] == texte[i + j]) {
            j++;
        }
        
        if (j == m) {
            count++;
        }
        
        /* Décalage basé sur le caractère après la fenêtre */
        if (i + m < n) {
            i += bad_char[(unsigned char)texte[i + m]];
        } else {
            break;
        }
    }
    
    return count;
}


/* Tableau des algorithmes disponibles */
static algorithm_t algorithms[] = {
    {"Naif_basic", naif_basic, "Naif basique"},
    {"Naif_fast_loop", naif_fast_loop, "Naif avec boucle rapide"},
    {"Naif_fast_sentinel", naif_fast_sentinel, "Naif avec boucle rapide et sentinelle"},
    {"Naif_strncmp", naif_strncmp, "Naif avec strncmp"},
    {"Naif_strncmp_fast", naif_strncmp_fast, "Naif avec strncmp et boucle rapide"},
    {"Naif_strncmp_sentinel", naif_strncmp_fast_sentinel, "Naif avec strncmp, boucle rapide et sentinelle"},
    {"Morris_Pratt", morris_pratt, "Morris-Pratt"},
    {"Knuth_Morris_Pratt", knuth_morris_pratt, "Knuth-Morris-Pratt (KMP)"},
    {"Boyer_Moore", boyer_moore, "Boyer-Moore"},
    {"Horspool", horspool, "Horspool"},
    {"Quick_Search", quick_search, "Quick Search"}
};

static const int NUM_ALGORITHMS = 11;

/**
 * Retourne tous les algorithmes disponibles
 */
const algorithm_t* get_all_algorithms(int *count) {
    *count = NUM_ALGORITHMS;
    return algorithms;
}

