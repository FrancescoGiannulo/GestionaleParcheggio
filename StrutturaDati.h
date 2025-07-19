#ifndef STRUTTURADATI_H_INCLUDED
#define STRUTTURADATI_H_INCLUDED
#include "managementVeicoli.h"
/// @struct Nodo
/// @brief Nodo dell'albero binario di ricerca contenente un Veicolo.
typedef struct nodo {
    Veicolo *dato;
    struct nodo *sinistra;
    struct nodo *destra;
} Nodo;

/**
 * @brief Costruisce un albero binario di ricerca (BST) di veicoli a partire da un file CSV.
 *
 * Questa funzione rappresenta il punto di ingresso per la costruzione della struttura dati
 * principale del sistema: un albero binario di ricerca contenente veicoli ordinati per targa.
 *
 * Il file CSV viene letto completamente tramite la funzione `leggiRigheCSV()` definita nel
 * modulo `IOfun.c`, la quale restituisce un array dinamico di stringhe (una per ogni riga valida,
 * esclusa l’intestazione). Ogni riga viene poi parsata attraverso `costruisciVeicoloDaRigaCSV()`,
 * e, se correttamente validata, il veicolo risultante viene inserito nell'albero mediante
 * `inserisciNodo()`.
 *
 * Dopo la costruzione dell’albero, tutta la memoria allocata per le righe CSV viene liberata
 * attraverso la funzione `liberaRigheCSV()`, anch’essa definita nel modulo I/O.
 *
 * @param[in] nomeFileCSV Percorso del file CSV da cui leggere i dati. Il file deve contenere
 *                        un’intestazione (che verrà ignorata) e una serie di righe nel formato:
 *
 * ```
 * targa,tipo,oraIngresso,posto,piano
 * ```
 *
 * @return Puntatore alla radice dell’albero BST costruito, oppure `NULL` in caso di:
 *         - file mancante o non accessibile;
 *         - file contenente solo l’intestazione o righe malformate;
 *         - errori di allocazione memoria.
 *
 * @note Questa funzione rispetta rigorosamente il principio di separazione dei moduli:
 *       - la gestione dell’I/O e della memoria è interamente delegata a `IOfun.c`;
 *       - il parsing e la validazione della struct `Veicolo` sono incapsulati in `managementVeicoli.c`;
 *       - `strutturaDati.c` si occupa solo della costruzione logica della struttura dati.
 *
 * @warning Le righe malformate vengono ignorate e segnalate su stderr. Il sistema non si interrompe
 *          ma continua a processare le righe successive.
 *
 * @see leggiRigheCSV, liberaRigheCSV, costruisciVeicoloDaRigaCSV, inserisciNodo, Nodo, Veicolo
 */

Nodo *costruisciAlberoCSV(const char *filepath);

/**
 * @brief Inserisce un nuovo veicolo nell’albero binario di ricerca (BST), ordinato per targa.
 *
 * Questa funzione implementa la logica di inserimento di un nuovo nodo all'interno di un albero
 * binario di ricerca, mantenendo l'ordinamento crescente in base alla **targa del veicolo**.
 *
 * Tuttavia, per rispettare la separazione dei moduli e l’incapsulamento dell’ADT `Veicolo`,
 * questa funzione **non accede direttamente ai campi della struct Veicolo**, ma delega
 * il confronto tra veicoli alla funzione `confrontaVeicoliPerTarga()` definita nel modulo
 * `managementVeicoli.c`.
 *
 * In particolare:
 * - Se l’albero è vuoto (`radice == NULL`), viene allocato un nuovo nodo contenente il veicolo;
 * - Se la targa del veicolo da inserire è **minore** di quella del nodo corrente, si procede nel sottoalbero sinistro;
 * - Se la targa è **maggiore**, si procede nel sottoalbero destro;
 * - Se le targhe sono **uguali**, l’inserimento viene ignorato per evitare duplicati (targa come chiave primaria).
 *
 * La funzione restituisce sempre il puntatore aggiornato alla radice dell’albero (utile in caso
 * di inserimento alla radice stessa).
 *
 * @param[in] radice Puntatore alla radice dell’albero corrente (può essere NULL).
 * @param[in] veicolo Veicolo da inserire (si assume valido e completo).
 *
 * @return Puntatore aggiornato alla radice dell’albero dopo l’inserimento.
 *
 * @warning La funzione non gestisce il bilanciamento dell’albero: un numero elevato
 *          di inserimenti in ordine può portare a una struttura degradata (lista).
 *
 * @note Il confronto tra veicoli è completamente delegato al modulo `managementVeicoli`
 *       tramite la funzione `confrontaVeicoliPerTarga`, in accordo con l’astrazione dell’ADT.
 *
 * @see Nodo, Veicolo, confrontaVeicoliPerTarga, costruisciAlberoDaCSV
 */
Nodo *inserisciNodo(Nodo *radice, Veicolo veicolo);


/**
 * @brief Chiede all’utente una targa da cercare e restituisce il nodo corrispondente.
 *
 * La funzione combina:
 * - input da tastiera (targa);
 * - ricerca iterativa nell’albero BST;
 * - stampa a video del risultato (se trovato);
 * - restituzione del puntatore al nodo trovato.
 *
 * @param radice Puntatore alla radice dell’albero BST.
 * @return Puntatore al nodo contenente il veicolo, oppure NULL se non trovato.
 */
 Nodo *ricercaVeicolo(Nodo* radice);

 /**
 * @brief Acquisisce un veicolo da tastiera e lo inserisce nel BST se non è già presente.
 *
 * Questa funzione rappresenta la logica di aggiunta di un nuovo veicolo al parcheggio.
 * - Verifica che la targa non sia già presente nell’albero.
 * - Se non presente, inserisce il veicolo e aggiorna l’albero.
 *
 * @param radice Puntatore alla radice dell’albero BST.
 * @return Puntatore alla radice aggiornata dell’albero.
 */
 Nodo* aggiungiVeicolo(Nodo* radice, Veicolo v);

 /**
 * @brief Elimina un veicolo dall’albero BST a partire dalla targa inserita da tastiera.
 *
 * Questa funzione gestisce l’interazione con l’utente e la logica di eliminazione del veicolo
 * nel pieno rispetto del paradigma **ADT**. Poiché i moduli di dominio non devono accedere
 * direttamente ai membri della struttura `Veicolo`, la funzione utilizza un veicolo ausiliario
 * costruito tramite `costruisciVeicoloDaTarga()`, che inizializza solo il campo targa.
 *
 * L’algoritmo segue la classica eliminazione da albero binario di ricerca (BST), gestendo
 * tutti i casi: foglia, un figlio, due figli (successore in-order).
 *
 * @param radice Puntatore alla radice corrente del BST.
 * @return Puntatore alla radice aggiornata dopo l’eliminazione.
 */
 Nodo* eliminaVeicolo(Nodo* radice);
#endif // STRUTTURADATI_H_INCLUDED

