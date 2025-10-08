# ppmviewer - Application de Traitement d'Images PPM

## Objectif

Réalisation d'une application en C pour lire, manipuler et enregistrer des images au format **PPM (P3 - ASCII)** via une interface en ligne de commande interactive (`ppmviewer >`).

| Langage | C (C11) |
| :--- | :--- |

---

## 1. Compilation et Exécution

Le projet est structuré en modules (`ppm_io.c`, `ppm_operations.c`, `main.c`) et utilise un `Makefile` pour la compilation.

### Compilation

Pour compiler l'exécutable `ppmviewer`, placez-vous dans le répertoire `src/` et utilisez la commande `make` :

```bash
cd src/
make
```

### Exécution
pour lancer l'application, exécutez la commande suivante dans le répertoire `src/` :

```bash
./ppmviewer
```

## 2. Commandes Supportées
L'application affiche l'invite ppmviewer >. Toutes les commandes de traitement nécessitent un fichier d'entrée (infile.ppm) et génèrent un fichier de sortie (outfile.ppm).


### Commandes Disponibles (utiliser `ppmviewer > help` pour afficher ces commandes) :
-size : Affiche les dimensions de l'image.
```bash 
ppmviewer > size infile.ppm
```
-dom : Applique une transformation de dominance de couleur (rouge, vert, bleu).
```bash
ppmviewer > dom <R|G|B> <val> <infile.ppm> <outfile.ppm>  
```
-gris : Convertit l'image en niveaux de gris.
```bash
ppmviewer > gris infile.ppm outfile.ppm
```
-neg : Applique un effet négatif à l'image.
```bash
ppmviewer > neg infile.ppm outfile.ppm
```
-cut : Recuperer une partie de l'image selon les coordonnées spécifiées.
```bash
ppmviewer > cut <infile.ppm> <l1> <l2> <c1> <c2> <outfile.ppm>
```
-fil : Applique un filtre median de flou à l'image.
```bash
ppmviewer > fil infile.ppm outfile.ppm
```