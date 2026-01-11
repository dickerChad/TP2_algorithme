#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include "algorithms.h"

#define NUM_ALPHABETS 4
#define NUM_LENGTHS 12
#define TEXT_LENGTH 500000

static const int ALPHABETS[] = {2, 4, 20, 70};
static const int WORD_LENGTHS[] = {4, 5, 6, 7, 8, 9, 10, 15, 20, 30, 40, 50};

static char *my_strdup(const char *s) {
    size_t l = strlen(s) + 1;
    char *p = malloc(l);
    if (p) memcpy(p, s, l);
    return p;
}

char* read_text(const char *filename, int *size) {
    FILE *f = fopen(filename, "r");
    if (!f) return NULL;
    
    fseek(f, 0, SEEK_END);
    *size = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    char *content = malloc(*size + 2);
    if (!content) { fclose(f); return NULL; }

    size_t read_bytes = fread(content, 1, *size, f);
    content[read_bytes] = '\0';
    *size = (int)read_bytes;

    fclose(f);
    return content;
}

char** read_words(const char *filename, int *num, int *len) {
    FILE *f = fopen(filename, "r");
    if (!f) return NULL;
    
    char line[1000];
    *num = 0;
    while (fgets(line, 1000, f)) (*num)++;
    
    rewind(f);
    char **words = malloc(*num * sizeof(char*));
    
    int i = 0;
    while (fgets(line, 1000, f)) {
        int l = strlen(line);
        if (line[l-1] == '\n') line[l-1] = '\0';
        if (i == 0) *len = strlen(line);
        words[i++] = my_strdup(line);
    }
    fclose(f);
    return words;
}

int main(void) {
    
        mkdir("resultats", 0755);
    
    int num_algos;
    const algorithm_t *algos = get_all_algorithms(&num_algos);
    
    for (int a = 0; a < NUM_ALPHABETS; a++) {
        int alpha = ALPHABETS[a];
        printf("\nAlphabet %d\n", alpha);
        
        char fname[256];
        sprintf(fname, "texte_%d_alpha%d.txt", TEXT_LENGTH, alpha);
        int n = 0;
        char *texte = read_text(fname, &n);
        if (!texte) continue;
        
        sprintf(fname, "resultats/benchmark_alpha%d.csv", alpha);
        FILE *csv = fopen(fname, "w");
        fprintf(csv, "Algorithme,LongueurMot,Occurrences,TempsMS\n");
        
        for (int l = 0; l < NUM_LENGTHS; l++) {
            int wlen = WORD_LENGTHS[l];
            printf("Longueur %d\n", wlen);
            printf("\n");
            
            sprintf(fname, "mots_100_len%d_alpha%d.txt", wlen, alpha);
            
            int num_words, len;
            char **words = read_words(fname, &num_words, &len);
            if (!words) continue;
            
            for (int i = 0; i < num_algos; i++) {
                char *txt = malloc(n + 2);
                memcpy(txt, texte, n);
                txt[n] = '\0';
                
                clock_t start = clock();
                int occ = 0;
                for (int j = 0; j < num_words; j++) {
                    occ += algos[i].func(txt, n, words[j], len);
                }
                double temps = ((double)(clock() - start) / CLOCKS_PER_SEC) * 1000.0;
                
                printf("  %s: %d occ, %.2f ms\n", algos[i].name, occ, temps);
                printf("\n");
                fprintf(csv, "%s,%d,%d,%.6f\n", algos[i].name, wlen, occ, temps);
                free(txt);
            }
            
            for (int j = 0; j < num_words; j++) free(words[j]);
            free(words);
        }
        fclose(csv);
        free(texte);
    }
    
    printf("\nTermine\n");
    return 0;
}