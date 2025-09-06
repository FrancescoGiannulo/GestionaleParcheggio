#ifndef RICERCAFILTRATA_H_INCLUDED
#define RICERCAFILTRATA_H_INCLUDED

#include "StrutturaDati.h"

/**
 * @file ricercaFiltrata.h
 * @brief API per la ricerca filtrata di veicoli nel BST.
 *
 * Espone la funzione ad alto livello che guida l'acquisizione dei criteri
 * e stampa i risultati rispettando l'ADT: i campi del `Veicolo` vengono
 * consultati tramite funzioni di accesso dove disponibili e il `Veicolo*`
 * e' ottenuto dal `Nodo*` tramite `getVeicolo`.
 *
 * Nota di design: i dettagli (struct dei criteri e funzioni di supporto)
 * sono privati al modulo e non esposti nell'header pubblico.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 */

/* Struttura FiltroVeicoli resa privata al modulo (vedi ricercaFiltrata.c) */

/**
 * @brief Ricerca filtrata dei veicoli con stampa tabellare dei risultati.
 *
 * Avvia un dialogo interattivo per acquisire criteri opzionali di filtro e
 * visita l'albero in-order producendo un output tabellare. I criteri selezionabili sono:
 * - Tipo veicolo: "Auto", "Moto", "Furgone" (case-insensitive, normalizzato TitleCase)
 * - Piano: intero tra 0 e 4
 * - Posto: lettera A-E (maiuscola) + numero 1..55
 * - Fascia oraria di ingresso: intervallo inclusivo HH:MM - HH:MM
 *
 * La funzione rispetta l'ADT: i dati vengono letti tramite getter pubblici del modulo
 * `managementVeicoli` (es. `getTarga`, `getEntry`, `getTipo`, `getPiano`, `estraiPosto`) e non
 * avviene mai accesso diretto ai campi della struct `Veicolo`.
 *
 * Complessità: O(n) nel numero di nodi, poiché filtra durante una visita in-order.
 * Non modifica la struttura dati né lo stato dei veicoli.
 *
 * @param radice Radice dell'albero BST; se NULL stampa un messaggio e termina.
 *
 * @see StrutturaDati.h, managementVeicoli.h
 */
void ricercaFiltrata(Nodo* radice);

#endif // RICERCAFILTRATA_H_INCLUDED
