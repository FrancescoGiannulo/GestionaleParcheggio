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
 *
 * @par Esecuzione condizionata
 * La suite non viene eseguita automaticamente in esecuzioni standard. È attivabile in due modi:
 * - Compilazione con la macro `RUN_TESTS_AT_START` (vd. target `make test`).
 * - Variabile d'ambiente `RUN_TESTS=1` a runtime.
 */
void avviaTest(void);

#endif // TESTING_H_INCLUDED
