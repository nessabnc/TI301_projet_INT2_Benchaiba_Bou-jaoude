#include <stdio.h>
#include <stdlib.h>
#include "statistiques.h"

int main(void)
{
    const char *files[3]={"data/test_analyse.csv","data/test_asymetrie.csv","data/test_histo.csv"};
    const char *columns[3]={"valeur","valeur","note"};
    int bins[3]={5,5,10};
    for(int i=0;i<3;i++) {
        int n=0; double min,width;
        double *v=readColumn(files[i],columns[i],&n);
        if(v==NULL) continue;
        printf("--- %s, colonne %s, %d classes\n",files[i],columns[i],bins[i]);
        displaySummary(v,n);
        int *counts=computeHistogram(v,n,bins[i],&min,&width);
        if(counts!=NULL) {
            displayHistogram(counts,bins[i],min,width);
            char svg[128]; snprintf(svg,sizeof(svg),"output/test_%d.svg",i);
            histoToSVG(counts,bins[i],min,width,columns[i],svg);
            free(counts);
        }
        free(v);
    }
    return 0;
}
