#ifndef DOMINIOVEICOLI_H_INCLUDED
#define DOMINIOVEICOLI_H_INCLUDED
#include "StrutturaDati.h"


/**
 * @brief Chiede all'utente una targa da cercare e restituisce il nodo corrispondente.
 *
 * La funzione combina:
 * - input da tastiera (targa);
 * - ricerca iterativa nell'albero BST;
 * - stampa a video del risultato (se trovato);
 * - restituzione del puntatore al nodo trovato.
 *
 * @param radice Puntatore alla radice dell'albero BST.
 * @return Puntatore al nodo contenente il veicolo, oppure NULL se non trovato.
 */
 Nodo *ricercaVeicolo(Nodo* radice);

 void modificaVeicolo(Nodo *radice);

 /**
  * @brief Stampa tabellare dei veicoli con visita in-order.
  */
 void stampaTabellaInOrdine(Nodo* radice);

 /**
  * @brief Stampa tabellare dei veicoli con visita pre-order.
  */
 void stampaTabellaPreOrdine(Nodo* radice);

 /**
  * @brief Stampa tabellare dei veicoli con visita post-order.
  */
 void stampaTabellaPostOrdine(Nodo* radice);
#endif // DOMINIOVEICOLI_H_INCLUDED
