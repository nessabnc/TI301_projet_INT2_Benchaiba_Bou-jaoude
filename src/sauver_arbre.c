// Created by flasque on 14/10/2026.
#include "sauver_arbre.h"
#include <stdio.h>
#include "queue.h"

void saveTree(t_arbre a, char *nom_fichier)
{
    FILE *f = fopen(nom_fichier, "wt");
    if (f == NULL) {
        perror("Impossible de creer le fichier");
        return;
    }

    if (a.pied != NULL) {
        fprintf(f, "%.2f %.2f\n", a.pied->x, a.pied->y);
        t_queue branches = createEmptyQueue();
        enqueue(&branches, a.pied);

        while (!isEmptyQueue(branches)) {
            t_rameau *parent = dequeue(&branches);
            for (int i = 0; i < parent->nb_fils; i++) {
                t_rameau *child = parent->p_fils[i];
                fprintf(f, "%d %d %d %.2f %.2f %d %d\n",
                        child->num, child->saison, parent->num, child->dir,
                        child->longueur, child->gen, (int)child->etat);
                enqueue(&branches, child);
            }
        }
    }
    fclose(f);
}
