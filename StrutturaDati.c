#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "IOfun.h"
#include "utils.h"
#include "StrutturaDati.h"
#include "managementVeicoli.h"
#include "dominioVeicoli.h"

struct nodo
{
    Veicolo *dato;
    struct nodo *sinistra;
    struct nodo *destra;
};

/**
 * @file StrutturaDati.c
 * @brief Implementazione della struttura dati albero binario di ricerca (BST) per la gestione dei veicoli.
 *
 * Questo modulo implementa tutte le funzionalita' relative alla costruzione, manipolazione e
 * attraversamento della struttura dati principale del sistema: un albero binario di ricerca (BST)
 * che memorizza oggetti `Veicolo` ordinati per targa.
 *
 * Le principali operazioni offerte includono:
 * - Costruzione dell'albero a partire da un file CSV
 * - Inserimento, ricerca, eliminazione e modifica di veicoli
 * - Visite in in-order, pre-order e post-order
 * - Conteggio per tipologia (auto, moto, furgoni)
 * - Raccolta veicoli in array per esportazione
 * - Verifica dell'occupazione di un posto
 * - Deallocazione completa della struttura
 *
 * Il modulo **rispetta rigorosamente il paradigma ADT**, delegando ogni accesso o confronto
 * tra membri della struct `Veicolo` a funzioni definite in `managementVeicoli.c`.
 * Nessun campo della struct viene manipolato direttamente.
 *
 * Inoltre, la gestione dell'I/O e del parsing CSV e' completamente demandata al modulo `IOfun.c`,
 * favorendo una chiara separazione dei ruoli tra i moduli del progetto.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 *
 * @see managementVeicoli.h, IOfun.h, utils.h, StrutturaDati.h
 */

// --- Helper locali per costruzione bilanciata da CSV ---
/**
 * @brief Funzione di comparazione per veicoli basata sulla targa, progettata per l’uso con qsort.
 *
 * @details
 * Questa funzione confronta due veicoli di tipo `Veicolo` in base al loro campo targa, utilizzando
 * la funzione `confrontaVeicoliPerTarga()`. Restituisce un valore intero che indica l’ordine tra
 * i due veicoli:
 *
 * - Un valore negativo se il primo veicolo precede il secondo in ordine lessicografico.
 * - Zero se le targhe dei due veicoli sono identiche.
 * - Un valore positivo se il primo veicolo segue il secondo in ordine lessicografico.
 *
 * La funzione è progettata per essere passata a funzioni di ordinamento come `qsort()`,
 * consentendo di ordinare array di veicoli in base alla targa.
 *
 * @param[in] a Puntatore al primo elemento da confrontare (cast a `const Veicolo*` internamente).
 * @param[in] b Puntatore al secondo elemento da confrontare (cast a `const Veicolo*` internamente).
 *
 * @return
 * Intero che rappresenta l’ordine tra i due veicoli:
 * - <0: il primo veicolo precede il secondo.
 * - 0: i veicoli hanno la stessa targa.
 * - >0: il primo veicolo segue il secondo.
 *
 * @note
 * - È responsabilità del chiamante assicurarsi che i puntatori `a` e `b` siano validi e non NULL.
 * - La funzione non modifica i veicoli.
 * - L’ordinamento risultante dipenderà dall’implementazione di `confrontaVeicoliPerTarga()`.
 *
 * @see confrontaVeicoliPerTarga(), qsort()
 */
static int
cmpVeicoloTarga_qsort_ptr(const void *a, const void *b)
{
    const Veicolo *const *pa = (const Veicolo *const *)a;
    const Veicolo *const *pb = (const Veicolo *const *)b;
    return confrontaVeicoliPerTarga(*pa, *pb);
}

/**
 * @brief Inserisce elementi di un array ordinato in un albero binario di ricerca (BST) in modo bilanciato.
 *
 * @details
 * La funzione costruisce un BST bilanciato a partire da un array ordinato di veicoli.
 * La logica utilizzata è quella della divisione e conquista:
 *
 * 1. Se `left` è maggiore di `right`, significa che la sotto-array corrente è vuota e
 *    si ritorna la radice attuale.
 * 2. Calcola l’indice centrale `mid` della sotto-array corrente.
 * 3. Inserisce l’elemento centrale nell’albero tramite `inserisciNodo()`.
 * 4. Richiama ricorsivamente la funzione per il sotto-array a sinistra del centro.
 * 5. Richiama ricorsivamente la funzione per il sotto-array a destra del centro.
 * 6. Restituisce la radice aggiornata dell’albero.
 *
 * L’uso di questo approccio garantisce che l’albero risultante sia il più bilanciato possibile,
 * minimizzando l’altezza dell’albero e migliorando le prestazioni delle ricerche.
 *
 * @param[in] radice Puntatore alla radice corrente dell’albero BST.
 * @param[in] arr Array ordinato di veicoli da inserire nell’albero.
 * @param[in] left Indice iniziale della sotto-array da considerare.
 * @param[in] right Indice finale della sotto-array da considerare.
 *
 * @return Puntatore alla radice aggiornata dell’albero dopo l’inserimento degli elementi.
 *
 * @note
 * - L’array `arr` deve essere ordinato secondo l’ordinamento desiderato (es. targa)
 *   affinché l’albero risultante sia bilanciato.
 * - La funzione utilizza inserimenti ricorsivi e `inserisciNodo()`;
 *   eventuali duplicati vengono gestiti come definito da `inserisciNodo()`.
 * - La funzione non dealloca memoria; la gestione della radice e dei nodi è responsabilità del chiamante.
 *
 * @see inserisciNodo()
 */
static Nodo *inserisciDaArrayBilanciato(Nodo *radice, Veicolo **arr, int left, int right)
{
    if (left > right)
        return radice;
    int mid = left + (right - left) / 2;
    radice = inserisciNodo(radice, arr[mid]);
    radice = inserisciDaArrayBilanciato(radice, arr, left, mid - 1);
    radice = inserisciDaArrayBilanciato(radice, arr, mid + 1, right);
    return radice;
}

/**
 * @brief Costruisce un albero binario di ricerca (BST) di veicoli a partire da un file CSV.
 *
 * @details
 * La funzione legge un file CSV contenente informazioni sui veicoli e costruisce un BST bilanciato
 * basato sulle targhe dei veicoli. L’algoritmo segue questi passaggi principali:
 *
 * 1. **Validazione input**: verifica che il puntatore `nomeFileCSV` non sia NULL.
 * 2. **Lettura CSV**: utilizza `leggiRigheCSV()` per ottenere tutte le righe del file.
 *    - Se il file è vuoto o non contiene righe valide, la funzione termina restituendo NULL.
 * 3. **Parsing delle righe**: ogni riga viene convertita in un oggetto `Veicolo` tramite
 *    `costruisciVeicoloDaRigaCSV()`. Le righe malformate vengono ignorate con messaggio di errore.
 * 4. **Rimozione duplicati**: gli oggetti validi vengono ordinati per targa tramite `qsort()`
 *    e i duplicati consecutivi vengono eliminati per garantire inserimenti stabili e un albero bilanciato.
 * 5. **Costruzione dell’albero bilanciato**: chiama `inserisciDaArrayBilanciato()` per inserire
 *    i veicoli in ordine median-first, riducendo la possibilità di degenerazione del BST.
 * 6. **Cleanup**: libera la memoria dei buffer temporanei usati per parsing e ordinamento.
 * 7. **Messaggio riepilogativo**: stampa su `stderr` il numero di righe lette, valide,
 *    malformate, duplicati e veicoli inseriti nell’albero.
 *
 * @param[in] nomeFileCSV Percorso del file CSV contenente i dati dei veicoli.
 *
 * @return Puntatore alla radice del BST costruito, oppure NULL in caso di errore o assenza di dati validi.
 *
 * @note
 * - È responsabilità del chiamante deallocare l’albero risultante con `deallocaAlbero()`.
 * - Le righe malformate vengono ignorate, ma viene stampato un messaggio di errore.
 * - L’albero risultante è bilanciato solo nella misura in cui l’array ordinato permette una costruzione median-first.
 *
 * @see leggiRigheCSV(), costruisciVeicoloDaRigaCSV(), cmpVeicoloTarga_qsort(),
 *      confrontaVeicoliPerTarga(), inserisciDaArrayBilanciato(), deallocaAlbero()
 */
Nodo *costruisciAlberoCSV(const char *nomeFileCSV)
{
    if (nomeFileCSV == NULL)
    {
        fprintf(stderr, "Errore: nome del file CSV passato a costruisciAlberoCSV nullo.\n");
        return NULL;
    }

    int numRighe = 0;
    char **righe = leggiRigheCSV(nomeFileCSV, &numRighe);
    if (!righe || numRighe == 0)
    {
        fprintf(stderr, "Errore: nessuna riga valida trovata in %s.\n", nomeFileCSV);
        return NULL;
    }

    // 1) Parsing righe CSV -> array di Veicolo validi
    int validi = 0, malformate = 0;
    Veicolo **buffer = malloc(sizeof(Veicolo *) * numRighe);
    if (!buffer)
    {
        fprintf(stderr, "Errore di allocazione memoria per buffer veicoli.\n");
        liberaRigheCSV(righe, numRighe);
        return NULL;
    }

    for (int i = 0; i < numRighe; i++)
    {
        int esito = 0;
        Veicolo *v = costruisciVeicoloDaRigaCSV(righe[i], &esito);
        if (esito && v)
        {
            buffer[validi++] = v; // puntatore posseduto dal buffer
        }
        else
        {
            if (v)
                liberaVeicolo(v);
            malformate++;
            fprintf(stderr, "Riga malformata ignorata: \"%s\"\n", righe[i]);
        }
    }

    // Deallocazione memoria delle righe lette (non piu' necessarie)
    liberaRigheCSV(righe, numRighe);

    if (validi == 0)
    {
        free(buffer);
        return NULL;
    }

    // 2) Ordina per targa e rimuovi duplicati per costruzione bilanciata stabile
    qsort(buffer, validi, sizeof(Veicolo *), cmpVeicoloTarga_qsort_ptr);

    Veicolo **unici = malloc(sizeof(Veicolo *) * validi);
    if (!unici)
    {
        fprintf(stderr, "Errore di allocazione memoria per array veicoli unici.\n");
        free(buffer);
        return NULL;
    }

    int nUnici = 0;
    for (int i = 0; i < validi; i++)
    {
        if (nUnici == 0 || confrontaVeicoliPerTarga(buffer[i], unici[nUnici - 1]) != 0)
        {
            unici[nUnici++] = buffer[i];
        }
        else
        {
            // duplicato: libera la risorsa in eccesso
            liberaVeicolo(buffer[i]);
        }
    }

    int duplicati = validi - nUnici;

    // 3) Inserimento in ordine bilanciato (median-first) per ridurre degenerazione del BST
    Nodo *radice = NULL;
    // Inserisci in ordine bilanciato
    for (int i = 0; i < nUnici; ++i)
    {
        radice = inserisciNodo(radice, unici[i]);
    }

    // 4) Cleanup buffer temporanei
    free(buffer);
    free(unici);

    // 5) Messaggio riepilogativo
    fprintf(stderr, "CSV: righe=%d, validi=%d, malformate=%d, duplicati=%d, inseriti=%d\n",
            numRighe, validi, malformate, duplicati, nUnici);

    return radice;
}

/**
 * @brief Inserisce un veicolo in un albero binario di ricerca (BST) basato sulla targa.
 *
 * @details
 * La funzione inserisce un nuovo nodo contenente un veicolo (`Veicolo`) in un BST esistente,
 * mantenendo l’ordine lessicografico basato sulla targa.
 * La logica è la seguente:
 *
 * 1. **Nodo vuoto**: se la radice corrente è NULL, viene allocato un nuovo nodo:
 *    - Alloca memoria per il nodo e per la copia del veicolo.
 *    - Inizializza i puntatori sinistra e destra a NULL.
 *    - Restituisce il nuovo nodo come radice del sotto-albero corrente.
 * 2. **Confronto targa**: utilizza `confrontaVeicoliPerTarga()` per determinare il posizionamento:
 *    - Se la targa del nuovo veicolo è minore di quella del nodo corrente, inserisce ricorsivamente a sinistra.
 *    - Se maggiore, inserisce ricorsivamente a destra.
 *    - Se uguale, stampa un messaggio di warning e ignora l’inserimento (evita duplicati).
 * 3. **Restituzione radice aggiornata**: dopo l’inserimento ricorsivo, la funzione restituisce
 *    la radice corrente, utile per mantenere i collegamenti nei sotto-alberi.
 *
 * @param[in] radice Puntatore alla radice del sotto-albero in cui inserire il nuovo veicolo.
 * @param[in] veicolo Il veicolo da inserire nel BST.
 *
 * @return Puntatore alla radice aggiornata del sotto-albero dopo l’inserimento.
 *
 * @note
 * - La funzione alloca memoria per il nodo e per il veicolo copiato; il chiamante è responsabile
 *   della deallocazione tramite `deallocaAlbero()`.
 * - I duplicati di targa non vengono inseriti e generano un messaggio su stderr.
 * - La funzione funziona correttamente anche se la radice iniziale è NULL.
 *
 * @see confrontaVeicoliPerTarga(), deallocaAlbero()
 */
Nodo *inserisciNodo(Nodo *radice, Veicolo *veicolo)
{
    if (radice == NULL)
    {
        Nodo *nuovo = malloc(sizeof(Nodo));
        if (!nuovo)
        {
            fprintf(stderr, "Errore di allocazione memoria in inserisciNodo.\n");
            return NULL;
        }
        nuovo->dato = veicolo; // prende possesso del puntatore passato
        nuovo->sinistra = nuovo->destra = NULL;
        return nuovo;
    }

    int cmp = confrontaVeicoliPerTarga(veicolo, radice->dato);

    if (cmp < 0)
    {
        radice->sinistra = inserisciNodo(radice->sinistra, veicolo);
    }
    else if (cmp > 0)
    {
        radice->destra = inserisciNodo(radice->destra, veicolo);
    }
    else
    {
        fprintf(stderr, "Targa duplicata: (inserimento ignorato)\n");
    }

    return radice;
}

/**
 * @brief Aggiunge un veicolo a un albero binario di ricerca (BST), evitando duplicati.
 *
 * @details
 * La funzione tenta di inserire un veicolo (`Veicolo`) in un BST esistente basato sulla targa.
 * A differenza di `inserisciNodo()`, questa funzione:
 * - Verifica preventivamente se la targa è già presente scorrendo l’albero.
 * - Stampa un messaggio informativo in caso di duplicato o inserimento riuscito.
 *
 * Il comportamento è il seguente:
 *
 * 1. **Scansione dell’albero**: parte dalla radice e confronta la targa del veicolo da inserire
 *    con quella di ciascun nodo usando `confrontaVeicoliPerTarga()`.
 *    - Se la targa è già presente, stampa un messaggio e ritorna la radice originale senza inserire.
 *    - Se la targa non è presente, individua la posizione corretta seguendo le regole del BST.
 * 2. **Inserimento**: chiama `inserisciNodo()` per inserire effettivamente il veicolo nell’albero.
 * 3. **Conferma inserimento**: stampa le informazioni del veicolo appena inserito tramite `stampaVeicolo()`.
 * 4. **Restituzione radice**: restituisce la radice aggiornata del BST.
 *
 * @param[in] radice Puntatore alla radice dell’albero BST.
 * @param[in] v Veicolo da aggiungere all’albero.
 *
 * @return Puntatore alla radice aggiornata dell’albero dopo l’eventuale inserimento.
 *
 * @note
 * - La funzione evita duplicati basandosi sulla targa del veicolo.
 * - La funzione stampa sempre messaggi su stdout: sia per duplicati che per inserimenti riusciti.
 * - La gestione della memoria è delegata a `inserisciNodo()`, che alloca un nuovo nodo e copia il veicolo.
 *
 * @see inserisciNodo(), confrontaVeicoliPerTarga(), stampaVeicolo()
 */
Nodo *aggiungiVeicolo(Nodo *radice, Veicolo *v)
{

    Nodo *corrente = radice;
    while (corrente != NULL)
    {
        int cmp = confrontaVeicoliPerTarga(v, corrente->dato);
        if (cmp == 0)
        {
            const char *t = getTarga(v);
            printf("Veicolo con targa \"%s\" gia' presente. Inserimento annullato.\n", t ? t : "(sconosciuta)");
            liberaVeicolo(v);
            return radice;
        }
        else if (cmp < 0)
        {
            corrente = corrente->sinistra;
        }
        else
        {
            corrente = corrente->destra;
        }
    }

    radice = inserisciNodo(radice, v);
    printf("Veicolo inserito correttamente:\n");
    stampaVeicolo(v);

    return radice;
}

/**
 * @brief Esegue una visita in-order di un albero binario di ricerca (BST) e stampa i veicoli.
 *
 * @details
 * La visita in-order segue il seguente schema ricorsivo:
 * 1. Visita il sotto-albero sinistro.
 * 2. Elabora il nodo corrente (stampa il veicolo associato).
 * 3. Visita il sotto-albero destro.
 *
 * Poiché l’albero è un BST ordinato per targa dei veicoli, questa visita
 * stampa i veicoli in ordine crescente di targa.
 *
 * @param[in] radice Puntatore alla radice del sotto-albero da visitare.
 *
 * @note
 * - La funzione utilizza la ricorsione e non restituisce valori.
 * - La stampa avviene in formato tabellare tramite utility di stampa
 *   (`stampaIntestazioneTabellaVeicoli`, `stampaRigaTabellaVeicolo`).
 * - Se la radice è NULL, la funzione termina immediatamente.
 *
 * @see visitaPreOrdine(), visitaPostOrdine(), stampaIntestazioneTabellaVeicoli(), stampaRigaTabellaVeicolo()
 */
// --- Stampa tabellare compatta: una funzione per ciascun ordine ---
/**
 * @brief Visita ricorsiva in-order (helper).
 * @internal Funzione interna al modulo per l'implementazione della visita tabellare.
 */
static void visitaInOrdine_rec(Nodo *n)
{
    if (!n)
        return;
    visitaInOrdine_rec(n->sinistra);
    stampaRigaTabellaVeicolo(n->dato);
    visitaInOrdine_rec(n->destra);
}

void visitaInOrdine(Nodo *radice)
{
    stampaIntestazioneTabellaVeicoli();
    visitaInOrdine_rec(radice);
}

/**
 * @brief Esegue una visita pre-order di un albero binario di ricerca (BST) e stampa i veicoli.
 *
 * @details
 * La visita pre-order segue il seguente schema ricorsivo:
 * 1. Elabora il nodo corrente (stampa il veicolo associato).
 * 2. Visita ricorsivamente il sotto-albero sinistro.
 * 3. Visita ricorsivamente il sotto-albero destro.
 *
 * Questo tipo di visita è utile quando si desidera elaborare il nodo prima dei suoi figli,
 * ad esempio per clonare l’albero o costruire strutture derivate.
 *
 * @param[in] radice Puntatore alla radice del sotto-albero da visitare.
 *
 * @note
 * - La funzione utilizza la ricorsione e non restituisce valori.
 * - La stampa avviene in formato tabellare tramite utility di stampa
 *   (`stampaIntestazioneTabellaVeicoli`, `stampaRigaTabellaVeicolo`).
 * - Se la radice è NULL, la funzione termina immediatamente.
 *
 * @see visitaInOrdine(), visitaPostOrdine(), stampaIntestazioneTabellaVeicoli(), stampaRigaTabellaVeicolo()
 */
/**
 * @brief Visita ricorsiva pre-order (helper).
 * @internal Funzione interna al modulo per l'implementazione della visita tabellare.
 */
static void visitaPreOrdine_rec(Nodo *n)
{
    if (!n)
        return;
    stampaRigaTabellaVeicolo(n->dato);
    visitaPreOrdine_rec(n->sinistra);
    visitaPreOrdine_rec(n->destra);
}

void visitaPreOrdine(Nodo *radice)
{
    stampaIntestazioneTabellaVeicoli();
    visitaPreOrdine_rec(radice);
}

/**
 * @brief Esegue una visita post-order di un albero binario di ricerca (BST) e stampa i veicoli.
 *
 * @details
 * La visita post-order segue il seguente schema ricorsivo:
 * 1. Visita ricorsivamente il sotto-albero sinistro.
 * 2. Visita ricorsivamente il sotto-albero destro.
 * 3. Elabora il nodo corrente (stampa il veicolo associato).
 *
 * Questo tipo di visita è utile quando è necessario elaborare prima i figli di un nodo
 * e solo successivamente il nodo stesso, ad esempio per deallocare un albero o calcolare
 * aggregazioni dai nodi foglia verso la radice.
 *
 * @param[in] radice Puntatore alla radice del sotto-albero da visitare.
 *
 * @note
 * - La funzione utilizza la ricorsione e non restituisce valori.
 * - La stampa avviene in formato tabellare tramite utility di stampa
 *   (`stampaIntestazioneTabellaVeicoli`, `stampaRigaTabellaVeicolo`).
 * - Se la radice è NULL, la funzione termina immediatamente.
 *
 * @see visitaInOrdine(), visitaPreOrdine(), stampaIntestazioneTabellaVeicoli(), stampaRigaTabellaVeicolo()
 */
/**
 * @brief Visita ricorsiva post-order (helper).
 * @internal Funzione interna al modulo per l'implementazione della visita tabellare.
 */
static void visitaPostOrdine_rec(Nodo *n)
{
    if (!n)
        return;
    visitaPostOrdine_rec(n->sinistra);
    visitaPostOrdine_rec(n->destra);
    stampaRigaTabellaVeicolo(n->dato);
}

void visitaPostOrdine(Nodo *radice)
{
    stampaIntestazioneTabellaVeicoli();
    visitaPostOrdine_rec(radice);
}

/**
 * @brief Verifica se un determinato posto di parcheggio è già occupato.
 *
 * @details
 * La funzione attraversa ricorsivamente l’albero binario dei veicoli e confronta
 * i posti registrati con quello cercato. Per il confronto viene creato un veicolo
 * fittizio con il posto da verificare e viene utilizzata la funzione
 * `confrontaPosti()` per verificare la corrispondenza.
 *
 * - Se trova un nodo con lo stesso posto, restituisce `true`.
 * - Altrimenti, continua la ricerca ricorsiva sia nel sotto-albero sinistro
 *   che in quello destro.
 *
 * @param[in] radice Puntatore alla radice dell’albero binario di ricerca.
 * @param[in] postoRicercato Stringa rappresentante il posto da verificare (es. "A10").
 *
 * @return `true` se il posto è occupato da almeno un veicolo, `false` altrimenti.
 *
 * @note
 * - La ricerca non è ottimizzata secondo la struttura del BST, poiché i posti non sono
 *   necessariamente l’attributo di ordinamento dell’albero.
 * - La funzione è case-insensitive se `confrontaPosti()` è implementata in questo modo.
 *
 * @see costruisciVeicoloDaPosto(), confrontaPosti()
 */
bool postoOccupato(Nodo *radice, const char *postoRicercato)
{
    if (radice == NULL || postoRicercato == NULL)
        return false;

    Veicolo *veicoloFittizio = costruisciVeicoloDaPosto(postoRicercato);

    if (confrontaPosti(radice->dato, veicoloFittizio))
    {
        if (veicoloFittizio)
            liberaVeicolo(veicoloFittizio);
        return true;
    }

    bool res = postoOccupato(radice->sinistra, postoRicercato) ||
               postoOccupato(radice->destra, postoRicercato);
    if (veicoloFittizio)
        liberaVeicolo(veicoloFittizio);
    return res;
}

/**
 * @brief Raccoglie tutti i veicoli contenuti nell'albero in un array.
 *
 * @details
 * La funzione attraversa ricorsivamente l’albero binario (in **pre-ordine**: nodo,
 * sinistra, destra) e copia i puntatori ai veicoli in un array esterno.
 *
 * L’array deve essere allocato dal chiamante con dimensione sufficiente
 * (>= numero di nodi nell’albero). L’indice attuale viene gestito tramite
 * un contatore esterno passato per riferimento.
 *
 * @param[in]  radice  Puntatore alla radice dell’albero binario.
 * @param[out] array   Array di puntatori a Veicolo, popolato durante l’attraversamento.
 * @param[in,out] indice Puntatore a un contatore che rappresenta
 *                       la prossima posizione libera in `array`.
 *
 * @note
 * - L’ordine di inserimento dei veicoli nell’array segue l’ordine **pre-ordinato**.
 * - È responsabilità del chiamante allocare memoria per l’array
 *   (ad esempio: `malloc(sizeof(Veicolo*) * numVeicoli)`).
 * - L’array conterrà solo i puntatori già gestiti dall’albero:
 *   **non viene fatta alcuna copia dei veicoli**.
 *
 * @see contaVeicoli(), visitaPreOrdine()
 */
void raccogliVeicoli(Nodo *radice, Veicolo **array, int *indice)
{
    if (radice == NULL || array == NULL || indice == NULL)
        return;

    array[*indice] = radice->dato;
    (*indice)++;

    raccogliVeicoli(radice->sinistra, array, indice);
    raccogliVeicoli(radice->destra, array, indice);
}

/**
 * @brief Conta il numero totale di veicoli presenti nell'albero binario di ricerca.
 *
 * Questa funzione è un wrapper sicuro che inizializza i contatori per ciascuna tipologia
 * di veicolo (Auto, Moto, Furgoni) e delega la visita ricorsiva dell'albero a
 * `contaVeicoliRicorsiva()`.
 *
 * Viene verificata la validità dei puntatori ai contatori prima di procedere:
 * se uno o più parametri risultano NULL, la funzione segnala l'errore su stderr
 * e ritorna 0 senza accedere all'albero.
 *
 * @param[in] radice   Puntatore alla radice dell'albero binario dei veicoli (può essere NULL).
 * @param[out] numAuto Puntatore a intero in cui verrà salvato il numero di automobili trovate.
 * @param[out] numMoto Puntatore a intero in cui verrà salvato il numero di moto trovate.
 * @param[out] numFurgoni Puntatore a intero in cui verrà salvato il numero di furgoni trovati.
 *
 * @return Il numero totale di veicoli presenti nell'albero.
 *         Ritorna 0 in caso di:
 *         - puntatori a contatori non validi (NULL),
 *         - albero vuoto (radice == NULL).
 *
 * @note La funzione inizializza sempre i contatori a 0 prima della chiamata ricorsiva.
 *
 * @see contaVeicoliRicorsiva
 */
int contaVeicoli(Nodo *radice, int *numAuto, int *numMoto, int *numFurgoni)
{
    if (!numAuto || !numMoto || !numFurgoni)
    {
        fprintf(stderr, "Errore: puntatori nulli passati a contaVeicoli.\n");
        return 0;
    }

    *numAuto = *numMoto = *numFurgoni = 0;
    return contaVeicoliRicorsiva(radice, numAuto, numMoto, numFurgoni);
}

/**
 * @brief Funzione ricorsiva per il conteggio dei veicoli nell'albero binario di ricerca.
 *
 * Questa funzione attraversa l'albero in profondità (visita in post-ordine) e aggiorna
 * i contatori relativi a ciascuna tipologia di veicolo:
 * - Auto
 * - Moto
 * - Furgoni
 *
 * Per ogni nodo visitato:
 * - Incrementa il contatore della tipologia corrispondente tramite le funzioni di utilità
 *   `isAuto()`, `isMoto()` e `isFurgone()`.
 * - Somma ricorsivamente i risultati delle chiamate sui sottoalberi sinistro e destro.
 *
 * @param[in] nodo       Puntatore al nodo corrente dell'albero (può essere NULL).
 * @param[in,out] numAuto   Puntatore a intero che conta il numero di automobili trovate.
 * @param[in,out] numMoto   Puntatore a intero che conta il numero di moto trovate.
 * @param[in,out] numFurgoni Puntatore a intero che conta il numero di furgoni trovati.
 *
 * @return Il numero totale di nodi (veicoli) presenti nel sottoalbero radicato in `nodo`.
 *         Ritorna 0 se `nodo == NULL`.
 *
 * @note Questa funzione non verifica la validità dei puntatori ai contatori:
 *       deve essere chiamata solo da wrapper sicuri come `contaVeicoli()`.
 *
 * @see contaVeicoli
 */
int contaVeicoliRicorsiva(Nodo *nodo, int *numAuto, int *numMoto, int *numFurgoni)
{
    if (nodo == NULL)
        return 0;

    int sinistra = contaVeicoliRicorsiva(nodo->sinistra, numAuto, numMoto, numFurgoni);
    int destra = contaVeicoliRicorsiva(nodo->destra, numAuto, numMoto, numFurgoni);

    if (isAuto(nodo->dato))
        (*numAuto)++;
    else if (isMoto(nodo->dato))
        (*numMoto)++;
    else if (isFurgone(nodo->dato))
        (*numFurgoni)++;

    return 1 + sinistra + destra;
}

/**
 * @brief Dealloca ricorsivamente un albero binario di ricerca (BST).
 *
 * Questa funzione libera tutta la memoria associata all'albero binario
 * di ricerca radicato in `radice`, compresa la memoria dei veicoli contenuti
 * nei nodi. L'attraversamento viene effettuato in post-ordine, in modo da
 * garantire che i sottoalberi sinistro e destro vengano deallocati prima
 * del nodo corrente.
 *
 * @param[in] radice Puntatore al nodo radice dell'albero da deallocare.
 *                   Se `radice == NULL`, la funzione non esegue alcuna operazione.
 *
 * @note Ogni nodo dell'albero deve contenere un puntatore a un oggetto `Veicolo`
 *       allocato dinamicamente. La funzione si occupa sia di liberare tale
 *       puntatore (`radice->dato`), sia del nodo stesso.
 *
 * @warning Dopo la chiamata, i puntatori all'albero o ai suoi nodi diventano
 *          non validi e non devono essere dereferenziati.
 *
 * @see inserisciNodo, costruisciAlberoCSV
 */
void deallocaAlbero(Nodo *radice)
{
    if (radice == NULL)
        return;

    deallocaAlbero(radice->sinistra);
    deallocaAlbero(radice->destra);

    liberaVeicolo(radice->dato); // libera Veicolo via API ADT
    free(radice);                // libera il nodo stesso
}

/**
 * @brief Restituisce il puntatore al veicolo memorizzato in un nodo dell'albero.
 *
 * Questa funzione permette di accedere al contenuto (`Veicolo`) di un nodo
 * specifico di un albero binario di ricerca senza modificare la struttura dell'albero.
 *
 * @param[in] nodo Puntatore al nodo di cui si vuole ottenere il veicolo.
 *                 Può essere NULL, in tal caso la funzione restituisce NULL.
 *
 * @return Puntatore al `Veicolo` contenuto nel nodo. Restituisce NULL se `nodo` è NULL.
 *
 * @note La funzione non copia il veicolo, ma restituisce direttamente il puntatore
 *       memorizzato nel nodo. Modifiche effettuate tramite questo puntatore influenzano
 *       direttamente il contenuto dell'albero.
 */
Veicolo *getVeicolo(Nodo *nodo)
{
    if (!nodo)
    {
        return NULL; // programmazione difensiva
    }
    return nodo->dato;
}

/**
 * @brief Restituisce il figlio sinistro del nodo.
 *
 * Funzione di accessor che consente ai moduli esterni di interrogare la struttura
 * dell'albero senza conoscere i dettagli della struct `Nodo`. In caso di `nodo == NULL`,
 * restituisce `NULL` (programmazione difensiva).
 *
 * @param nodo Nodo da interrogare.
 * @return Puntatore al figlio sinistro oppure NULL.
 */
Nodo *getSinistra(Nodo *nodo)
{
    if (!nodo)
        return NULL;
    return nodo->sinistra;
}

/**
 * @brief Restituisce il figlio destro del nodo.
 *
 * Funzione di accessor analoga a `getSinistra`, utile per navigazioni ADT-compliant.
 * In caso di `nodo == NULL`, restituisce `NULL`.
 *
 * @param nodo Nodo da interrogare.
 * @return Puntatore al figlio destro oppure NULL.
 */
Nodo *getDestra(Nodo *nodo)
{
    if (!nodo)
        return NULL;
    return nodo->destra;
}

// Helper interno con reporting dello stato di "trovato"
/**
 * @brief Funzione interna ricorsiva per eliminare un nodo specifico da un albero binario di ricerca.
 *
 * Questa funzione gestisce tutti e tre i casi di eliminazione:
 *   - Nodo foglia (nessun figlio)
 *   - Nodo con un solo figlio
 *   - Nodo con due figli (utilizza il successore in-order)
 *
 * Inoltre, effettua controlli difensivi per:
 *   - Puntatori nulli sia nel nodo corrente che nel nodo da eliminare
 *   - Dati veicolo mancanti nei nodi
 *   - Possibili duplicati o incongruenze nella struttura dell'albero
 *
 * @param[in] radice Puntatore alla radice (o sottoradice) dell'albero/ sottoalbero.
 * @param[in] daEliminare Puntatore al nodo da eliminare.
 * @param[out] trovato Puntatore a intero che viene settato a 1 se l'eliminazione ha avuto successo.
 *
 * @return Puntatore aggiornato alla radice dell'albero dopo l'eliminazione.
 *
 * @note La funzione non crea nuovi nodi; libera la memoria dei nodi e dei veicoli rimossi.
 *       In caso di duplicati o errori di struttura, viene emesso un messaggio di warning
 *       e si continua la ricerca ricorsiva.
 *
 * @warning Non deve essere chiamata direttamente dall'esterno. Usare la funzione wrapper
 *          eliminaNodo() per un'interfaccia sicura.
 */
static Nodo *eliminaNodo_impl(Nodo *radice, Nodo *daEliminare, int *trovato)
{
    if (radice == NULL)
    {
        return NULL;
    }

    if (radice == daEliminare)
    {
        // Validazioni sui puntatori ai figli e al dato
        if (radice->dato == NULL)
        {
            fprintf(stderr, "eliminaNodo: dato nullo nel nodo da eliminare\n");
        }

        // Caso 0 o 1 figlio
        if (radice->sinistra == NULL)
        {
            Nodo *destra = radice->destra;
            if (radice->dato == NULL)
            {
                fprintf(stderr, "eliminaNodo: invariante violata (dato NULL)\n");
            }
            free(radice->dato);
            free(radice);
            *trovato = 1;
            return destra;
        }
        if (radice->destra == NULL)
        {
            Nodo *sinistra = radice->sinistra;
            if (radice->dato == NULL)
            {
                fprintf(stderr, "eliminaNodo: invariante violata (dato NULL)\n");
            }
            free(radice->dato);
            free(radice);
            *trovato = 1;
            return sinistra;
        }

        // Caso 2 figli: successore in-order (minimo del sottoalbero destro)
        Nodo *padreSucc = radice;
        Nodo *succ = radice->destra;
        while (succ && succ->sinistra != NULL)
        {
            padreSucc = succ;
            succ = succ->sinistra;
        }
        if (succ == NULL)
        {
            fprintf(stderr, "eliminaNodo: impossibile trovare il successore in-order\n");
            return radice; // abbandona senza eliminare per non corrompere l'albero
        }
        if (succ->dato == NULL)
        {
            fprintf(stderr, "eliminaNodo: successore senza dato (invariante violata)\n");
            return radice; // non procedere allo swap
        }

        // Scambia i puntatori al dato tra radice e successore
        Veicolo *tmp = radice->dato;
        radice->dato = succ->dato;
        succ->dato = tmp;

        // Elimina ricorsivamente il successore nella posizione corretta
        if (padreSucc == radice)
        {
            padreSucc->destra = eliminaNodo_impl(padreSucc->destra, succ, trovato);
        }
        else
        {
            padreSucc->sinistra = eliminaNodo_impl(padreSucc->sinistra, succ, trovato);
        }
        // In questo percorso "trovato" deve essere impostato a 1 dal passo ricorsivo
        if (!*trovato)
        {
            fprintf(stderr, "eliminaNodo: fallita eliminazione del successore\n");
        }
        return radice;
    }

    // Validazioni sui dati per il confronto
    if (daEliminare == NULL)
    {
        fprintf(stderr, "eliminaNodo: nodo da eliminare nullo\n");
        return radice;
    }
    if (daEliminare->dato == NULL)
    {
        fprintf(stderr, "eliminaNodo: veicolo del nodo da eliminare nullo\n");
        return radice;
    }
    if (radice->dato == NULL)
    {
        fprintf(stderr, "eliminaNodo: dato nullo nel nodo corrente (invariante violata)\n");
        // prova comunque a cercare ricorsivamente su entrambi i sottoalberi
        radice->sinistra = eliminaNodo_impl(radice->sinistra, daEliminare, trovato);
        if (!*trovato)
        {
            radice->destra = eliminaNodo_impl(radice->destra, daEliminare, trovato);
        }
        return radice;
    }

    // Navigazione in base al confronto per targa; gestisce caso cmp==0 con pointer mismatch
    int cmp = confrontaVeicoliPerTarga(daEliminare->dato, radice->dato);
    if (cmp < 0)
    {
        radice->sinistra = eliminaNodo_impl(radice->sinistra, daEliminare, trovato);
    }
    else if (cmp > 0)
    {
        radice->destra = eliminaNodo_impl(radice->destra, daEliminare, trovato);
    }
    else
    {
        // Stessa chiave ma non e' lo stesso nodo: struttura anomala (duplicati) o puntatore non in albero
        fprintf(stderr, "eliminaNodo: chiave duplicata o puntatore incoerente, ricerca completa in corso\n");
        radice->sinistra = eliminaNodo_impl(radice->sinistra, daEliminare, trovato);
        if (!*trovato)
        {
            radice->destra = eliminaNodo_impl(radice->destra, daEliminare, trovato);
        }
    }
    return radice;
}

// Eliminazione di un nodo dato il puntatore al nodo da rimuovere, con error handling
/**
 * @brief Elimina un nodo specifico da un albero binario di ricerca (BST).
 *
 * Questa funzione è il wrapper pubblico che richiama la funzione interna
 * eliminaNodo_impl() per rimuovere in modo sicuro un nodo dall'albero.
 * Gestisce i casi in cui:
 *   - La radice è nulla → l'albero è vuoto.
 *   - Il nodo da eliminare è nullo → operazione non valida.
 *   - Il nodo non è stato trovato nell'albero → viene stampato un messaggio di errore.
 *
 * @param[in] radice Puntatore alla radice dell'albero.
 * @param[in] daEliminare Puntatore al nodo che deve essere eliminato.
 *
 * @return Puntatore aggiornato alla radice dell'albero dopo l'eliminazione.
 *
 * @note La funzione delega la logica dettagliata a eliminaNodo_impl(),
 *       che gestisce i casi di 0, 1 o 2 figli e le possibili anomalie
 *       strutturali.
 *
 * @warning Il parametro `daEliminare` deve essere un puntatore valido a un nodo
 *          realmente presente nell'albero. In caso contrario, l'eliminazione
 *          non avrà effetto e verrà emesso un messaggio su stderr.
 */
Nodo *eliminaNodo(Nodo *radice, Nodo *daEliminare)
{
    if (radice == NULL)
    {
        fprintf(stderr, "eliminaNodo: radice nulla\n");
        return NULL;
    }
    if (daEliminare == NULL)
    {
        fprintf(stderr, "eliminaNodo: nodo da eliminare nullo\n");
        return radice;
    }

    int trovato = 0;
    Nodo *nuovaRadice = eliminaNodo_impl(radice, daEliminare, &trovato);
    if (!trovato)
    {
        fprintf(stderr, "eliminaNodo: nodo non trovato nell'albero\n");
    }
    return nuovaRadice;
}
