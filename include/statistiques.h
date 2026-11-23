#ifndef FORET_STATISTIQUES_H
#define FORET_STATISTIQUES_H

double *readColumn(const char *nom_fichier, const char *colonne, int *p_n);
void sortValues(double v[], int n);
double computeMean(double v[], int n);
double computeStdDev(double v[], int n);
double computeSkewness(double v[], int n);
double computeMedian(double trie[], int n);
double computeQuartile(double trie[], int n, int q);
void displaySummary(double v[], int n);
int *computeHistogram(double v[], int n, int nb_classes, double *p_min, double *p_largeur);
void displayHistogram(int effectifs[], int nb_classes, double min, double largeur);
void histoToSVG(int effectifs[], int nb_classes, double min, double largeur, const char *titre, const char *nom_fichier);

#endif
