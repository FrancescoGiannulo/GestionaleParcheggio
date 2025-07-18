#ifndef UTILS_H_INCLUDED
#define UTILS_H_INCLUDED
#include "stdio.h"
#include "stdlib.h"

/**
 * @brief Copia in modo sicuro una stringa in un buffer di destinazione con terminatore esplicito.
 *
 * Questa funzione rappresenta una versione difensiva di `strncpy` ed è progettata per garantire:
 * - la copia di una stringa da `src` a `dest` entro un limite massimo di `maxLen` caratteri;
 * - la scrittura esplicita del carattere terminatore `'\0'` nell'ultima posizione del buffer di destinazione,
 *   anche nel caso in cui la stringa sorgente sia più lunga del buffer disponibile;
 * - l'evitare sovrascritture di memoria e comportamenti indefiniti tipici di `strcpy` o `strncpy` mal utilizzati;
 * - una protezione essenziale contro buffer overrun e stringhe non terminate correttamente.
 *
 * @param[out] dest Buffer di destinazione in cui copiare la stringa (deve avere almeno `maxLen` byte).
 * @param[in]  src  Puntatore alla stringa sorgente da copiare.
 * @param[in]  maxLen Dimensione massima del buffer `dest`, inclusivo del terminatore `'\0'`.
 *
 * @note Se la stringa `src` ha lunghezza >= `maxLen`, solo i primi `maxLen - 1` caratteri saranno copiati.
 *       Il carattere `'\0'` sarà sempre scritto in `dest[maxLen - 1]`, garantendo la terminazione della stringa.
 *
 * @warning Non usare questa funzione con `maxLen == 0`, poiché non può scrivere il terminatore e potrebbe accedere memoria non valida.
 *
 * @see strncpy, gestione sicura delle stringhe in C.
 */
void copiaStringaDifensiva(char* dest, const char* src, size_t maxLen);

/**
 * @brief Libera la memoria allocata da `leggiRigheCSV`.
 *
 * Questa funzione si occupa di deallocare correttamente la memoria riservata
 * durante la lettura del file CSV. Viene liberata:
 * - ogni stringa contenente una riga;
 * - l’array di puntatori alle righe.
 *
 * @param[in] righe Array di stringhe restituito da `leggiRigheCSV`.
 * @param[in] numRighe Numero di righe da liberare.
 *
 * @note In caso di array nullo o `numRighe <= 0`, la funzione non esegue alcuna operazione.
 *
 * @see leggiRigheCSV
 */
void liberaRigheCSV(char** righe, int numRighe);

/**
 * @brief Formattta una stringa in modo che ogni parola inizi con lettera maiuscola seguita da lettere minuscole.
 *
 * Scorre ogni carattere della stringa ricevuta, identificando l'inizio di una parola (se preceduta da uno spazio o carattere non alfabetico),
 * e converte il primo carattere alfabetico in maiuscolo e i successivi in minuscolo.
 * Ignora i caratteri non alfabetici ma li usa per delimitare le parole.
 *
 * @param str Puntatore alla stringa da formattare. Viene modificata direttamente.
 */
void formattaStringa(char *str);
#endif // UTILS_H_INCLUDED
