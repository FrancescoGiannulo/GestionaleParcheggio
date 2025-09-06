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
 * La funzione principale `avviaTest()` attiva l'intera suite di test in un'unica chiamata
 * ed è invocata automaticamente all'avvio dell'applicazione dal `main()`.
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
 * @par Esecuzione
 * La suite viene eseguita automaticamente all'avvio di ogni run, prima del menu.
 */
void avviaTest(void);

#endif // TESTING_H_INCLUDED
