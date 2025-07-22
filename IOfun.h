#ifndef IOFUN_H_INCLUDED
#define IOFUN_H_INCLUDED
#include "managementVeicoli.h"

/**
 * @file IOfun.h
 * @brief Interfaccia per le operazioni di Input/Output del progetto Gestionale Parcheggio.
 *
 * Questo modulo definisce le funzioni per la gestione dell'I/O su file, 
 * in particolare l'importazione dei dati iniziali da file CSV e l'esportazione 
 * dei dati aggiornati a fine sessione. 
 * È parte fondamentale del sistema per garantire persistenza e recupero dei dati.
 *
 * Le funzioni qui dichiarate non conoscono la struttura interna del tipo astratto Veicolo,
 * e lavorano unicamente attraverso puntatori e interfacce pubbliche esposte dal modulo `managementVeicoli`.
 *
 * Funzionalità principali:
 * - Lettura da file CSV: carica i dati in memoria come array di stringhe
 * - Scrittura su file CSV: salva i dati veicolari aggiornati in un file, tramite file temporaneo
 *
 * @author 
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco - matricola 830947
 * 
 * @date Luglio 2025
 *
 * @see managementVeicoli.h
 */

/**
 * @brief Legge tutte le righe valide (non vuote) da un file CSV.
 *
 * Questa funzione apre il file CSV specificato, legge riga per riga,
 * e memorizza ogni riga (esclusa l�intestazione) in un array dinamico di stringhe.
 * L�intestazione viene ignorata automaticamente.
 *
 * @param[in] nomeFileCSV Nome (o percorso) del file CSV da leggere.
 * @param[out] numRighe Numero di righe lette (output).
 * @return Array dinamico di stringhe (una per riga), oppure NULL in caso di errore.
 *         Il chiamante � responsabile della deallocazione delle stringhe e dell�array.
 *
 * @note Le righe vengono private del newline finale (`\n` o `\r\n`).
 * @warning In caso di errore di apertura file, restituisce NULL e numRighe = 0.
 */
char** leggiRigheCSV(const char* nomeFileCSV, int* numRighe);

/**
 * @brief Scrive un array di veicoli su file CSV con salvataggio sicuro tramite file temporaneo.
 *
 * @param nomeFile Nome del file CSV di destinazione.
 * @param array Array di puntatori a Veicolo da scrivere.
 * @param n Numero di veicoli da scrivere.
 */
void scriviCSV(const char* nomeFile, Veicolo** array, int n);
#endif // IOFUN_H_INCLUDED
