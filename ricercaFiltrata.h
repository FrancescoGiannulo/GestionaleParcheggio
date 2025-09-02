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
 */

/**
 * @brief Criteri selezionabili per la ricerca filtrata dei veicoli.
 *
 * Tutti i campi sono opzionali: l'applicazione dei flag `usa*` indica quali
 * criteri utilizzare durante il matching. I valori sono normalizzati come segue:
 * - `tipo`: TitleCase ("Auto", "Moto", "Furgone")
 * - `posto`: iniziale maiuscola, numero nel range 1..55
 * - orari `da`/`a`: formato HH:MM
 */
typedef struct {
    int  usaTipo;
    char tipo[10];
    int  usaPiano;
    int  piano;
    int  usaPosto;
    char posto[5];
    int  usaOrario;
    char da[6];
    char a[6];
} FiltroVeicoli;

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

/**
 * @brief Acquisisce interattivamente un `FiltroVeicoli` da tastiera.
 *
 * Guida l'utente nella selezione dei criteri (tipo, piano, posto, fascia oraria),
 * validando e normalizzando gli input. I campi non selezionati restano disattivati
 * (flag `usa* == 0`).
 *
 * @return Struttura `FiltroVeicoli` popolata con i criteri attivi.
 */
FiltroVeicoli acquisisciFiltroRicerca(void);

/**
 * @brief Stampa l'intestazione della tabella risultati (Targa, Tipo, Ora, Posto, Piano).
 */
void stampaIntestazioneRisultati(void);

/**
 * @brief Stampa una riga tabellare rappresentante il veicolo indicato.
 * @param v Puntatore a `Veicolo` (non NULL) da stampare.
 */
void stampaRigaVeicolo(const Veicolo* v);

#endif // RICERCAFILTRATA_H_INCLUDED
