# TP2 - Algorithmique du Texte
## Recherche exacte de motifs dans un texte

**Auteur** : SOULEYMAN SALEH MOUSSA

# accorder les droits d'execution au fichier de script
chmod u+x generate_all.sh

## Exécution du script pour generer et executer le benchmark
./generate_all.sh

## Compilation
make


## Génération des fichiers de test
make generate

Cela génère :
- 4 fichiers texte de 500 000 caractères
- 48 fichiers de mots (100 mots chacun)


## Exécution du benchmark
make run-benchmark

Les résultats sont sauvegardés dans `resultats/*.csv`


## Nettoyage
make clean

## Algorithmes implémentés

1- Naïf basique
2- Naïf avec boucle rapide
3- Naïf avec boucle rapide et sentinelle
4- Naïf avec strncmp
5- Naïf avec strncmp et boucle rapide
6- Naïf avec strncmp, boucle rapide et sentinelle
7- Morris-Pratt
8- Knuth-Morris-Pratt (KMP)
9- Boyer-Moore
10- Horspool
11- Quick Search

