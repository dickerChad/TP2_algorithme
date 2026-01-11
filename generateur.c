#include <stdio.h>
#include <stdlib.h>
#include "generateur.h"

#define MAX_ALPHABET_SIZE 256

/**
 * Construit un alphabet de taille donnée
 */
int build_alphabet(char *alphabet, int size) {
    if (alphabet == NULL || size <= 0) {
        return 0;
    }
    
    int idx = 0;
    
    /* Lettres minuscules (a-z) */
    for (char c = 'a'; c <= 'z' && idx < size; c++, idx++) {
        alphabet[idx] = c;
    }
    
    /* Lettres majuscules (A-Z) */
    for (char c = 'A'; c <= 'Z' && idx < size; c++, idx++) {
        alphabet[idx] = c;
    }
    
    /* Chiffres (0-9) */
    for (char c = '0'; c <= '9' && idx < size; c++, idx++) {
        alphabet[idx] = c;
    }
    
    /* Caractères spéciaux */
    const char *special = "!@#$%^&*()-_=+[]{}|;:,.<>?/~`";
    for (int i = 0; special[i] != '\0' && idx < size; i++, idx++) {
        alphabet[idx] = special[i];
    }
    
    return idx;
}

/**
 * Génère un fichier texte avec des caractères aléatoires
 */
int generate_text(const char *filename, int length, int alphabet_size) {
    if (filename == NULL || length <= 0 || alphabet_size <= 0) {
        fprintf(stderr, "Erreur: Paramètres invalides\n");
        return -1;
    }
    
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Erreur: Impossible de créer %s\n", filename);
        return -1;
    }
    
    /* Construire l'alphabet */
    char alphabet[MAX_ALPHABET_SIZE];
    int actual_size = build_alphabet(alphabet, alphabet_size);
    
    printf("Génération de %s (longueur=%d, alphabet=%d)\n", 
           filename, length, actual_size);
    
    /* Générer le texte */
    for (int i = 0; i < length; i++) {
        int random_idx = rand() % actual_size;
        fputc(alphabet[random_idx], file);
    }
    
    fclose(file);
    
    return 0;
}

/**
 * Génère un fichier de mots aléatoires
 */
int generate_words(const char *filename, int num_words, int word_length, int alphabet_size) {
    if (filename == NULL || num_words <= 0 || word_length <= 0 || alphabet_size <= 0) {
        fprintf(stderr, "Erreur: Paramètres invalides\n");
        return -1;
    }
    
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Erreur: Impossible de créer %s\n", filename);
        return -1;
    }
    
    /* Construire l'alphabet */
    char alphabet[MAX_ALPHABET_SIZE];
    int actual_size = build_alphabet(alphabet, alphabet_size);
    
    /* Générer les mots */
    for (int i = 0; i < num_words; i++) {
        for (int j = 0; j < word_length; j++) {
            int random_idx = rand() % actual_size;
            fputc(alphabet[random_idx], file);
        }
        fputc('\n', file);
    }
    
    fclose(file);
    
    return 0;
}