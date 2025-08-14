#ifndef DOMINIOVEICOLI_H_INCLUDED
#define DOMINIOVEICOLI_H_INCLUDED
#include "StrutturaDati.h"


/**
 * @brief Chiede all�utente una targa da cercare e restituisce il nodo corrispondente.
 *
 * La funzione combina:
 * - input da tastiera (targa);
 * - ricerca iterativa nell�albero BST;
 * - stampa a video del risultato (se trovato);
 * - restituzione del puntatore al nodo trovato.
 *
 * @param radice Puntatore alla radice dell�albero BST.
 * @return Puntatore al nodo contenente il veicolo, oppure NULL se non trovato.
 */
 Nodo *ricercaVeicolo(Nodo* radice);

 /**
 * @brief Modifica un veicolo presente nell'albero richiedendo all'utente di inserire nuovamente i dati.
 *
 * La funzione prende un nodo dell'albero contenente un veicolo, richiede un nuovo veicolo tramite
 * inserimento interattivo da tastiera, elimina il vecchio veicolo e reinserisce quello aggiornato.
 *
 * @param radice Puntatore alla radice dell'albero.
 * @param nodo Nodo contenente il veicolo da modificare.
 * @return La nuova radice dell'albero (in caso il nodo modificato cambi posizione).
 */
Nodo* modificaVeicolo(Nodo* radice, Nodo* nodo);

#endif // DOMINIOVEICOLI_H_INCLUDED
