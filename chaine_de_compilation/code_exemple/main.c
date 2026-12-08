#include <stdio.h>
#include "calcul.h"

#define VALEUR 7

int main(void)
{
    // Calcule le carré de VALEUR
    int resultat = carre(VALEUR);

    printf("%d x %d = %d\n", VALEUR, VALEUR, resultat);

    return 0;
}