/* foret.c : partie 2, étapes 4 à 6 — la forêt, ses grilles d'occupation et de lumière, sa pousse (code fourni, à compléter) */

#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "alea.h"
#include "croissance_lumiere.h"
#include "foret.h"

/* ---------------------------------------------------------------- code fourni */

int columnOf(t_foret *f, float x)
{
    // en C, -1 % 12 vaut -1 : on ramène le reste entre 0 et C - 1
    int c = (int) floorf(x) % f->C;

    if (c < 0)
    {
        c += f->C;
    }

    return c;
}

int rowOf(t_foret *f, float y)
{
    int r = (int) floorf(y);

    if (r >= f->HMAX)
    {
        r = f->HMAX - 1;
    }
    else if (r < 0)
    {
        r = 0;      // ne se produit pas (un fils est toujours plus haut que son parent) : simple précaution
    }

    return r;
}

/* ---------------------------------------------------------------- à compléter : vos fonctions, à partir d'ici */
t_foret createForest(int K, int E, int HMAX, double A, int P_max)
{
    t_foret f = {0};
    if (K <= 0 || E <= 0 || HMAX <= 0) {
        printf("Parametres invalides pour createForest\n");
        return f;
    }
    f.K = K; f.E = E; f.C = K * E; f.HMAX = HMAX;
    f.A = A; f.P_max = P_max; f.saison = 0;
    f.arbres = calloc((size_t)K, sizeof(*f.arbres));
    f.occupation = malloc((size_t)HMAX * sizeof(*f.occupation));
    f.lumiere = malloc((size_t)HMAX * sizeof(*f.lumiere));
    if (f.arbres == NULL || f.occupation == NULL || f.lumiere == NULL) {
        printf("Memoire insuffisante dans createForest\n");
        free(f.arbres);
        free(f.occupation);
        free(f.lumiere);
        return (t_foret){0};
    }
    for (int r = 0; r < HMAX; r++) {
        f.occupation[r] = calloc((size_t)f.C, sizeof(**f.occupation));
        f.lumiere[r] = calloc((size_t)f.C, sizeof(**f.lumiere));
        if (f.occupation[r] == NULL || f.lumiere[r] == NULL) {
            printf("Memoire insuffisante dans createForest\n");
            for (int i = 0; i <= r; i++) {
                free(f.occupation[i]);
                free(f.lumiere[i]);
            }
            free(f.arbres);
            free(f.occupation);
            free(f.lumiere);
            return (t_foret){0};
        }
    }
    return f;
}

void addToGrid(t_foret *f, t_rameau *r)
{
    f->occupation[rowOf(f, r->y)][columnOf(f, r->x)]++;
}

void addTreeToGrid(t_foret *f, t_rameau *r)
{
    if (r == NULL) return;
    addToGrid(f, r);
    for (int i = 0; i < r->nb_fils; i++) addTreeToGrid(f, r->p_fils[i]);
}

void computeLight(t_foret *f)
{
    for (int c = 0; c < f->C; c++) {
        double light = 1.0;
        for (int r = f->HMAX - 1; r >= 0; r--) {
            f->lumiere[r][c] = light;
            for (int i = 0; i < f->occupation[r][c]; i++) light *= 1.0 - f->A;
        }
    }
}

double getLight(t_foret *f, t_rameau *r)
{
    return f->lumiere[rowOf(f, r->y)][columnOf(f, r->x)];
}

void plantForest(t_foret *f, int seed, int identique)
{
    for (int i = 0; i < f->K; i++) {
        float x = (float)(i * f->E + f->E / 2.0);
        f->arbres[i] = createForestTree(i, x, 1.0f, seed + i);
    }
    randomInit((uint64_t)seed);
    for (int i = 0; i < f->K; i++) {
        t_arbre_foret *a = &f->arbres[i];
        if (!identique) {
            float y = (float)randomBetween(0.5, 1.5);
            a->step.arbre.pied->y = y;
            a->step.arbre.pied->longueur = y;
            a->cime = y;
        }
        addToGrid(f, a->step.arbre.pied);
    }
}

void growSeasonInForest(t_foret *f, t_arbre_foret *a)
{
    a->step.saison++;
    if (a->tronque) return;
    t_queue next = createEmptyQueue();
    while (!isEmptyQueue(a->step.bourgeons)) {
        t_rameau *bud = dequeue(&a->step.bourgeons);
        double light = getLight(f, bud);
        if (canGrowInLight(light)) {
            int n = howManyBranchesInLight(light);
            growBudInLight(a, bud, n, light);
            for (int i = 0; i < bud->nb_fils; i++) {
                enqueue(&next, bud->p_fils[i]);
                addToGrid(f, bud->p_fils[i]);
            }
        } else enqueue(&next, bud);
    }
    a->step.bourgeons = next;
    if (a->step.arbre.nb_rameaux >= f->P_max) a->tronque = 1;
}

void growForestSeason(t_foret *f)
{
    computeLight(f);
    for (int i = 0; i < f->K; i++) growSeasonInForest(f, &f->arbres[i]);
    f->saison++;
}

void simulateForest(t_foret *f, int S)
{
    for (int s = 0; s < S; s++) growForestSeason(f);
}

void freeForest(t_foret *f)
{
    if (f == NULL) return;
    for (int i = 0; i < f->K; i++) freeForestTree(&f->arbres[i]);
    free(f->arbres);
    for (int r = 0; r < f->HMAX; r++) { free(f->occupation[r]); free(f->lumiere[r]); }
    free(f->occupation); free(f->lumiere);
}
