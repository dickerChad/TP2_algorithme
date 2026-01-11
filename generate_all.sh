#!/bin/bash

make
./text_generateur
./mot_generateur
make run-benchmark
echo "Génération terminée."