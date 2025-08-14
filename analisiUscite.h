#ifndef ANALISIUSCITE_H_INCLUDED
#define ANALISIUSCITE_H_INCLUDED
#include "managementVeicoli.h"

/**
 * @brief Calcola statistiche sulle uscite registrate (guadagno totale, medio, massimo, minimo, moda e mediana).
 *
 * La funzione assume che l'array di puntatori a RegistroUscita contenga elementi validi consecutivi
 * fino a quando non si incontra un puntatore NULL.
 *
 * @param registro Array di puntatori a RegistroUscita.
 */
void calcolaStatisticheUscite(RegistroUscita* registro[]);

#endif // ANALISIUSCITE_H_INCLUDED
