/* Exemple indépendant d'en-tête unique. */
#ifndef TMP_H
#define TMP_H

/* Déclaration : disponible partout où tmp.h est inclus. */
int addition(int a, int b);

#endif /* TMP_H */

/* Définition : incluse seulement si TMP_IMPLEMENTATION est défini. */
#ifdef TMP_IMPLEMENTATION
int addition(int a, int b)
{
    return a + b;
}
#endif /* TMP_IMPLEMENTATION */
