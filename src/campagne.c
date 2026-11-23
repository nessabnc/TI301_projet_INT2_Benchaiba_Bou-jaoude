#include <stdio.h>
#include <time.h>
#include <string.h>
#include "campagne.h"
#include "foret.h"

t_campagne createCampaign(void)
{
    t_campagne c = {50, 3, 120, 0.25, 1, 1, 0, "output/campagne"};
    return c;
}

int runCampaign(t_campagne c)
{
    char treesName[LONGUEUR_NOM + 32];
    char forestsName[LONGUEUR_NOM + 32];
    snprintf(treesName, sizeof(treesName), "%s_arbres.csv", c.sortie);
    snprintf(forestsName, sizeof(forestsName), "%s_forets.csv", c.sortie);

    FILE *trees = fopen(treesName, "w");
    FILE *forests = fopen(forestsName, "w");
    if (trees == NULL || forests == NULL) {
        if (trees != NULL) fclose(trees);
        if (forests != NULL) fclose(forests);
        perror("Impossible de creer les fichiers");
        return 0;
    }

    fprintf(trees, "# K=%d E=%d A=%.3f S=%d R=%d graine=%d identique=%d HMAX=%d P_max=%d\n",
            c.K, c.E, c.A, c.S, c.R, c.graine, c.identique, HMAX_CAMPAGNE, P_MAX_CAMPAGNE);
    fprintf(trees, "foret;arbre;rameaux;hauteur;cime;extension;tronque\n");
    fprintf(forests, "# K=%d E=%d A=%.3f S=%d R=%d graine=%d identique=%d HMAX=%d P_max=%d\n",
            c.K, c.E, c.A, c.S, c.R, c.graine, c.identique, HMAX_CAMPAGNE, P_MAX_CAMPAGNE);
    fprintf(forests, "foret;rameaux;cime_moy;extension_moy\n");

    clock_t start = clock();
    for (int r = 0; r < c.R; r++) {
        t_foret f = createForest(c.K, c.E, HMAX_CAMPAGNE, c.A, P_MAX_CAMPAGNE);
        plantForest(&f, c.graine + r, c.identique);
        simulateForest(&f, c.S);

        long branches = 0;
        double meanTop = 0;
        double meanExtent = 0;
        for (int k = 0; k < c.K; k++) {
            t_arbre_foret *a = &f.arbres[k];
            double extent = a->xmax - a->xmin;
            branches += a->step.arbre.nb_rameaux;
            meanTop += a->cime;
            meanExtent += extent;
            fprintf(trees, "%d;%d;%d;%d;%.3f;%.3f;%d\n", r, k, a->step.arbre.nb_rameaux,
                    a->hauteur, a->cime, extent, a->tronque);
        }
        fprintf(forests, "%d;%ld;%.4f;%.4f\n", r, branches, meanTop / c.K, meanExtent / c.K);
        printf("foret %d : %ld rameaux\n", r, branches);
        freeForest(&f);
    }
    printf("temps de calcul : %.3f secondes\n", (double)(clock() - start) / CLOCKS_PER_SEC);
    fclose(trees); fclose(forests);
    return 1;
}
