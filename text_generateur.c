#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "generateur.h"

int main(void) {
    /* Initialiser le générateur aléatoire */
    srand(time(NULL));
    
    printf(" génération des fichiers texte\n");
    
    /* Paramètres */
    int length = 500000;
    int alphabets[] = {2, 4, 20, 70};
    int num_alphabets = 4;
    
    /* Générer chaque fichier */
    for (int i = 0; i < num_alphabets; i++) {
        char filename[256];
        sprintf(filename, "texte_%d_alpha%d.txt", length, alphabets[i]);
        
        if (generate_text(filename, length, alphabets[i]) != 0) {
            fprintf(stderr, "Erreur lors de la génération de %s\n", filename);
            return 1;
        }
    }
    
    printf("\n Tous les fichiers texte ont été générés \n");
    
    return 0;
}