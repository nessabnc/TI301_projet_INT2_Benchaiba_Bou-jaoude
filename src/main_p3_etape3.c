#include <stdio.h>
#include <stdlib.h>
#include "statistiques.h"

int main(int argc, char *argv[])
{
    if (argc < 3) {
        printf("usage: %s fichier.csv colonne [classes] [fichier.svg]\n", argv[0]);
        return 0;
    }

    int bins = argc > 3 ? atoi(argv[3]) : 20;
    int n = 0;
    const char *svg = argc > 4 ? argv[4] : "output/histogramme.svg";
    if (bins <= 0) {
        fprintf(stderr, "Le nombre de classes doit être positif\n");
        return 1;
    }

    double *v = readColumn(argv[1], argv[2], &n);
    if (v == NULL) return 1;
    displaySummary(v,n);
    double min, width;
    int *counts = computeHistogram(v, n, bins, &min, &width);
    if (counts == NULL) {
        free(v);
        return 1;
    }

    printf("minimum %.4f, largeur d'une classe %.4f\n", min, width);
    displayHistogram(counts, bins, min, width);
    histoToSVG(counts, bins, min, width, argv[2], svg);
    printf("dessin : %s\n", svg);
    free(counts);
    free(v);
    return 0;
}
