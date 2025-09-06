#ifndef ANALISIUSCITE_H_INCLUDED
#define ANALISIUSCITE_H_INCLUDED
#include "managementVeicoli.h"

/**
 * @file analisiUscite.h
 * @brief API pubbliche per registrare uscite e calcolare statistiche.
 *
 * Nota di design: i dettagli dell'implementazione (es. la struct del registro
 * delle uscite) sono privati al modulo e non esposti nell'header.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 */

/**
 * @brief Calcola statistiche sulle uscite registrate (guadagno totale, medio, massimo, minimo, moda e mediana).
 *
 * Utilizza il registro interno mantenuto in analisiUscite.c.
 */
void calcolaStatisticheUscite(void);

/**
 * @brief Memorizza l'orario di uscita di un veicolo.
 *
 * Questa funzione registra l'orario corrente come ora di uscita
 * del veicolo passato come parametro. Può essere usata per aggiornare
 * lo stato di parcheggio, generare report o salvare su file.
 *
 * @param v Puntatore al veicolo di cui memorizzare l'uscita.
 *
 * @note La funzione non controlla se il puntatore `v` sia NULL.
 *       È responsabilità del chiamante garantire un puntatore valido.
 */
void memorizzaUscita(Veicolo *v);

#endif // ANALISIUSCITE_H_INCLUDED
