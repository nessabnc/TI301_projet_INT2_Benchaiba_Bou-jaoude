#include <math.h>
#include <stdlib.h>
#include <stdio.h>

#include "arbre_foret.h"
#include "croissance.h"
#include "croissance_lumiere.h"

float clampDirection(float dir);

int countBranches(t_rameau *r)
{
    if (r == NULL) return 0;
    int total = 1;
    for (int i = 0; i < r->nb_fils; i++) total += countBranches(r->p_fils[i]);
    return total;
}

int computeHeight(t_rameau *r)
{
    if (r == NULL) return -1;
    int highest = r->gen;
    for (int i = 0; i < r->nb_fils; i++) {
        int childHeight = computeHeight(r->p_fils[i]);
        if (childHeight > highest) highest = childHeight;
    }
    return highest;
}

float computeTop(t_rameau *r)
{
    if (r == NULL) return 0.0f;
    float highest = r->y;
    for (int i = 0; i < r->nb_fils; i++) {
        float childTop = computeTop(r->p_fils[i]);
        if (childTop > highest) highest = childTop;
    }
    return highest;
}

float computeXMin(t_rameau *r)
{
    if (r == NULL) return 0.0f;
    float minimum = r->x;
    for (int i = 0; i < r->nb_fils; i++) {
        float childMin = computeXMin(r->p_fils[i]);
        if (childMin < minimum) minimum = childMin;
    }
    return minimum;
}

float computeXMax(t_rameau *r)
{
    if (r == NULL) return 0.0f;
    float maximum = r->x;
    for (int i = 0; i < r->nb_fils; i++) {
        float childMax = computeXMax(r->p_fils[i]);
        if (childMax > maximum) maximum = childMax;
    }
    return maximum;
}

int countBuds(t_rameau *r)
{
    if (r == NULL) return 0;
    if (r->nb_fils == 0) return 1;
    int total = 0;
    for (int i = 0; i < r->nb_fils; i++) total += countBuds(r->p_fils[i]);
    return total;
}

void freeBranches(t_rameau *r)
{
    if (r == NULL) return;
    for (int i = 0; i < r->nb_fils; i++) freeBranches(r->p_fils[i]);
    free(r->p_fils);
    free(r);
}

t_arbre_foret createForestTree(int id, float x, float y, int seed)
{
    t_arbre_foret a;
    a.step = createTreeStep(x, y, seed);
    a.id = id;
    a.hauteur = 0;
    a.cime = y;
    a.xmin = x;
    a.xmax = x;
    a.nb_bourgeons = 1;
    a.tronque = 0;
    return a;
}

void freeForestTree(t_arbre_foret *a)
{
    if (a == NULL) return;
    clearBuds(&a->step);
    freeBranches(a->step.arbre.pied);
    a->step.arbre.pied = NULL;
}

void growBudInLight(t_arbre_foret *a, t_rameau *b, int n, double lumiere)
{
    if (a == NULL || b == NULL || n < 1 || n > NB_FILS_MAX) {
        printf("Parametres invalides pour growBudInLight\n");
        return;
    }
    b->p_fils = malloc((size_t)n * sizeof(*b->p_fils));
    if (b->p_fils == NULL) {
        printf("Memoire insuffisante dans growBudInLight\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        float dir;
        if (i == 0) dir = b->dir + randomBetween(-10.0, 10.0);
        else {
            int side = randomInt(2);
            double angle = randomBetween(30.0, 60.0);
            dir = b->dir + (side == 0 ? -angle : angle);
        }
        dir = clampDirection(dir);
        float length = (float)((0.5 + 0.5 * lumiere) * randomBetween(0.7, 1.3));
        t_rameau *child = growBranch(&a->step.arbre, b, a->step.saison, dir, length);
        b->p_fils[i] = child;

        if (child->gen > a->hauteur) a->hauteur = child->gen;
        if (child->y > a->cime) a->cime = child->y;
        if (child->x < a->xmin) a->xmin = child->x;
        if (child->x > a->xmax) a->xmax = child->x;
    }
    b->nb_fils = (unsigned char)n;
    a->nb_bourgeons += n - 1;
}

void growSeason(t_arbre_foret *a, double lumiere)
{
    if (a == NULL) {
        printf("Arbre invalide dans growSeason\n");
        return;
    }
    a->step.saison++;
    t_queue next = createEmptyQueue();
    while (!isEmptyQueue(a->step.bourgeons)) {
        t_rameau *bud = dequeue(&a->step.bourgeons);
        if (canGrowInLight(lumiere)) {
            int n = howManyBranchesInLight(lumiere);
            growBudInLight(a, bud, n, lumiere);
            for (int i = 0; i < bud->nb_fils; i++) enqueue(&next, bud->p_fils[i]);
        } else enqueue(&next, bud);
    }
    a->step.bourgeons = next;
}
