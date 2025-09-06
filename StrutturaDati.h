#ifndef STRUTTURADATI_H_INCLUDED
#define STRUTTURADATI_H_INCLUDED
#include "managementVeicoli.h"

/**
 * @file StrutturaDati.h
 * @brief Interfaccia per la struttura dati principale del progetto: albero binario di ricerca (BST).
 *
 * Questo modulo definisce la struttura dati `Nodo` utilizzata per rappresentare un albero binario
 * di ricerca contenente veicoli, e fornisce tutte le funzioni necessarie per costruirlo, manipolarlo,
 * percorrerlo e deallocarlo.
 *
 * L'albero e' organizzato secondo la chiave primaria `targa` del veicolo. Le operazioni fornite includono:
 * - costruzione dell'albero a partire da un file CSV
 * - inserimento, ricerca, eliminazione e modifica di nodi
 * - tre modalita' di visita (in-order, pre-order, post-order)
 * - conteggio per tipologia dei veicoli presenti
 * - raccolta per esportazione
 * - deallocazione sicura e completa
 *
 * Tutti i confronti tra veicoli (es. per targa o posto) sono delegati al modulo `managementVeicoli`,
 * nel pieno rispetto del paradigma ADT. Il modulo non accede mai direttamente ai campi interni della struct `Veicolo`.
 *
 * E' una componente centrale dell'architettura modulare del progetto Gestionale Parcheggio.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 *
 * @see Nodo, Veicolo, managementVeicoli.h, IOfun.h, utils.h
 */

/**
 * @struct Nodo
 * @brief Nodo dell'albero binario di ricerca (BST) utilizzato per rappresentare veicoli nel parcheggio.
 *
 * Ogni nodo rappresenta un veicolo attualmente presente nel parcheggio e fa parte della struttura dati
 * centrale del sistema: un albero binario di ricerca (BST), ordinato in base alla targa del veicolo.
 *
 * Il campo `dato` punta a una struttura di tipo `Veicolo`, allocata dinamicamente.
 * I puntatori `sinistra` e `destra` rappresentano i figli sinistro e destro del nodo corrente,
 * secondo le regole di ordinamento del BST:
 * - il figlio sinistro contiene un veicolo con targa **minore** rispetto al nodo corrente,
 * - il figlio destro contiene un veicolo con targa **maggiore**.
 *
 * Questa struttura e' usata esclusivamente nei moduli che gestiscono la struttura dati (in particolare
 * `StrutturaDati.h/.c`) e non deve essere manipolata direttamente da altri moduli.
 *
 * @var Nodo::dato
 * Puntatore a un oggetto `Veicolo` associato a questo nodo.
 *
 * @var Nodo::sinistra
 * Puntatore al nodo figlio sinistro (contenente veicolo con targa minore).
 *
 * @var Nodo::destra
 * Puntatore al nodo figlio destro (contenente veicolo con targa maggiore).
 *
 * @see Veicolo, inserisciNodo, eliminaVeicolo, visitaInOrdine
 */
typedef struct nodo Nodo;

/**
 * @brief Costruisce un albero binario di ricerca (BST) di veicoli a partire da un file CSV.
 *
 * Questa funzione rappresenta il punto di ingresso per la costruzione della struttura dati
 * principale del sistema: un albero binario di ricerca contenente veicoli ordinati per targa.
 *
 * Il file CSV viene letto tramite `leggiRigheCSV()` (che rileva e salta l'eventuale intestazione).
 * Ogni riga viene parsata con `costruisciVeicoloDaRigaCSV()` e i veicoli validi vengono ordinati
 * per targa, deduplicati e inseriti in ordine "median-first" per ottenere un albero quasi bilanciato.
 *
 * Dopo la costruzione dell'albero, tutte le stringhe CSV lette vengono deallocate (`liberaRigheCSV`).
 *
 * @param[in] nomeFileCSV Percorso del file CSV sorgente. Se contiene un'intestazione, viene ignorata.
 *
 * ```
 * targa,tipo,oraIngresso,posto,piano
 * ```
 *
 * @return Puntatore alla radice dell'albero BST costruito, oppure `NULL` in caso di:
 *         - file mancante o non accessibile;
 *         - file contenente solo l'intestazione o righe malformate;
 *         - errori di allocazione memoria.
 *
 * @note Separazione dei moduli:
 *       - I/O e memoria: `IOfun.c`;
 *       - parsing/validazione `Veicolo`: `dominioVeicoli.c`;
 *       - costruzione struttura dati: questo modulo.
 *
 * @warning Righe malformate sono ignorate e segnalate su stderr; targhe duplicate sono deduplicate.
 *
 * @see leggiRigheCSV, liberaRigheCSV, costruisciVeicoloDaRigaCSV, inserisciNodo, Nodo, Veicolo
 */

Nodo *costruisciAlberoCSV(const char *filepath);

/**
 * @brief Inserisce un nuovo veicolo nell'albero binario di ricerca (BST), ordinato per targa.
 *
 * Questa funzione implementa la logica di inserimento di un nuovo nodo all'interno di un albero
 * binario di ricerca, mantenendo l'ordinamento crescente in base alla **targa del veicolo**.
 *
 * Tuttavia, per rispettare la separazione dei moduli e l'incapsulamento dell'ADT `Veicolo`,
 * questa funzione **non accede direttamente ai campi della struct Veicolo**, ma delega
 * il confronto tra veicoli alla funzione `confrontaVeicoliPerTarga()` definita nel modulo
 * `managementVeicoli.c`.
 *
 * In particolare:
 * - Se l'albero è vuoto (`radice == NULL`), viene allocato un nuovo nodo contenente il veicolo;
 * - Se la targa del veicolo da inserire è **minore** di quella del nodo corrente, si procede nel sottoalbero sinistro;
 * - Se la targa è **maggiore**, si procede nel sottoalbero destro;
 * - Se le targhe sono **uguali**, l'inserimento viene ignorato (niente duplicati).
 *
 * Ownership: il BST prende possesso del puntatore `veicolo` passato e lo libererà in `deallocaAlbero()`.
 *
 * @param[in] radice Puntatore alla radice dell'albero corrente (pu' essere NULL).
 * @param[in] veicolo Veicolo da inserire (si assume valido e completo).
 *
 * @return Puntatore aggiornato alla radice dell'albero dopo l'inserimento.
 *
 * @warning La funzione non gestisce il bilanciamento dell'albero: un numero elevato
 *          di inserimenti in ordine pu' portare a una struttura degradata (lista).
 *
 * @note Il confronto tra veicoli ' completamente delegato al modulo `managementVeicoli`
 *       tramite la funzione `confrontaVeicoliPerTarga`, in accordo con l'astrazione dell'ADT.
 *
 * @see Nodo, Veicolo, confrontaVeicoliPerTarga, costruisciAlberoCSV
 */
Nodo *inserisciNodo(Nodo *radice, Veicolo *veicolo);

/**
 * @brief Inserisce un nuovo veicolo se la targa non è già presente (con messaggi a video).
 * @param radice Radice del BST.
 * @param v Veicolo da aggiungere (già acquisito/validato a monte).
 * @return Radice aggiornata del BST.
 */
Nodo *aggiungiVeicolo(Nodo *radice, Veicolo *v);

/**
 * @brief Elimina un nodo dato il suo puntatore; gestisce correttamente 0/1/2 figli.
 * @param radice Radice del BST.
 * @param daEliminare Nodo appartenente all'albero da eliminare.
 * @return Radice aggiornata.
 */
Nodo *eliminaNodo(Nodo *radice, Nodo *daEliminare);

/**
 * @brief Visita in-order e stampa i veicoli in formato tabellare.
 * @param radice Radice dell'albero.
 */
void visitaInOrdine(Nodo *radice);

/**
 * @brief Visita pre-ordine e stampa i veicoli in formato tabellare.
 * @param radice Radice dell'albero.
 */
void visitaPreOrdine(Nodo *radice);

/**
 * @brief Visita post-ordine e stampa i veicoli in formato tabellare.
 * @param radice Radice dell'albero.
 */
void visitaPostOrdine(Nodo *radice);

/**
 * @brief Verifica se un posto specifico risulta occupato nell'albero dei veicoli.
 *
 * La funzione scorre l'intero albero binario e confronta i posti assegnati
 * per verificare se un veicolo occupa il posto dato in input.
 *
 * @param radice Radice dell'albero dei veicoli.
 * @param postoRicercato Stringa che identifica il posto (formato: LNN).
 * @return true se il posto e' gia' occupato, false se e' libero.
 */
bool postoOccupato(Nodo *radice, const char *postoRicercato);

/**
 * @brief Raccoglie tutti i veicoli dell'albero in un array (visita pre-order).
 * @param radice Radice del BST.
 * @param array Array di puntatori a Veicolo (già allocato) da riempire.
 * @param indice Puntatore all'indice corrente nell'array; viene incrementato.
 */
void raccogliVeicoli(Nodo *radice, Veicolo **array, int *indice);

/**
 * @brief Conta veicoli totali e per tipologia.
 * @param[in]  radice   Radice del BST.
 * @param[out] numAuto  Numero di auto.
 * @param[out] numMoto  Numero di moto.
 * @param[out] numFurgoni Numero di furgoni.
 * @return Totale veicoli presenti.
 */
int contaVeicoli(Nodo *radice, int *numAuto, int *numMoto, int *numFurgoni);

/**
 * @brief Funzione ausiliaria ricorsiva per scorrere l'albero e aggiornare i contatori.
 *
 * @param nodo Nodo corrente da visitare.
 * @param numAuto Puntatore a intero per il conteggio delle auto.
 * @param numMoto Puntatore a intero per il conteggio delle moto.
 * @param numFurgoni Puntatore a intero per il conteggio dei furgoni.
 *
 * @return Numero di veicoli nel sottoalbero radicato in nodo.
 */
int contaVeicoliRicorsiva(Nodo *nodo, int *numAuto, int *numMoto, int *numFurgoni);

/**
 * @brief Dealloca l'intero BST (visita post-order): libera `Veicolo*` e `Nodo`.
 * @param radice Radice del BST.
 */
void deallocaAlbero(Nodo *radice);

/**
 * @brief Restituisce il puntatore al `Veicolo` contenuto nel nodo.
 * @param nodo Nodo da interrogare.
 * @return Puntatore al Veicolo oppure NULL.
 */
Veicolo *getVeicolo(Nodo *nodo);

/**
 * @brief Accessor per il figlio sinistro del nodo BST.
 *
 * Restituisce il puntatore al figlio sinistro del nodo passato. Se `nodo` è NULL,
 * restituisce NULL. È pensata per mantenere l'incapsulamento dell'ADT `Nodo` ed evitare
 * l'accesso diretto ai campi interni (es. `nodo->sinistra`) dai moduli esterni.
 *
 * @param nodo Nodo da interrogare (può essere NULL).
 * @return Puntatore al figlio sinistro oppure NULL.
 * @since Settembre 2025
 */
Nodo *getSinistra(Nodo *nodo);

/**
 * @brief Accessor per il figlio destro del nodo BST.
 *
 * Restituisce il puntatore al figlio destro del nodo passato. Se `nodo` è NULL,
 * restituisce NULL. Come `getSinistra`, consente di navigare l'albero senza accedere
 * direttamente ai campi della struct `Nodo`.
 *
 * @param nodo Nodo da interrogare (può essere NULL).
 * @return Puntatore al figlio destro oppure NULL.
 * @since Settembre 2025
 */
Nodo *getDestra(Nodo *nodo);

#endif // STRUTTURADATI_H_INCLUDED
