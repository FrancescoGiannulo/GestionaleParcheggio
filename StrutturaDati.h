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
 * L’albero è organizzato secondo la chiave primaria `targa` del veicolo. Le operazioni fornite includono:
 * - costruzione dell’albero a partire da un file CSV
 * - inserimento, ricerca, eliminazione e modifica di nodi
 * - tre modalità di visita (in-order, pre-order, post-order)
 * - conteggio per tipologia dei veicoli presenti
 * - raccolta per esportazione
 * - deallocazione sicura e completa
 *
 * Tutti i confronti tra veicoli (es. per targa o posto) sono delegati al modulo `managementVeicoli`,
 * nel pieno rispetto del paradigma ADT. Il modulo non accede mai direttamente ai campi interni della struct `Veicolo`.
 *
 * È una componente centrale dell'architettura modulare del progetto Gestionale Parcheggio.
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
 * Questa struttura è usata esclusivamente nei moduli che gestiscono la struttura dati (in particolare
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
 * esclusa l�intestazione). Ogni riga viene poi parsata attraverso `costruisciVeicoloDaRigaCSV()`,
 * e, se correttamente validata, il veicolo risultante viene inserito nell'albero mediante
 * `inserisciNodo()`.
 *
 * Dopo la costruzione dell�albero, tutta la memoria allocata per le righe CSV viene liberata
 * attraverso la funzione `liberaRigheCSV()`, anch�essa definita nel modulo I/O.
 *
 * @param[in] nomeFileCSV Percorso del file CSV da cui leggere i dati. Il file deve contenere
 *                        un�intestazione (che verr� ignorata) e una serie di righe nel formato:
 *
 * ```
 * targa,tipo,oraIngresso,posto,piano
 * ```
 *
 * @return Puntatore alla radice dell�albero BST costruito, oppure `NULL` in caso di:
 *         - file mancante o non accessibile;
 *         - file contenente solo l�intestazione o righe malformate;
 *         - errori di allocazione memoria.
 *
 * @note Questa funzione rispetta rigorosamente il principio di separazione dei moduli:
 *       - la gestione dell�I/O e della memoria � interamente delegata a `IOfun.c`;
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
 * @brief Inserisce un nuovo veicolo nell�albero binario di ricerca (BST), ordinato per targa.
 *
 * Questa funzione implementa la logica di inserimento di un nuovo nodo all'interno di un albero
 * binario di ricerca, mantenendo l'ordinamento crescente in base alla **targa del veicolo**.
 *
 * Tuttavia, per rispettare la separazione dei moduli e l�incapsulamento dell�ADT `Veicolo`,
 * questa funzione **non accede direttamente ai campi della struct Veicolo**, ma delega
 * il confronto tra veicoli alla funzione `confrontaVeicoliPerTarga()` definita nel modulo
 * `managementVeicoli.c`.
 *
 * In particolare:
 * - Se l�albero � vuoto (`radice == NULL`), viene allocato un nuovo nodo contenente il veicolo;
 * - Se la targa del veicolo da inserire � **minore** di quella del nodo corrente, si procede nel sottoalbero sinistro;
 * - Se la targa � **maggiore**, si procede nel sottoalbero destro;
 * - Se le targhe sono **uguali**, l�inserimento viene ignorato per evitare duplicati (targa come chiave primaria).
 *
 * La funzione restituisce sempre il puntatore aggiornato alla radice dell�albero (utile in caso
 * di inserimento alla radice stessa).
 *
 * @param[in] radice Puntatore alla radice dell�albero corrente (pu� essere NULL).
 * @param[in] veicolo Veicolo da inserire (si assume valido e completo).
 *
 * @return Puntatore aggiornato alla radice dell�albero dopo l�inserimento.
 *
 * @warning La funzione non gestisce il bilanciamento dell�albero: un numero elevato
 *          di inserimenti in ordine pu� portare a una struttura degradata (lista).
 *
 * @note Il confronto tra veicoli � completamente delegato al modulo `managementVeicoli`
 *       tramite la funzione `confrontaVeicoliPerTarga`, in accordo con l�astrazione dell�ADT.
 *
 * @see Nodo, Veicolo, confrontaVeicoliPerTarga, costruisciAlberoDaCSV
 */
Nodo *inserisciNodo(Nodo *radice, Veicolo veicolo);


/**
 * @brief Chiede all�utente una targa da cercare e restituisce il nodo corrispondente.
 *
 * La funzione combina:
 * - input da tastiera (targa);
 * - ricerca iterativa nell�albero BST;
 * - stampa a video del risultato (se trovato);
 * - restituzione del puntatore al nodo trovato.
 *
 * @param radice Puntatore alla radice dell�albero BST.
 * @return Puntatore al nodo contenente il veicolo, oppure NULL se non trovato.
 */
 Nodo *ricercaVeicolo(Nodo* radice);

 /**
 * @brief Acquisisce un veicolo da tastiera e lo inserisce nel BST se non � gi� presente.
 *
 * Questa funzione rappresenta la logica di aggiunta di un nuovo veicolo al parcheggio.
 * - Verifica che la targa non sia gi� presente nell�albero.
 * - Se non presente, inserisce il veicolo e aggiorna l�albero.
 *
 * @param radice Puntatore alla radice dell�albero BST.
 * @return Puntatore alla radice aggiornata dell�albero.
 */
 Nodo* aggiungiVeicolo(Nodo* radice, Veicolo v);

/**
 * @brief Elimina un veicolo dall'albero BST e registra la sua uscita.
 *
 * La funzione cerca un nodo nell'albero binario di ricerca contenente un veicolo
 * identificato dalla targa specificata. Se il veicolo è presente:
 * - ne stampa i dettagli a video,
 * - ne registra l’uscita tramite la funzione `registraUscita`,
 * - e infine lo elimina correttamente dalla struttura dati ad albero.
 *
 * La funzione gestisce tre casi principali di eliminazione:
 * - **Nodo foglia**: il nodo viene semplicemente deallocato.
 * - **Nodo con un solo figlio**: il figlio prende il posto del nodo eliminato.
 * - **Nodo con due figli**: il nodo viene sostituito con il proprio successore in-order
 *   (minimo nel sottoalbero destro) e il successore viene fisicamente rimosso.
 *
 * La funzione aggiorna il puntatore alla radice in caso il nodo eliminato sia la radice stessa.
 *
 * @param[in,out] radice Puntatore al puntatore alla radice dell’albero.
 *                       Viene aggiornato se il nodo eliminato è la radice.
 * @param[in] targa La targa del veicolo da eliminare. Deve essere una stringa valida.
 * @return Puntatore alla struttura `RegistroUscita` contenente i dettagli dell'uscita,
 *         oppure `NULL` se nessun veicolo con quella targa è stato trovato.
 *
 * @pre L'albero deve essere correttamente costruito e contenere nodi validi.
 * @pre La targa deve essere una stringa C terminata da null (`\0`) lunga al massimo 7 caratteri.
 * 
 * @post Se il veicolo viene trovato ed eliminato, la memoria associata al nodo viene deallocata.
 * @post Il chiamante è responsabile della deallocazione del puntatore `RegistroUscita*` restituito.
 *
 * @note La funzione è difensiva: se la targa non viene trovata, stampa un messaggio e restituisce NULL.
 * @note La funzione stampa sempre i dettagli del veicolo trovato e un messaggio di conferma eliminazione.
 *
 * @see registraUscita, costruisciVeicoloDaTarga, confrontaVeicoliPerTarga, stampaVeicolo
 */
 RegistroUscita* eliminaVeicolo(Nodo** radice, const char* targa);

 /**
 * @brief Esegue una visita in ordine (in-order) dell�albero binario di ricerca.
 *
 * Questa funzione visita ricorsivamente l�albero secondo la strategia in-order:
 * - visita il sottoalbero sinistro;
 * - elabora (stampa) il nodo corrente;
 * - visita il sottoalbero destro.
 *
 * L�ordine in cui i veicoli vengono stampati corrisponde all�ordinamento crescente
 * della chiave di confronto (tipicamente la targa del veicolo). Questo rende
 * la visita in-order ideale per ottenere una stampa ordinata dei dati nel BST.
 *
 * @param radice Puntatore alla radice dell�albero binario di ricerca.
 */
void visitaInOrdine(Nodo* radice);

/**
 * @brief Esegue una visita in pre-ordine (pre-order) dell�albero binario di ricerca.
 *
 * Questa funzione visita ricorsivamente l�albero secondo la strategia pre-order:
 * - elabora (stampa) il nodo corrente;
 * - visita il sottoalbero sinistro;
 * - visita il sottoalbero destro.
 *
 * La visita pre-order � utile, ad esempio, per esportare l�albero in una sequenza
 * che possa essere successivamente ricostruita. Fornisce anche una panoramica immediata
 * della struttura dell�albero partendo dalla radice.
 *
 * @param radice Puntatore alla radice dell�albero binario di ricerca.
 */
void visitaPreOrdine(Nodo* radice);

/**
 * @brief Esegue una visita in post-ordine (post-order) dell�albero binario di ricerca.
 *
 * Questa funzione visita ricorsivamente l�albero secondo la strategia post-order:
 * - visita il sottoalbero sinistro;
 * - visita il sottoalbero destro;
 * - elabora (stampa) il nodo corrente.
 *
 * La visita post-order � particolarmente indicata quando si vuole
 * deallocare l�intero albero in modo sicuro, oppure quando si devono
 * gestire operazioni dipendenti dai figli (es. valutazioni ricorsive).
 *
 * @param radice Puntatore alla radice dell�albero binario di ricerca.
 */
void visitaPostOrdine(Nodo* radice);

/**
 * @brief Verifica se un posto specifico risulta occupato nell'albero dei veicoli.
 *
 * La funzione scorre l'intero albero binario e confronta i posti assegnati
 * per verificare se un veicolo occupa il posto dato in input.
 *
 * @param radice Radice dell'albero dei veicoli.
 * @param postoRicercato Stringa che identifica il posto (formato: LNN).
 * @return true se il posto è già occupato, false se è libero.
 */
bool postoOccupato(Nodo* radice, const char* postoRicercato);

/**
 * @brief Raccoglie ricorsivamente tutti i veicoli nell'albero in un array.
 *
 * @param radice Puntatore alla radice del BST.
 * @param array Array di puntatori a Veicolo da riempire.
 * @param indice Puntatore all'indice corrente dell'array.
 */
void raccogliVeicoli(Nodo* radice, Veicolo** array, int* indice);

/**
 * @brief Conta il numero totale di veicoli presenti nell'albero e classifica il totale per tipo.
 *
 * Questa funzione effettua una visita ricorsiva dell'albero binario di ricerca, partendo dalla radice,
 * incrementando i contatori forniti per ogni veicolo incontrato in base al tipo: auto, moto o furgone.
 * Utilizza le funzioni isAuto, isMoto, isFurgone definite nel modulo managementVeicoli.c, garantendo
 * il rispetto dell'astrazione del tipo di dato (ADT).
 *
 * La funzione è progettata in modo difensivo: controlla la validità dei puntatori prima di procedere.
 *
 * @param[in] radice Puntatore alla radice dell'albero dei veicoli.
 * @param[out] numAuto Puntatore a intero per il conteggio delle auto.
 * @param[out] numMoto Puntatore a intero per il conteggio delle moto.
 * @param[out] numFurgoni Puntatore a intero per il conteggio dei furgoni.
 *
 * @return Il numero totale di veicoli presenti nell'albero.
 */
int contaVeicoli(Nodo* radice, int* numAuto, int* numMoto, int* numFurgoni);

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
int contaVeicoliRicorsiva(Nodo* nodo, int* numAuto, int* numMoto, int* numFurgoni);

/**
 * @brief Dealloca ricorsivamente l'intero albero binario di veicoli.
 *
 * Libera tutta la memoria dinamica associata all'albero, inclusi i veicoli e i nodi.
 *
 * @param radice Puntatore alla radice dell'albero.
 */
void deallocaAlbero(Nodo* radice);

/**
 * @brief Modifica un veicolo presente nell'albero richiedendo all'utente di inserire nuovamente i dati.
 *
 * La funzione prende un nodo dell'albero contenente un veicolo, richiede un nuovo veicolo tramite
 * inserimento interattivo da tastiera, elimina il vecchio veicolo e reinserisce quello aggiornato.
 *
 * @param radice Puntatore alla radice dell'albero.
 * @param nodo Nodo contenente il veicolo da modificare.
 * @return La nuova radice dell'albero (in caso il nodo modificato cambi posizione).
 */
Nodo* modificaVeicolo(Nodo* radice, Nodo* nodo);

/**
 * @brief Elimina un nodo dall'albero BST in modo ausiliario, senza aggiornare il registro delle uscite.
 *
 * Questa funzione ausiliaria rimuove un nodo dall'albero binario di ricerca (BST) cercando il nodo tramite
 * la targa del veicolo. A differenza della funzione principale `eliminaVeicolo`, questa funzione non produce
 * alcuna voce nel registro delle uscite, in quanto è pensata per operazioni interne al sistema, come ad esempio
 * il reinserimento di un veicolo modificato. 
 *
 * È progettata per uso interno e non ha effetti collaterali esterni, rispettando così la separazione tra 
 * funzionalità di dominio e ausiliarie.
 *
 * @param radice Puntatore alla radice dell'albero.
 * @param v Puntatore al veicolo da eliminare (identificato univocamente dalla targa).
 * @return Puntatore alla nuova radice dell'albero dopo l'eliminazione.
 */
Nodo* eliminaNodoAUX(Nodo* radice, const Veicolo* v);
#endif // STRUTTURADATI_H_INCLUDED

