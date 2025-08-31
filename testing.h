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
 * - validare l’input/output atteso delle operazioni critiche;
 * - registrare in log i risultati dei test (con severità e timestamp);
 * - generare errori controllati tramite `assert` in caso di comportamento anomalo.
 *
 * Ogni funzione segue il naming convenzionale `_testing()` e accetta come parametro aggiuntivo
 * il nome del file di log `LOGNAME`, in modo da centralizzare la tracciabilità degli esiti.
 *
 * La funzione principale `avviaTest()` attiva l’intera suite di test in un’unica chiamata,
 * e può essere invocata direttamente dal `main()` o da contesti di debug.
 *
 * @note Il modulo è completamente indipendente e non ha side effects sullo stato del sistema,
 *       fatta eccezione per la scrittura dei log e l’eventuale creazione di file temporanei.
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

/* void avviaTest();
void funcChecking(int condizione, const char *LOGNAME, char *nomeFunzione);
char** leggiRigheCSV_testing(const char* nomeFileCSV, int* numRighe, const char *LOGNAME);
Veicolo costruisciVeicoloDaRigaCSV_testing(const char* rigaCSV, int* esito, const char *LOGNAME);
void stampaVeicolo_testing(Veicolo *v, const char *LOGNAME);
Veicolo costruisciVeicoloDaTarga_testing(const char* targa, const char *LOGNAME);
//RegistroUscita *registraUscita_testing(Veicolo v, const char *LOGNAME);
bool confrontaPosti_testing(const Veicolo* v1, const Veicolo* v2, const char *LOGNAME);
Veicolo costruisciVeicoloDaPosto_testing(const char* posto, const char *LOGNAME);
Nodo* costruisciAlberoCSV_testing(const char* nomeFileCSV, const char *LOGNAME);
Nodo* inserisciNodo_testing(Nodo* radice, Veicolo veicolo, const char *LOGNAME);
Nodo* ricercaVeicolo_testing(Nodo* radice, const char *LOGNAME);
//RegistroUscita* eliminaVeicolo_testing(Nodo** radice, const char *targa, const char *LOGNAME);
void visitaInOrdine_testing(Nodo* radice, const char *LOGNAME);
void visitaPreOrdine_testing(Nodo* radice, const char *LOGNAME);
void visitaPostOrdine_testing(Nodo* radice, const char *LOGNAME);
bool postoOccupato_testing(Nodo* radice, const char* postoRicercato, const char *LOGNAME);
bool isTargaValida_testing(const char *targa,const char *LOGNAME);
void mescolaVeicoli_testing(Veicolo** array, int n, const char *LOGNAME);
void liberaRigheCSV_testing(char **righe, int numRighe, const char *LOGNAME); */

#endif // TESTING_H_INCLUDED
