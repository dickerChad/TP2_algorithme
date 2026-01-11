#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "generateur.h"

int main(void) {
    /* Initialiser le générateur aléatoire */
    srand(time(NULL));

    printf(" génération des fichiers de mots\n");
    
    /* Paramètres */
    int num_words = 100;
    int alphabets[] = {2, 4, 20, 70};
    int num_alphabets = 4;
    int lengths[] = {4, 5, 6, 7, 8, 9, 10, 15, 20, 30, 40, 50};
    int num_lengths = 12;
    
    int total = 0;
    
    /* Générer tous les fichiers */
    for (int i = 0; i < num_alphabets; i++) {
        printf("Alphabet %d:\n", alphabets[i]);
        
        for (int j = 0; j < num_lengths; j++) {
            char filename[256];
            sprintf(filename, "mots_%d_len%d_alpha%d.txt", 
                    num_words, lengths[j], alphabets[i]);
            
            if (generate_words(filename, num_words, lengths[j], alphabets[i]) != 0) {
                fprintf(stderr, "Erreur lors de la génération de %s\n", filename);
                return 1;
            }
            
            total++;
            printf(" %s\n", filename);
        }
        printf("\n");
    }
    
    printf(" Tous les fichiers de mots ont été générés\n");
    
    return 0;
}