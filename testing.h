#ifndef TESTING_H_INCLUDED
#define TESTING_H_INCLUDED

/**
 * @file testing.h
 * @brief Interfaccia delle funzioni di testing e validazione per il progetto Gestionale Parcheggio.
 *
 * Questo modulo dichiara tutte le funzioni necessarie a testare in modo unitario e modulare
 * le componenti principali del sistema: struttura dati BST, gestione veicoli, funzioni ausiliarie
 * e I/O su file CSV.
 *
 * Le funzioni sono progettate per:
 * - verificare il corretto funzionamento di ciascun modulo isolatamente;
 * - validare l'input/output atteso delle operazioni critiche;
 * - registrare in log i risultati dei test (con severita' e timestamp);
 * - generare errori controllati tramite `assert` in caso di comportamento anomalo.
 *
 * Ogni funzione segue il naming convenzionale `_testing()` e accetta come parametro aggiuntivo
 * il nome del file di log `LOGNAME`, in modo da centralizzare la tracciabilita' degli esiti.
 *
 * La funzione principale `avviaTest()` attiva l'intera suite di test in un'unica chiamata,
 * e puo' essere invocata direttamente dal `main()` o da contesti di debug.
 *
 * @note Il modulo e' completamente indipendente e non ha side effects sullo stato del sistema,
 *       fatta eccezione per la scrittura dei log e l'eventuale creazione di file temporanei.
 *
 * @warning I test si aspettano che il file `parcheggio.csv` esista nella directory corrente.
 *
 * @authors
 * Francesco Giannulo - matricola 825071  
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 *
 * @see utils.h, IOfun.h, managementVeicoli.h, StrutturaDati.h
 */

/**
 * @brief Avvia la suite di test automatizzati con logging.
 *
 * Crea il file di log, esegue i test principali su I/O, ADT Veicolo,
 * BST e utility. Al termine libera tutta la memoria allocata durante i test.
 */
void avviaTest(void);

/**
 * @brief Wrapper di logging/asserzione per i test.
 *
 * Scrive su log esito positivo/negativo e invoca assert quando `condizione` e' vera (fallimento).
 *
 * @param condizione Espressione booleana di errore (true => test fallito).
 * @param LOGNAME Nome file di log.
 * @param nomeFunzione Etichetta della funzione di test.
 */
void funcChecking(int condizione, const char *LOGNAME, char *nomeFunzione);

/**
 * @brief Test di lettura righe CSV con validazioni base.
 *
 * @param nomeFileCSV Percorso del CSV da leggere.
 * @param numRighe Output: numero di righe lette.
 * @param LOGNAME Nome file di log.
 * @return Array di stringhe delle righe (da liberare con liberaRigheCSV_testing).
 */
char** leggiRigheCSV_testing(const char* nomeFileCSV, int* numRighe, const char *LOGNAME);

/**
 * @brief Libera le righe allocate in leggiRigheCSV_testing, con logging.
 *
 * @param righe Array di stringhe.
 * @param numRighe Numero righe.
 * @param LOGNAME Nome file di log.
 */
void liberaRigheCSV_testing(char **righe, int numRighe, const char *LOGNAME);

/**
 * @brief Costruisce l'albero dal CSV e verifica il conteggio nodi atteso.
 *
 * Confronta il numero di nodi con il numero di veicoli validi e unici ottenuti
 * da parsing + sort + dedup delle righe CSV.
 *
 * @param nomeFileCSV Percorso del CSV.
 * @param LOGNAME Nome file di log.
 * @return Radice dell'albero costruito (deallocare con deallocaAlbero).
 */
Nodo* costruisciAlberoCSV_testing(const char* nomeFileCSV, const char *LOGNAME);

/**
 * @brief Test inserimento di tre nodi e struttura base (sinistra/destra).
 *
 * Costruisce un piccolo BST e verifica la posizione dei nodi relativi alla radice.
 *
 * @param LOGNAME Nome file di log.
 */
void inserisciNodo_testing(const char *LOGNAME);

/**
 * @brief Test di ricerca per targa (presente/assente) su BST gia' costruito.
 *
 * @param radice Radice del BST.
 * @param targa Targa da cercare.
 * @param attesoPresente true se ci si attende un match, false altrimenti.
 * @param LOGNAME Nome file di log.
 */
void ricercaVeicoloPerTarga_testing(Nodo* radice, const char* targa, bool attesoPresente, const char *LOGNAME);

/**
 * @brief Test della funzione postoOccupato con casi vero/falso.
 *
 * @param LOGNAME Nome file di log.
 */
void postoOccupato_testing(const char *LOGNAME);

/**
 * @brief Test di validazione targhe con esempi validi/invalidi.
 * @param LOGNAME Nome file di log.
 */
void isTargaValida_testing(const char *LOGNAME);

/**
 * @brief Test del mescolamento array di veicoli (permutazione degli elementi).
 * @param LOGNAME Nome file di log.
 */
void mescolaVeicoli_testing(const char *LOGNAME);

/**
 * @brief Test raccolta veicoli e scrittura su CSV di test.
 *
 * Costruisce un piccolo albero, raccoglie i veicoli in un array e scrive
 * su file CSV specificato. Verifica che il numero di righe scritte corrisponda
 * al numero di veicoli raccolti. Pulisce il file creato.
 *
 * @param outFile Nome del file CSV di output (es. "test_output.csv").
 * @param LOGNAME Nome del file di log.
 */
void raccogliVeicoli_e_scriviCSV_testing(const char* outFile, const char *LOGNAME);

/**
 * @brief Test del conteggio per tipologia (auto, moto, furgoni).
 *
 * Costruisce un albero con tre veicoli, uno per tipo, e verifica i contatori.
 *
 * @param LOGNAME Nome del file di log.
 */
void contaVeicoli_testing(const char *LOGNAME);

/**
 * @brief Test delle visite in-order, pre-order e post-order.
 *
 * Esegue le tre visite su un piccolo albero per verificare l'assenza di crash.
 *
 * @param LOGNAME Nome del file di log.
 */
void visiteBST_testing(const char *LOGNAME);

/**
 * @brief Test di confronto targhe in ordine lessicografico.
 * @param LOGNAME Nome del file di log.
 */
void confrontaVeicoliPerTarga_testing(const char *LOGNAME);

/**
 * @brief Test di confrontaPosti ed estraiPosto.
 * @param LOGNAME Nome del file di log.
 */
void confrontaPosti_e_estraiPosto_testing(const char *LOGNAME);

/**
 * @brief Test accessor getTarga e getEntry.
 * @param LOGNAME Nome del file di log.
 */
void getAccessors_testing(const char *LOGNAME);

/**
 * @brief Test dell'eliminazione nodo per i casi: foglia, 1 figlio, 2 figli.
 * @param LOGNAME Nome del file di log.
 */
void eliminaNodo_testing(const char *LOGNAME);

#endif // TESTING_H_INCLUDED
