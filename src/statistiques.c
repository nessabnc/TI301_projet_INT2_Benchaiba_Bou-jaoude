#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "statistiques.h"

double *readColumn(const char *fileName, const char *column, int *p_n)
{
    FILE *f = fopen(fileName, "r");
    if (f == NULL) { perror(fileName); *p_n = 0; return NULL; }
    char line[4096], header[4096];
    *p_n = 0;
    while (fgets(line, sizeof(line), f) != NULL && line[0] == '#') { }
    if (feof(f)) { fclose(f); return NULL; }
    strcpy(header, line);
    int index = 0, found = 0;
    char *token = strtok(header, ";\r\n");
    while (token != NULL) {
        if (strcmp(token, column) == 0) found = 1;
        if (!found) index++;
        token = strtok(NULL, ";\r\n");
    }
    if (!found) { fprintf(stderr, "Colonne absente : %s\n", column); fclose(f); return NULL; }
    int capacity = 128;
    double *values = malloc((size_t)capacity * sizeof(*values));
    if (values == NULL) { fclose(f); return NULL; }
    while (fgets(line, sizeof(line), f) != NULL) {
        token = strtok(line, ";\r\n");
        for (int i = 0; i < index && token != NULL; i++) token = strtok(NULL, ";\r\n");
        if (token == NULL) continue;
        if (*p_n == capacity) {
            capacity *= 2;
            double *larger = realloc(values, (size_t)capacity * sizeof(*values));
            if (larger == NULL) { free(values); fclose(f); return NULL; }
            values = larger;
        }
        values[(*p_n)++] = atof(token);
    }
    fclose(f);
    return values;
}

static int compareDouble(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

void sortValues(double v[], int n) { qsort(v, (size_t)n, sizeof(*v), compareDouble); }
double computeMean(double v[], int n) { double s = 0; for (int i=0;i<n;i++) s += v[i]; return n ? s/n : 0; }
double computeStdDev(double v[], int n) { double m=computeMean(v,n), s=0; for(int i=0;i<n;i++) s+=(v[i]-m)*(v[i]-m); return n ? sqrt(s/n) : 0; }
double computeSkewness(double v[], int n) { double m=computeMean(v,n), sd=computeStdDev(v,n), s=0; if(sd==0) return 0; for(int i=0;i<n;i++) s+=pow(v[i]-m,3); return s/n/pow(sd,3); }
double computeMedian(double v[], int n) { if(!n) return 0; return n%2 ? v[n/2] : (v[n/2-1]+v[n/2])/2; }
double computeQuartile(double v[], int n, int q) { if(!n) return 0; int rank=(q*n+3)/4; if(rank<1) rank=1; return v[rank-1]; }

void displaySummary(double v[], int n)
{
    if (n == 0) { printf("aucune valeur\n"); return; }
    double *sorted = malloc((size_t)n * sizeof(*sorted));
    if (sorted == NULL) return;
    memcpy(sorted, v, (size_t)n * sizeof(*sorted)); sortValues(sorted, n);
    printf("nombre de valeurs : %d\n", n);
    printf("moyenne           : %.4f\n", computeMean(v,n));
    printf("ecart-type        : %.4f\n", computeStdDev(v,n));
    printf("minimum           : %.4f\n", sorted[0]);
    printf("maximum           : %.4f\n", sorted[n-1]);
    printf("mediane           : %.4f\n", computeMedian(sorted,n));
    printf("quartiles         : %.4f et %.4f\n", computeQuartile(sorted,n,1), computeQuartile(sorted,n,3));
    printf("asymetrie         : %.4f\n", computeSkewness(v,n));
    free(sorted);
}

int *computeHistogram(double v[], int n, int bins, double *p_min, double *p_largeur)
{
    if (n <= 0 || bins <= 0) return NULL;
    double min=v[0], max=v[0];
    for(int i=1;i<n;i++) { if(v[i]<min) min=v[i]; if(v[i]>max) max=v[i]; }
    *p_min=min; *p_largeur=(max-min)/bins;
    int *counts=calloc((size_t)bins,sizeof(*counts));
    if(counts==NULL) return NULL;
    for(int i=0;i<n;i++) {
        int b = *p_largeur == 0 ? 0 : (int)((v[i]-min)/ *p_largeur);
        if(b>=bins) b=bins-1;
        if(b<0) b=0;
        counts[b]++;
    }
    return counts;
}

void displayHistogram(int counts[], int bins, double min, double width)
{
    int maxCount=0; for(int i=0;i<bins;i++) if(counts[i]>maxCount) maxCount=counts[i];
    for(int i=0;i<bins;i++) {
        double lo=min+i*width, hi=min+(i+1)*width;
        int stars=maxCount ? (int)floor((double)counts[i]*50/maxCount+0.5) : 0;
        printf("[%9.3f ; %9.3f%c %6d ",lo,hi,i==bins-1?']':'[',counts[i]);
        for(int j=0;j<stars;j++) putchar('#');
        putchar('\n');
    }
}

void histoToSVG(int counts[], int bins, double min, double width, const char *title, const char *fileName)
{
    FILE *f=fopen(fileName,"w"); if(f==NULL) { perror(fileName); return; }
    int maxCount=1; for(int i=0;i<bins;i++) if(counts[i]>maxCount) maxCount=counts[i];
    int barWidth=700/bins; if(barWidth<1) barWidth=1;
    fprintf(f,"<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"800\" height=\"500\"><rect width=\"100%%\" height=\"100%%\" fill=\"white\"/><text x=\"400\" y=\"30\" text-anchor=\"middle\" font-family=\"sans-serif\" font-size=\"18\">%s</text><line x1=\"50\" y1=\"430\" x2=\"760\" y2=\"430\" stroke=\"black\"/>\n",title);
    for(int i=0;i<bins;i++) {
        int h=(int)(350.0*counts[i]/maxCount), x=50+i*barWidth;
        fprintf(f,"<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"steelblue\"/><text x=\"%d\" y=\"450\" font-size=\"10\">%.2f</text>\n",x,430-h,barWidth-2,h,x,min+i*width);
    }
    fputs("</svg>\n",f); fclose(f);
}
