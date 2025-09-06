#ifndef DOMINIOVEICOLI_H_INCLUDED
#define DOMINIOVEICOLI_H_INCLUDED
#include "StrutturaDati.h"

/**
 * @file dominioVeicoli.h
 * @brief Interfaccia delle funzioni di dominio/UI per i veicoli (ricerca, modifica, acquisizione, parsing CSV).
 *
 * Questo header espone le funzioni di alto livello che orchestrano input da tastiera,
 * validazioni e navigazione della struttura dati, mantenendo l'incapsulamento dell'ADT `Veicolo`
 * e `Nodo`. L'implementazione è in `dominioVeicoli.c`.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 */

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

/**
 * @brief Modifica interattivamente i campi (tipo/ora/posto/piano) di un veicolo esistente.
 *
 * Richiede la targa da modificare, esegue la ricerca nel BST e consente gli aggiornamenti con
 * validazioni difensive e controllo dell'occupazione del nuovo posto con conferma.
 *
 * @param radice Radice dell'albero BST dei veicoli.
 */
void modificaVeicolo(Nodo *radice);


 /**
  * @brief Acquisisce da tastiera e valida un nuovo veicolo (funzione di dominio/UI).
  *
  * Guida l'utente attraverso input interattivi, applica normalizzazioni a monte
  * (targa uppercase, tipo TitleCase, posto con lettera uppercase) e valida i campi.
  * Non verifica l'occupazione del posto: il controllo va fatto a valle sul BST
  * (es. con `postoOccupato`).
  *
  * @return `Veicolo` popolato con valori validi e normalizzati.
  */
Veicolo* acquisisciVeicoloDaTastiera(void);

 /**
  * @brief Costruisce un Veicolo parsando una riga CSV validata secondo il dominio.
  * @param rigaCSV Riga CSV nel formato: targa,tipo,oraIngresso,posto,piano
  * @param esito Puntatore a int: 1 se parsing riuscito, 0 altrimenti.
  * @return `Veicolo` popolato se valido; struct vuota altrimenti.
  */
Veicolo* costruisciVeicoloDaRigaCSV(const char* rigaCSV, int* esito);
#endif // DOMINIOVEICOLI_H_INCLUDED
