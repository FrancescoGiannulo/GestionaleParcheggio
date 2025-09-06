#ifndef MANAGEMENTVEICOLI_H_INCLUDED
#define MANAGEMENTVEICOLI_H_INCLUDED
#include <stdbool.h>
#include <stdio.h>

/**
 * @file managementVeicoli.h
 * @brief Interfaccia per la gestione dell'ADT Veicolo.
 *
 * Questo modulo e' l'unico autorizzato a conoscere e manipolare la struttura interna
 * del tipo `Veicolo`. Espone funzioni di costruzione, confronto, stampa, accesso ai campi,
 * e serializzazione, nel pieno rispetto del paradigma di astrazione dei dati (ADT).
 *
 * Note di normalizzazione applicate a monte:
 * - Targa: sempre memorizzata in maiuscolo (uppercase).
 * - Tipo: normalizzato a TitleCase ("Auto", "Moto", "Furgone").
 * - Posto: prima lettera in maiuscolo (A-E), numero nel range 1-55.
 *
 * I moduli esterni (StrutturaDati, IOfun, utils, dominio) devono usare esclusivamente
 * questa interfaccia pubblica e non accedere mai direttamente ai campi della struct.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 */
/**
 * @brief Tipo astratto `Veicolo` (puntatore opaco).
 *
 * Implementazione nascosta nel file `.c`. Tutti gli accessi e le modifiche devono
 * passare dalle API pubbliche di questo header.
 */
typedef struct Veicolo Veicolo; // dichiarazione incompleta: uso solo tramite puntatore

/* Nota: il parsing CSV e' implementato in dominioVeicoli.h/.c (costruisciVeicoloDaRigaCSV). */
/**
 * @brief Confronto lexicografico per targa (chiave primaria).
 *
 * Poiche' la targa e' normalizzata in maiuscolo a monte, il confronto risulta
 * effettivamente case-insensitive rispetto alle sorgenti esterne.
 *
 * @param v1 Puntatore al primo veicolo.
 * @param v2 Puntatore al secondo veicolo.
 * @return Intero <0 se v1<v2, >0 se v1>v2, 0 se uguali.
 */
int confrontaVeicoliPerTarga(const Veicolo* v1, const Veicolo* v2);

/**
 * @brief Restituisce un `Veicolo` con tutti i campi azzerati.
 */
Veicolo* veicoloVuoto(void);

/**
 * @brief Libera un oggetto Veicolo allocato dinamicamente.
 */
void liberaVeicolo(Veicolo* v);

/**
 * @brief Setter sicuro della targa (normalizza uppercase, max 7 char).
 */
void setTarga(Veicolo* v, const char* targa);

/**
 * @brief Setter sicuro del tipo (normalizza TitleCase: Auto/Moto/Furgone).
 */
void setTipo(Veicolo* v, const char* tipo);

/**
 * @brief Setter dell'orario di ingresso (copia stringa HH:MM, nessuna validazione).
 */
void setEntry(Veicolo* v, const char* hhmm);

/**
 * @brief Setter del posto (uppercasa la lettera iniziale).
 */
void setPosto(Veicolo* v, const char* posto);

/**
 * @brief Setter del piano.
 */
void setPiano(Veicolo* v, int piano);

/* Funzione di dominio spostata in dominioVeicoli.h/.c: acquisisciVeicoloDaTastiera() */

/**
 * @brief Stampa i dati di un veicolo in formato leggibile.
 *
 * I dati stampati includono:
 * - Targa
 * - Tipo
 * - Orario di ingresso
 * - Posto assegnato
 * - Piano
 *
 * @param v Oggetto di tipo Veicolo da stampare.
 */
void stampaVeicolo(Veicolo *v);

 /**
  * @brief Costruisce un `Veicolo` con sola targa (normalizzata uppercase).
  * @param targa Stringa (max 7 char) da copiare.
  * @return Oggetto `Veicolo` con sola targa valorizzata; altri campi azzerati.
  */
Veicolo* costruisciVeicoloDaTarga(const char* targa);

/**
 * @brief Confronta i campi "posto" di due veicoli (case-insensitive sulla parte letterale).
 * @param v1 Primo veicolo.
 * @param v2 Secondo veicolo.
 * @return true se i posti coincidono, false altrimenti.
 */
bool confrontaPosti(const Veicolo* v1, const Veicolo* v2);

/**
 * @brief Costruisce un `Veicolo` fittizio con solo il campo posto inizializzato.
 * @param posto Stringa identificativa del posto (es: "a12"). La lettera iniziale viene uppercased.
 * @return Veicolo con solo il campo "posto" impostato.
 */
Veicolo* costruisciVeicoloDaPosto(const char* posto);

/**
 * @brief Serializza un veicolo su una riga CSV (senza intestazione).
 * @param fp File aperto in modalita' scrittura.
 * @param v  Veicolo da serializzare.
 */
void salvaVeicoloCSV(FILE* fp, const Veicolo* v);

/**
 * @brief Accessor per il posto del veicolo (puntatore al buffer interno).
 * @param v Veicolo.
 * @return Puntatore a stringa terminata da '\0' contenente il posto, oppure NULL.
 */
const char* estraiPosto(const Veicolo* v);

/**
 * @brief Determina se il veicolo specificato e' un'automobile.
 *
 * @param v Puntatore al veicolo da esaminare.
 * @return true se il veicolo e' un'auto, false altrimenti.
 */
bool isAuto(const Veicolo* v);

/**
 * @brief Determina se il veicolo specificato e' una moto.
 *
 * @param v Puntatore al veicolo da esaminare.
 * @return true se il veicolo e' una moto, false altrimenti.
 */
bool isMoto(const Veicolo* v);

/**
 * @brief Determina se il veicolo specificato e' un furgone.
 *
 * @param v Puntatore al veicolo da esaminare.
 * @return true se il veicolo e' un furgone, false altrimenti.
 */
bool isFurgone(const Veicolo* v);

/**
 * @brief Accessor per la targa (puntatore al buffer interno non allocato).
 * @param v Puntatore costante a Veicolo; puo' essere NULL.
 * @return Puntatore a stringa terminata da '\0' contenente la targa, oppure NULL.
 */
const char* getTarga(const Veicolo* v);

/**
 * @brief Accessor per l'ora d'ingresso (HH:MM) - puntatore al buffer interno.
 * @param v Puntatore costante a Veicolo; puo' essere NULL.
 * @return Puntatore a stringa terminata da '\0' contenente l'ora d'ingresso, oppure NULL.
 */
const char* getEntry(const Veicolo* v);

/**
 * @brief Accessor per il tipo del veicolo (puntatore al buffer interno).
 * @param v Puntatore costante a Veicolo; puo' essere NULL.
 * @return Puntatore a stringa terminata da '\0' contenente il tipo, oppure NULL.
 */
const char* getTipo(const Veicolo* v);

/**
 * @brief Accessor per il piano del veicolo.
 * @param v Puntatore costante a Veicolo; puo' essere NULL.
 * @return Valore del piano [0..4]; -1 se v e' NULL.
 */
int getPiano(const Veicolo* v);

#endif // MANAGEMENTVEICOLI_H_INCLUDED
