// Created by flasque on 14/10/2026.
#include <stdlib.h>
#include <stdio.h>

#include "croissance_step.h"
#include "croissance.h"

t_arbre_step createTreeStep(float x, float y, int seed)
{
    t_arbre_step result;
    result.arbre = createTree(x, y, seed);
    result.bourgeons = createEmptyQueue();
    enqueue(&result.bourgeons, result.arbre.pied);
    result.saison = 0;
    return result;
}

void growTreeStep(t_arbre_step *p_a)
{
    if (p_a == NULL) {
        printf("Arbre invalide dans growTreeStep\n");
        return;
    }
    p_a->saison++;
    t_queue next = createEmptyQueue();
    while (!isEmptyQueue(p_a->bourgeons)) {
        t_rameau *bud = dequeue(&p_a->bourgeons);
        if (canGrow(95.0f)) {
            int n = howManyBranches(70.0f, 25.0f);
            growBud(&p_a->arbre, bud, n, p_a->saison);
            for (int i = 0; i < bud->nb_fils; i++) enqueue(&next, bud->p_fils[i]);
        } else enqueue(&next, bud);
    }
    p_a->bourgeons = next;
}

void clearBuds(t_arbre_step *p_a)
{
    if (p_a == NULL) return;
    while (!isEmptyQueue(p_a->bourgeons)) dequeue(&p_a->bourgeons);
}
