#ifndef UTILS_H_INCLUDED
#define UTILS_H_INCLUDED
#include "stdio.h"
#include "stdlib.h"
#include <stdbool.h>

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


/**
 * @brief Controlla l'esistenza della directory "log" e la crea se non presente.
 *
 * Questa funzione verifica se esiste una directory chiamata "./log" nella directory corrente.
 * - Se la directory esiste, la funzione restituisce `true`.
 * - Se la directory non esiste, tenta di crearla e restituisce `true` in caso di successo.
 * - Se si verifica un errore imprevisto nell'accesso o nella creazione della directory,
 *   la funzione restituisce `false`.
 *
 * @return `true` se la directory esiste o è stata creata correttamente, `false` in caso di errore.
 */
bool checkLogDir();

/**
 * @brief Restituisce una stringa contenente la data e l'ora locale corrente.
 *
 * Questa funzione ottiene il tempo corrente del sistema, lo converte
 * in formato locale (struct tm), e lo formatta in una stringa leggibile
 * nel formato "YYYY-MM-DD_HH:MM:SS". La stringa è memorizzata in una
 * variabile statica interna, quindi non deve essere deallocata dal chiamante.
 *
 * @note Poiché la stringa è statica, successive chiamate alla funzione
 * sovrascriveranno il valore precedente. Non è thread-safe.
 *
 * @return Un puntatore a una stringa statica contenente la data e ora corrente.
 */
char *getLocalTimeForLog(void);

/**
 * @brief Verifica se la directory di log è vuota.
 *
 * Questa funzione controlla se la directory specificata da `path` contiene
 * file o sottodirectory, ignorando le voci speciali `"."` e `".."`.
 * Prima di eseguire il controllo, chiama la funzione `checkLogDir()` per
 * verificare che la directory esista o sia accessibile.
 *
 * @note Se `opendir()` fallisce, la funzione stampa un messaggio di errore
 * utilizzando `perror()` e restituisce `false`.
 *
 * @return `true` se la directory è vuota (contiene solo `"."` e `".."`),
 * `false` se contiene altri file o se ci sono errori nell'accesso.
 */
bool isDirectoryEmpty(const char *path);

/**
 * @brief Crea (o riutilizza) un file di log basato sulla data corrente.
 *
 * Questa funzione controlla l'esistenza e lo stato della directory di log (`"./log/"`)
 * tramite `checkLogDir()` e verifica se è vuota con `isDirectoryEmpty()`.
 * Se la directory è accessibile, viene generato un nome di file nel formato:
 * `"./log/log_YYYY-MM-DD_HH:MM:SS.log"`, utilizzando la data ottenuta da
 * `ottieni_data_formattata()`.
 *
 * - Se la directory è vuota, il file viene creato con modalità `"w"`.
 * - Se la directory contiene già file, il file viene riutilizzato (non viene sovrascritto).
 *
 * @note Il nome del file viene scritto in una variabile `static` interna,
 * quindi successive chiamate sovrascrivono il valore precedente. La funzione
 * non è thread-safe.
 *
 * @param path Un percorso fisico della directory dove creare il file di log.
 * (il valore è hardcoded a `"./log/"`).
 *
 * @return Un puntatore alla stringa contenente il nome del file di log creato o utilizzato.
 */
char *createLogFile(void);

/**
 * @brief Scrive una riga di log nel file specificato, includendo livello di severità, timestamp e messaggio.
 *
 * Questa funzione apre (o crea) un file di log in modalità append (`"a"`), in modo da aggiungere nuove voci
 * senza sovrascrivere quelle esistenti. Ogni voce di log è formattata come:
 * `{ SEVERITY : <livello>, TIMESTAMP : <data e ora>, MESSAGE : <testo> }`.
 *
 * La data e l'ora vengono generate dinamicamente tramite `ottieni_data_formattata()` al momento della scrittura.
 *
 * @param logName Nome o percorso del file di log in cui scrivere.
 * @param severity Livello di severità del messaggio (es. `"INFO"`, `"ERROR"`, `"DEBUG"`).
 * @param message Il contenuto informativo o descrittivo da registrare nel log.
 *
 * @note Se il file non può essere aperto, la funzione stampa un messaggio di errore usando `perror()` e termina senza scrivere.
 *
 * @return Nessun valore restituito; la funzione ha effetto collaterale sul file di log.
 */
void writeLogFile(const char* severity, const char* logName, const char* message);
#endif // UTILS_H_INCLUDED
