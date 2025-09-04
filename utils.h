#ifndef UTILS_H_INCLUDED
#define UTILS_H_INCLUDED
#include "stdio.h"
#include "stdlib.h"
#include <stdbool.h>
#include "managementVeicoli.h"

/**
 * @file utils.h
 * @brief Interfaccia delle funzioni ausiliarie e generiche utilizzate nel progetto Gestionale Parcheggio.
 *
 * Questo modulo raccoglie tutte le funzioni di utilita' trasversali non legate alla logica del dominio,
 * ma necessarie per supportare in modo sicuro, modulare e difensivo gli altri componenti del sistema.
 *
 * Le funzionalita' offerte includono:
 * - Copia sicura di stringhe (alternativa difensiva a `strcpy`/`strncpy`)
 * - Gestione della memoria (liberazione delle righe CSV)
 * - Normalizzazione del formato delle stringhe
 * - Verifica e creazione della directory di log
 * - Generazione di timestamp formattati
 * - Creazione e scrittura di file di log
 * - Validazione del formato delle targhe
 * - Mescolamento casuale di array di veicoli
 *
 * Tutte le funzioni sono progettate secondo principi di robustezza, portabilita' e separazione dei moduli.
 * Nessuna funzione accede direttamente ai dettagli della struttura `Veicolo`, nel rispetto dell'architettura ADT.
 *
 * Questo modulo non contiene alcuna logica di dominio ne' operazioni specifiche sulla struttura dati dell'albero.
 *
 * @authors
 * Francesco Giannulo - matricola 825071  
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 *
 * @see managementVeicoli.h, IOfun.h, strutturaDati.h
 */

/**
 * @brief Copia in modo sicuro una stringa in un buffer di destinazione con terminatore esplicito.
 *
 * Questa funzione rappresenta una versione difensiva di `strncpy` ed ' progettata per garantire:
 * - la copia di una stringa da `src` a `dest` entro un limite massimo di `maxLen` caratteri;
 * - la scrittura esplicita del carattere terminatore `'\0'` nell'ultima posizione del buffer di destinazione,
 *   anche nel caso in cui la stringa sorgente sia pi' lunga del buffer disponibile;
 * - l'evitare sovrascritture di memoria e comportamenti indefiniti tipici di `strcpy` o `strncpy` mal utilizzati;
 * - una protezione essenziale contro buffer overrun e stringhe non terminate correttamente.
 *
 * @param[out] dest Buffer di destinazione in cui copiare la stringa (deve avere almeno `maxLen` byte).
 * @param[in]  src  Puntatore alla stringa sorgente da copiare.
 * @param[in]  maxLen Dimensione massima del buffer `dest`, inclusivo del terminatore `'\0'`.
 *
 * @note Se la stringa `src` ha lunghezza >= `maxLen`, solo i primi `maxLen - 1` caratteri saranno copiati.
 *       Il carattere `'\0'` sar' sempre scritto in `dest[maxLen - 1]`, garantendo la terminazione della stringa.
 *
 * @warning Non usare questa funzione con `maxLen == 0`, poich' non pu' scrivere il terminatore e potrebbe accedere memoria non valida.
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
 * - l'array di puntatori alle righe.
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
 * @return `true` se la directory esiste o ' stata creata correttamente, `false` in caso di errore.
 */
bool checkLogDir();

/**
 * @brief Restituisce una stringa contenente la data e l'ora locale corrente.
 *
 * Questa funzione ottiene il tempo corrente del sistema, lo converte
 * in formato locale (struct tm), e lo formatta in una stringa leggibile
 * nel formato "YYYY-MM-DD_HH:MM:SS". La stringa ' memorizzata in una
 * variabile statica interna, quindi non deve essere deallocata dal chiamante.
 *
 * @note Poich' la stringa ' statica, successive chiamate alla funzione
 * sovrascriveranno il valore precedente. Non ' thread-safe.
 *
 * @return Un puntatore a una stringa statica contenente la data e ora corrente.
 */
char *getLocalTimeForLog(void);


/**
 * @brief Crea (o riutilizza) un file di log basato sulla data corrente.
 *
 * Questa funzione controlla l'esistenza e lo stato della directory di log (`"./log/"`)
 * tramite `checkLogDir()` e verifica se ' vuota con `isDirectoryEmpty()`.
 * Se la directory ' accessibile, viene generato un nome di file nel formato:
 * `"./log/log_YYYY-MM-DD_HH:MM:SS.log"`, utilizzando la data ottenuta da
 * `ottieni_data_formattata()`.
 *
 * - Se la directory ' vuota, il file viene creato con modalit' `"w"`.
 * - Se la directory contiene gi' file, il file viene riutilizzato (non viene sovrascritto).
 *
 * @note Il nome del file viene scritto in una variabile `static` interna,
 * quindi successive chiamate sovrascrivono il valore precedente. La funzione
 * non ' thread-safe.
 *
 * @param path Un percorso fisico della directory dove creare il file di log.
 * (il valore ' hardcoded a `"./log/"`).
 *
 * @return Un puntatore alla stringa contenente il nome del file di log creato o utilizzato.
 */
char *createLogFile(void);

/**
 * @brief Scrive una riga di log nel file specificato, includendo livello di severit', timestamp e messaggio.
 *
 * Questa funzione apre (o crea) un file di log in modalit' append (`"a"`), in modo da aggiungere nuove voci
 * senza sovrascrivere quelle esistenti. Ogni voce di log ' formattata come:
 * `{ SEVERITY : <livello>, TIMESTAMP : <data e ora>, MESSAGE : <testo> }`.
 *
 * La data e l'ora vengono generate dinamicamente tramite `ottieni_data_formattata()` al momento della scrittura.
 *
 * @param logName Nome o percorso del file di log in cui scrivere.
 * @param severity Livello di severit' del messaggio (es. `"INFO"`, `"ERROR"`, `"DEBUG"`).
 * @param message Il contenuto informativo o descrittivo da registrare nel log.
 *
 * @note Se il file non pu' essere aperto, la funzione stampa un messaggio di errore usando `perror()` e termina senza scrivere.
 *
 * @return Nessun valore restituito; la funzione ha effetto collaterale sul file di log.
 */
void writeLogFile(const char *logName,char *severity, char *message);

/**
 * @brief Verifica se una stringa rappresenta una targa valida nel formato LLNNNLL.
 *
 * Il formato accettato e' composto da 2 lettere maiuscole, seguite da 3 cifre numeriche,
 * seguite infine da 2 lettere maiuscole (es. "AB123CD").
 *
 * @param targa Stringa contenente la targa da validare.
 * @return true se il formato e' valido, false altrimenti.
 */
bool isTargaValida(const char *targa);

/**
 * @brief Mescola casualmente un array di puntatori a Veicolo.
 *
 * @param array Array da mescolare.
 * @param n Numero di elementi nell'array.
 */
void mescolaVeicoli(Veicolo** array, int n);

char *ottieniExitTime(const char *entryTime);

int ottieniDurata(const char *oraIngresso, const char *oraUscita);

/*!
 * \brief Confronto case-insensitive tra due stringhe ASCII.
 * \param a Prima stringa (puo' essere NULL).
 * \param b Seconda stringa (puo' essere NULL).
 * \return <0 se a<b, >0 se a>b, 0 se uguali (NULL trattato come minimo).
 */
int str_casecmp(const char *a, const char *b);

/**
 * Svuota l'input buffer fino al prossimo newline (incluso),
 * utile dopo scanf per rimuovere residui dalla riga.
 */
void flushLine(void);

/**
 * @brief Stampa l'intestazione della tabella per l'elenco veicoli.
 *
 * Colonne: Targa, Tipo, Ora, Posto, Piano.
 */
void stampaIntestazioneTabellaVeicoli(void);

/**
 * @brief Stampa una riga tabellare per un veicolo (Targa, Tipo, Ora, Posto, Piano).
 * @param v Puntatore costante a `Veicolo`.
 */
void stampaRigaTabellaVeicolo(const Veicolo* v);
#endif // UTILS_H_INCLUDED
