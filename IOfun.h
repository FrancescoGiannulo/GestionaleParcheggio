#ifndef IOFUN_H_INCLUDED
#define IOFUN_H_INCLUDED
#include "managementVeicoli.h"

/**
 * @file IOfun.h
 * @brief Interfaccia per le operazioni di Input/Output su CSV.
 *
 * Il modulo espone primitive di I/O indipendenti dall'implementazione del tipo
 * `Veicolo`. In lettura, restituisce le righe "dati" del CSV come array dinamico
 * di stringhe; in scrittura, serializza veicoli su file con approccio sicuro
 * tramite file temporaneo e rinomina finale.
 *
 * Nota su intestazione: la lettura rileva automaticamente un'eventuale riga di
 * intestazione (header) e la salta; se la prima riga non appare come intestazione,
 * viene trattata come riga di dati.
 *
 * @see managementVeicoli.h per `salvaVeicoloCSV`
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 */

/**
 * @brief Legge tutte le righe "dati" (non vuote) da un file CSV.
 *
 * Apre il file, legge riga per riga e memorizza ogni riga "dati" (stringa
 * null-terminata, senza newline finale) in un array dinamico. Se la prima
 * riga sembra un'intestazione (contiene i nomi dei campi, es. "targa,tipo,..."),
 * viene saltata; altrimenti la prima riga e' inclusa nei dati.
 *
 * @param[in]  nomeFileCSV Nome o percorso del CSV sorgente.
 * @param[out] numRighe    Numero di righe lette e restituite.
 * @return Array dinamico di `char*` (una stringa per riga), oppure NULL in caso di errore.
 *         Il chiamante e' responsabile di liberare ciascuna stringa e poi l'array
 *         (cfr. `liberaRigheCSV`).
 *
 * @post Ciascuna stringa e' priva del terminatore di riga (`\n`/`\r\n`).
 * @note Ignora righe completamente vuote; puo' leggere fino a un massimo interno (MAX_RIGHE).
 * @warning In caso di errore di apertura file, restituisce NULL e pone `*numRighe = 0`.
 */
char** leggiRigheCSV(const char* nomeFileCSV, int* numRighe);

/**
 * @brief Scrive un array di veicoli su CSV con file temporaneo e rinomina.
 *
 * Serializza ciascun veicolo (tramite `salvaVeicoloCSV`) in un file temporaneo
 * nella directory corrente e, al termine, sostituisce il file di destinazione
 * con una rinomina. L'ordine delle righe nel CSV rispetta l'ordine dell'array
 * in ingresso. Non scrive intestazioni.
 *
 * @param nomeFile Nome del file CSV di destinazione (senza header).
 * @param array    Array di puntatori a Veicolo da scrivere.
 * @param n        Numero di veicoli da scrivere.
 *
 * @warning In caso di errore di I/O, la funzione ritorna senza modificare il file
 *          di destinazione (il temporaneo non viene rinominato).
 */
void scriviCSV(const char* nomeFile, Veicolo** array, int n);

#endif // IOFUN_H_INCLUDED
