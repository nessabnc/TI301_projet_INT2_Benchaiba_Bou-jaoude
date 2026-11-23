#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "campagne.h"

int main(int argc, char *argv[])
{
    t_campagne c = createCampaign();

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--identique") == 0) {
            c.identique = 1;
            continue;
        }
        if (i + 1 >= argc) {
            fprintf(stderr, "Valeur manquante pour %s\n", argv[i]);
            return 1;
        }

        const char *name = argv[i];
        const char *value = argv[i + 1];
        i++;
        if (strcmp(name, "--K") == 0) c.K = atoi(value);
        else if (strcmp(name, "--E") == 0) c.E = atoi(value);
        else if (strcmp(name, "--A") == 0) c.A = atof(value);
        else if (strcmp(name, "--S") == 0) c.S = atoi(value);
        else if (strcmp(name, "--R") == 0) c.R = atoi(value);
        else if (strcmp(name, "--graine") == 0) c.graine = atoi(value);
        else if (strcmp(name, "--sortie") == 0) {
            if (strlen(value) >= sizeof(c.sortie)) {
                fprintf(stderr, "Nom de sortie trop long\n");
                return 1;
            }
            strcpy(c.sortie, value);
        } else {
            fprintf(stderr, "Parametre inconnu : %s\n", name);
            return 1;
        }
    }

    if (c.K <= 0 || c.E <= 0 || c.S < 0 || c.R <= 0 || c.A < 0 || c.A > 1) {
        fprintf(stderr, "Parametres invalides\n");
        return 1;
    }
    if (!runCampaign(c)) return 1;Bellakiri010706
    return 0;
}
