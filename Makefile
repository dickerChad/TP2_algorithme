CC = gcc
CFLAGS = -Wall -Wextra -O3 -std=c99
LDFLAGS = -lm

# Fichiers objets
generateur_OBJ = generateur.o
ALGORITHMS_OBJ = algorithms.o

# Exécutables
all: text_generateur mot_generateur benchmark


generateur.o: generateur.c generateur.h
	$(CC) $(CFLAGS) -c generateur.c -o generateur.o

algorithms.o: algorithms.c algorithms.h
	$(CC) $(CFLAGS) -c algorithms.c -o algorithms.o


text_generateur: text_generateur.c generateur.o
	$(CC) $(CFLAGS) text_generateur.c generateur.o -o text_generateur $(LDFLAGS)

mot_generateur: mot_generateur.c generateur.o
	$(CC) $(CFLAGS) mot_generateur.c generateur.o -o mot_generateur $(LDFLAGS)


benchmark: benchmark.c algorithms.o
	$(CC) $(CFLAGS) benchmark.c algorithms.o -o benchmark $(LDFLAGS)


# Générer tous les fichiers de test
generate: text_generateur mot_generateur
	./mot_generateur
	./text_generateur

# Exécuter le benchmark complet
run-benchmark: benchmark
	./benchmark


# Nettoyage

clean: 
	rm -f *.o
	rm -f text_generateur mot_generateur benchmark
	rm -f texte_*.txt mots_*.txt
	rm -rf resultats





