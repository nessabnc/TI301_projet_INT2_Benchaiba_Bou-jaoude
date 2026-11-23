// Created by flasque on 12/10/2026.
#include <stdio.h>
#include <stdlib.h>

#include "croissance.h"
#include "queue.h"

float clampDirection(float dir)
{
    if (dir < -80.0f) return -80.0f;
    if (dir > 80.0f) return 80.0f;
    return dir;
}

int canGrow(float probabilite)
{
    return randomReal() < probabilite / 100.0;
}

int howManyBranches(float p1, float p2)
{
    double u = randomReal();
    if (u < p1 / 100.0) return 1;
    if (u < (p1 + p2) / 100.0) return 2;
    return 3;
}

void growBud(t_arbre *a, t_rameau *b, int n, int saison)
{
    if (a == NULL || b == NULL || n < 1 || n > NB_FILS_MAX) {
        printf("Parametres invalides pour growBud\n");
        return;
    }
    b->p_fils = malloc((size_t)n * sizeof(*b->p_fils));
    if (b->p_fils == NULL) {
        printf("Memoire insuffisante dans growBud\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        float dir;
        if (i == 0) {
            dir = b->dir + (float)randomBetween(-10.0, 10.0);
        } else {
            int side = randomInt(2);
            float angle = (float)randomBetween(30.0, 60.0);
            dir = b->dir + (side == 0 ? -angle : angle);
        }
        dir = clampDirection(dir);
        float longueur = (float)randomBetween(0.7, 1.3);
        b->p_fils[i] = growBranch(a, b, saison, dir, longueur);
    }
    b->nb_fils = (unsigned char)n;
}

void growTree(t_arbre *a, int nbSaisons)
{
    if (a == NULL || a->pied == NULL) {
        printf("Arbre invalide dans growTree\n");
        return;
    }
    t_queue current = createEmptyQueue();
    enqueue(&current, a->pied);

    for (int saison = 1; saison <= nbSaisons; saison++) {
        t_queue next = createEmptyQueue();
        while (!isEmptyQueue(current)) {
            t_rameau *bud = dequeue(&current);
            if (canGrow(95.0f)) {
                int n = howManyBranches(70.0f, 25.0f);
                growBud(a, bud, n, saison);
                for (int i = 0; i < bud->nb_fils; i++) {
                    enqueue(&next, bud->p_fils[i]);
                }
            } else {
                enqueue(&next, bud);
            }
        }
        current = next;
    }

    while (!isEmptyQueue(current)) dequeue(&current);
}
