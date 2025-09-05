//
// testing.c - Suite di test e logging
//
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "ctype.h"
#include <time.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <limits.h>
#include <errno.h>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#define DEVNULL "NUL"
#define DUP _dup
#define DUP2 _dup2
#define OPEN _open
#define CLOSE _close
#define O_WRONLY _O_WRONLY
#else
#include <unistd.h>
#include <fcntl.h>
#define DEVNULL "/dev/null"
#define DUP dup
#define DUP2 dup2
#define OPEN open
#define CLOSE close
#endif
#include "StrutturaDati.h"
#include "testing.h"
#include "utils.h"
#include "IOfun.h"
#include "managementVeicoli.h"
#include "dominioVeicoli.h"

/*
 * @file testing.c
 * @brief Suite di test automatizzati con logging per Gestionale Parcheggio.
 */

int NUMERO_TEST = 0; // Incrementale

#define MAX_RIGA 128
#define MAX_RIGHE 10

// Forward declarations delle funzioni di test interne usate da avviaTest()
static void raccogliVeicoli_e_scriviCSV_testing(const char *outFile, const char *LOGNAME);
static void contaVeicoli_testing(const char *LOGNAME);
static void visiteBST_testing(const char *LOGNAME);
static void confrontaVeicoliPerTarga_testing(const char *LOGNAME);
static void confrontaPosti_e_estraiPosto_testing(const char *LOGNAME);
static void getAccessors_testing(const char *LOGNAME);
static void eliminaNodo_testing(const char *LOGNAME);
// Nuovi test aggiuntivi (edge cases e ADT)
static void veicolo_setters_getters_testing(const char *LOGNAME);
static void costruisciVeicoloDaRigaCSV_invalid_testing(const char *LOGNAME);
static void confrontaVeicoliPerTarga_nullptr_testing(const char *LOGNAME);
static void estraiPosto_e_costruisciDaPosto_additional_testing(const char *LOGNAME);
static void leggiRigheCSV_edge_testing(const char *LOGNAME);
static void scriviCSV_overwrite_testing(const char *LOGNAME);
static void raccogliVeicoli_preorder_order_testing(const char *LOGNAME);
static void aggiungiVeicolo_duplicate_testing(const char *LOGNAME);
static void utils_ottieniDurata_testing(const char *LOGNAME);
static void utils_str_casecmp_testing(const char *LOGNAME);
static void utils_copiaStringaDifensiva_testing(const char *LOGNAME);
static void strutturaDati_null_safety_testing(const char *LOGNAME);
static void costruisciAlberoCSV_dedup_testing(const char *LOGNAME);
static void accessors_nullptr_testing(const char *LOGNAME);

/**
 * @brief Verifica il risultato di un test e registra il log corrispondente.
 *
 * @details
 * La funzione controlla la condizione del test passata come parametro.
 * - Se `condizione` è vera, considera il test fallito, scrive un messaggio di errore
 *   nel file di log specificato da `LOGNAME` e attiva un `assert`.
 * - Se `condizione` è falsa, considera il test superato e scrive un messaggio di successo
 *   nel log.
 *
 * Il messaggio di log include il numero del test corrente (`NUMERO_TEST`) e il nome
 * della funzione testata (`nomeFunzione`). Dopo la registrazione, `NUMERO_TEST` viene incrementato.
 *
 * @param[in] condizione Valore booleano che indica se il test è fallito (true) o superato (false).
 * @param[in] LOGNAME Percorso del file di log dove scrivere i messaggi.
 * @param[in] nomeFunzione Nome della funzione testata, incluso nel messaggio di log.
 *
 * @note La funzione utilizza `writeLogFile()` per la registrazione e `assert()` per
 * interrompere l’esecuzione in caso di fallimento del test.
 *
 * @warning Assicurarsi che `LOGNAME` e `nomeFunzione` siano puntatori validi.
 * L’uso su stringhe non inizializzate può portare a comportamento indefinito.
 * `NUMERO_TEST` deve essere definito e inizializzato globalmente.
 *
 * @see writeLogFile()
 *
 * @internal Funzione di supporto interna al modulo di test.
 */
static void funcChecking(int condizione, const char *LOGNAME, char *nomeFunzione)
{
    char messaggio[100];
    if (condizione)
    {
        snprintf(messaggio, sizeof(messaggio),
                 "TEST N %d FALLITO %s",
                 NUMERO_TEST, nomeFunzione);
        writeLogFile(LOGNAME, "ERROR", messaggio);
        assert(condizione);
    }
    else
    {
        snprintf(messaggio, sizeof(messaggio),
                 "TEST N %d Completato con successo per funzione %s",
                 NUMERO_TEST, nomeFunzione);
        writeLogFile(LOGNAME, "INFO", messaggio);
    }
    NUMERO_TEST++;
}

// =========================
// Implementazioni test API
// =========================

/**
 * @defgroup test_helpers Helper di test riutilizzabili
 * @brief Macro di asserzione che incapsulano `funcChecking()` per uniformare i log.
 *
 * Le macro seguenti forniscono un set minimo ma espressivo di asserzioni per i test:
 * - `assertTrue` / `assertFalse`
 * - `assertNotNull` / `assertNull`
 * - `assertEqInt` / `assertNeInt`
 * - `assertEqPtr`
 * - `assertEqStr` (safe su NULL)
 *
 * Tutte le macro passano a `funcChecking()` il nome della funzione corrente (`__func__`)
 * come etichetta per il log, ottenendo report coerenti senza ripetere il nome testuale.
 *
 * Esempio d'uso:
 * @code
 *   assertEqInt(3, contaVeicoli(T, &a,&m,&f), LOGNAME);
 *   assertEqStr("AA000AA", getTarga(&v), LOGNAME);
 *   assertFalse(postoOccupato(NULL, "A01"), LOGNAME);
 * @endcode
 *
 * @{ */
// Helper macros riutilizzabili (ADT-friendly)
// Usano sempre il nome della funzione corrente come label (__func__)
// Nota: funcChecking considera 'condizione' come FALLIMENTO.
// =========================
#define assertTrue(COND, LOGNAME)            funcChecking(!(COND), (LOGNAME), (char*)__func__)
#define assertFalse(COND, LOGNAME)           funcChecking((COND),  (LOGNAME), (char*)__func__)
#define assertNotNull(PTR, LOGNAME)          funcChecking(((PTR)==NULL), (LOGNAME), (char*)__func__)
#define assertNull(PTR, LOGNAME)             funcChecking(((PTR)!=NULL), (LOGNAME), (char*)__func__)
#define assertEqInt(EXP, ACT, LOGNAME)       funcChecking(((EXP)!=(ACT)), (LOGNAME), (char*)__func__)
#define assertNeInt(EXP, ACT, LOGNAME)       funcChecking(((EXP)==(ACT)), (LOGNAME), (char*)__func__)
#define assertEqPtr(EXP, ACT, LOGNAME)       funcChecking(((void*)(EXP)!=(void*)(ACT)), (LOGNAME), (char*)__func__)
#define assertEqStr(EXP, ACT, LOGNAME)                                                         \
    do {                                                                                       \
        const char* _e = (EXP);                                                                \
        const char* _a = (ACT);                                                                \
        int _fail = 0;                                                                         \
        if (_e==NULL && _a==NULL) { _fail = 0; }                                               \
        else if (_e==NULL || _a==NULL) { _fail = 1; }                                          \
        else { _fail = (strcmp(_e, _a)!=0); }                                                  \
        funcChecking(_fail, (LOGNAME), (char*)__func__);                                       \
    } while(0)
/** @} */

// Helper locale: ricerca non interattiva per targa
/**
 * @brief Funzione di supporto per test: ricerca un nodo in un albero per targa.
 *
 * @details
 * Questa funzione viene utilizzata nei test per individuare un nodo specifico
 * all’interno di un albero binario di ricerca basato sui veicoli.
 * Dato un puntatore alla radice `radice` e una targa `targa`, scorre l’albero
 * confrontando la targa del veicolo cercato con quelle dei nodi tramite
 * `confrontaVeicoliPerTarga()`.
 *
 * Restituisce il nodo contenente il veicolo con la targa corrispondente, o `NULL`
 * se non esiste.
 *
 * @param[in] radice Puntatore alla radice dell’albero di ricerca.
 * @param[in] targa Stringa contenente la targa del veicolo da cercare.
 *
 * @return Puntatore al nodo contenente il veicolo con la targa specificata,
 * oppure `NULL` se non trovato o se `targa` è NULL.
 *
 * @note La funzione costruisce temporaneamente un oggetto `Veicolo` per effettuare
 * la ricerca. È pensata per scopi di test o ricerca interna: non altera l’albero.
 *
 * @warning Non thread-safe. L’uso su alberi non inizializzati o su targa NULL
 * restituisce `NULL`.
 *
 * @see confrontaVeicoliPerTarga(), costruisciVeicoloDaTarga()
 *
 * @internal Funzione di supporto interna al modulo di test.
 */
static Nodo *cercaNodoPerTargaLocal(Nodo *radice, const char *targa)
{
    if (!targa)
        return NULL;
    Veicolo chiave = costruisciVeicoloDaTarga(targa);
    Nodo *curr = radice;
    while (curr)
    {
        int cmp = confrontaVeicoliPerTarga(&chiave, getVeicolo(curr));
        if (cmp == 0)
            return curr;
        curr = (cmp < 0) ? getSinistra(curr) : getDestra(curr);
    }
    return NULL;
}

/**
 * @brief Funzione di test per la lettura di righe da un file CSV.
 *
 * @details
 * Questa funzione verifica il corretto funzionamento di `leggiRigheCSV()`.
 * Utilizza `funcChecking()` per effettuare controlli automatici su:
 * - Validità del puntatore al file CSV (`nomeFileCSV` non NULL).
 * - Riuscita della lettura (`righe` non NULL).
 * - Numero di righe lette (`n > 0`).
 *
 * Se un controllo fallisce, `funcChecking()` registra il fallimento nel log
 * specificato da `LOGNAME` e, se impostato, può fermare l’esecuzione tramite `assert`.
 *
 * @param[in] nomeFileCSV Percorso del file CSV da leggere.
 * @param[out] numRighe Puntatore a intero in cui memorizzare il numero di righe lette (opzionale).
 * @param[in] LOGNAME Percorso del file di log dove registrare i risultati dei test.
 *
 * @return Array di stringhe contenente le righe lette dal file CSV, oppure NULL
 * se la lettura fallisce.
 *
 * @note La funzione incrementa automaticamente il numero di test tramite `funcChecking()`.
 * Restituisce i risultati di `leggiRigheCSV()` senza modificarli.
 *
 * @warning La memoria per le righe lette deve essere liberata dal chiamante usando
 * `liberaRigheCSV()`.
 *
 * @see leggiRigheCSV(), funcChecking(), liberaRigheCSV()
 */
static char **leggiRigheCSV_testing(const char *nomeFileCSV, int *numRighe, const char *LOGNAME)
{
    funcChecking((nomeFileCSV == NULL), LOGNAME, (char *)"leggiRigheCSV_testing()");
    int n = 0;
    char **righe = leggiRigheCSV(nomeFileCSV, &n);
    funcChecking((righe == NULL), LOGNAME, (char *)"leggiRigheCSV_testing()");
    funcChecking((n <= 0), LOGNAME, (char *)"leggiRigheCSV_testing()");
    if (numRighe)
        *numRighe = n;
    return righe;
}

/**
 * @brief Funzione di test per la liberazione della memoria di righe CSV.
 *
 * @details
 * Questa funzione verifica il corretto funzionamento di `liberaRigheCSV()`.
 * Chiama `liberaRigheCSV()` per liberare la memoria allocata per l'array di righe
 * e poi registra un test di successo tramite `funcChecking()`, indicando nel log
 * che la liberazione è stata completata correttamente.
 *
 * @param[in,out] righe Array di stringhe da liberare.
 * @param[in] numRighe Numero di righe presenti nell'array.
 * @param[in] LOGNAME Percorso del file di log dove registrare il risultato del test.
 *
 * @note Anche se `funcChecking()` registra il test come passato, la funzione
 * non verifica direttamente errori interni a `liberaRigheCSV()`.
 *
 * @warning È responsabilità del chiamante assicurarsi che `righe` sia un array
 * valido e che `numRighe` corrisponda al numero corretto di righe allocate.
 *
 * @see liberaRigheCSV(), funcChecking()
 */
static void liberaRigheCSV_testing(char **righe, int numRighe, const char *LOGNAME)
{
    liberaRigheCSV(righe, numRighe);
    funcChecking(0, LOGNAME, (char *)"liberaRigheCSV_testing()");
}

/**
 * @brief Funzione di comparazione per test, utilizzata con qsort su array di Veicolo.
 *
 * @details
 * Questa funzione serve come callback per `qsort()` durante i test che richiedono
 * l’ordinamento di array di `Veicolo` in base alla targa.
 * Confronta due veicoli tramite `confrontaVeicoliPerTarga()` e restituisce un valore
 * negativo, zero o positivo a seconda dell’ordine lessicografico delle targhe.
 *
 * @param[in] a Puntatore al primo elemento `Veicolo`.
 * @param[in] b Puntatore al secondo elemento `Veicolo`.
 *
 * @return Valore negativo se `a < b`, zero se `a == b`, positivo se `a > b`.
 *
 * @note Funzione pensata esclusivamente per scopi di test con `qsort()`.
 *
 * @warning Non modificare i veicoli passati; la funzione è read-only.
 *
 * @see qsort(), confrontaVeicoliPerTarga()
 */
static int cmpVeicoloTarga_qsort_test(const void *a, const void *b)
{
    const Veicolo *va = (const Veicolo *)a;
    const Veicolo *vb = (const Veicolo *)b;
    return confrontaVeicoliPerTarga(va, vb);
}

/**
 * @brief Funzione di test per la costruzione di un albero di veicoli da un file CSV.
 *
 * @details
 * Questa funzione verifica passo passo il corretto funzionamento di `costruisciAlberoCSV()`:
 * - Controlla che il nome del file CSV non sia NULL.
 * - Costruisce l’albero tramite `costruisciAlberoCSV()`.
 * - Legge tutte le righe CSV con `leggiRigheCSV()` e verifica il numero di righe lette.
 * - Converte le righe CSV in veicoli validi, contando quelli corretti.
 * - Ordina i veicoli per targa e rimuove eventuali duplicati.
 * - Confronta il numero di veicoli unici con il numero di nodi presenti nell’albero,
 *   assicurandosi che tutti i veicoli siano stati inseriti correttamente.
 *
 * Durante ogni fase, utilizza `funcChecking()` per registrare il risultato dei test
 * nel file di log specificato da `LOGNAME`.
 *
 * @param[in] nomeFileCSV Percorso del file CSV da leggere e trasformare in albero.
 * @param[in] LOGNAME Percorso del file di log dove registrare i risultati dei test.
 *
 * @return Puntatore alla radice dell’albero costruito se tutti i test passano,
 * NULL in caso di errore di lettura o costruzione.
 *
 * @note La funzione utilizza memoria dinamica per buffer temporanei (`buf` e `unici`)
 * e la libera prima di terminare. Restituisce l’albero senza modificarne i nodi.
 *
 * @warning Assicurarsi che `nomeFileCSV` sia un file CSV valido. La funzione
 * dipende dal corretto funzionamento di tutte le funzioni ausiliarie utilizzate
 * (lettura CSV, costruzione veicoli, confronto veicoli, qsort, contaVeicoli).
 *
 * @see costruisciAlberoCSV(), leggiRigheCSV(), costruisciVeicoloDaRigaCSV(),
 *      cmpVeicoloTarga_qsort_test(), funcChecking()
 */
static Nodo *costruisciAlberoCSV_testing(const char *nomeFileCSV, const char *LOGNAME)
{
    funcChecking((nomeFileCSV == NULL), LOGNAME, (char *)"costruisciAlberoCSV_testing()");

    // Costruzione albero reale
    Nodo *radice = costruisciAlberoCSV(nomeFileCSV);
    funcChecking((radice == NULL), LOGNAME, (char *)"costruisciAlberoCSV_testing()");

    // Calcolo del numero atteso: parsing + dedup su CSV
    int numRighe = 0;
    char **righe = leggiRigheCSV(nomeFileCSV, &numRighe);
    funcChecking((righe == NULL || numRighe <= 0), LOGNAME, (char *)"costruisciAlberoCSV_testing()");

    Veicolo *buf = malloc(sizeof(Veicolo) * (numRighe > 0 ? numRighe : 1));
    funcChecking((buf == NULL), LOGNAME, (char *)"costruisciAlberoCSV_testing()");
    int validi = 0;
    for (int i = 0; i < numRighe; ++i)
    {
        int esito = 0;
        Veicolo v = costruisciVeicoloDaRigaCSV(righe[i], &esito);
        if (esito)
            buf[validi++] = v;
    }
    liberaRigheCSV(righe, numRighe);
    funcChecking((validi <= 0), LOGNAME, (char *)"costruisciAlberoCSV_testing()");

    qsort(buf, validi, sizeof(Veicolo), cmpVeicoloTarga_qsort_test);
    Veicolo *unici = malloc(sizeof(Veicolo) * validi);
    funcChecking((unici == NULL), LOGNAME, (char *)"costruisciAlberoCSV_testing()");
    int nUnici = 0;
    for (int i = 0; i < validi; ++i)
    {
        if (nUnici == 0 || confrontaVeicoliPerTarga(&buf[i], &unici[nUnici - 1]) != 0)
        {
            unici[nUnici++] = buf[i];
        }
    }

    int numAuto = 0, numMoto = 0, numFurgoni = 0;
    int tot = contaVeicoli(radice, &numAuto, &numMoto, &numFurgoni);
    funcChecking((tot != nUnici), LOGNAME, (char *)"costruisciAlberoCSV_testing()");
    funcChecking((tot != (numAuto + numMoto + numFurgoni)), LOGNAME, (char *)"costruisciAlberoCSV_testing()");

    free(buf);
    free(unici);
    return radice;
}

/**
 * @brief Funzione di test per l’inserimento di nodi in un albero binario di ricerca.
 *
 * @details
 * La funzione verifica il corretto inserimento di nodi in un piccolo albero binario
 * di ricerca (BST).
 * Viene creato un albero con tre nodi:
 * - Radice con targa "M000AAA"
 * - Nodo sinistro con targa "C000AAA"
 * - Nodo destro con targa "Z000AAA"
 *
 * Dopo ogni inserimento, `funcChecking()` controlla che:
 * - L’albero non sia NULL.
 * - I valori dei nodi corrispondano alle targhe attese.
 *
 * Al termine del test, l’albero viene deallocato tramite `deallocaAlbero()`.
 *
 * @param[in] LOGNAME Percorso del file di log dove registrare i risultati dei test.
 *
 * @note La funzione è progettata esclusivamente per scopi di test. Utilizza
 * `funcChecking()` per registrare successi o fallimenti dei test nel log.
 *
 * @warning L’uso su alberi già esistenti o su puntatori non inizializzati
 * può portare a comportamento indefinito.
 *
 * @see inserisciNodo(), funcChecking(), deallocaAlbero()
 */
static void inserisciNodo_testing(const char *LOGNAME)
{
    // Costruzione di un piccolo BST: radice=M..., sinistra=C..., destra=Z...
    Veicolo vRoot = costruisciVeicoloDaTarga("M000AAA");
    Veicolo vLeft = costruisciVeicoloDaTarga("C000AAA");
    Veicolo vRight = costruisciVeicoloDaTarga("Z000AAA");
    Nodo *T = NULL;
    T = inserisciNodo(T, vRoot);
    T = inserisciNodo(T, vLeft);
    T = inserisciNodo(T, vRight);

    funcChecking((T == NULL), LOGNAME, (char *)"inserisciNodo_testing()");
    const char *tRoot = getTarga(getVeicolo(T));
    const char *tLeft = getTarga(getVeicolo(getSinistra(T)));
    const char *tRight = getTarga(getVeicolo(getDestra(T)));
    funcChecking((tRoot == NULL || strcmp(tRoot, "M000AAA") != 0), LOGNAME, (char *)"inserisciNodo_testing()");
    funcChecking((tLeft == NULL || strcmp(tLeft, "C000AAA") != 0), LOGNAME, (char *)"inserisciNodo_testing()");
    funcChecking((tRight == NULL || strcmp(tRight, "Z000AAA") != 0), LOGNAME, (char *)"inserisciNodo_testing()");

    deallocaAlbero(T);
}

/**
 * @brief Funzione di test per la ricerca di un veicolo in un albero tramite targa.
 *
 * @details
 * La funzione verifica il corretto funzionamento della ricerca di nodi in un
 * albero binario di ricerca di veicoli.
 * Riceve la radice dell’albero, una targa da cercare e un flag `attesoPresente`
 * che indica se ci si aspetta che il veicolo sia presente o meno.
 *
 * Vengono effettuati controlli tramite `funcChecking()` su:
 * - Puntatori validi alla radice e alla targa.
 * - Risultato della ricerca tramite `cercaNodoPerTargaLocal()`.
 *   - Se `attesoPresente` è true, il test fallisce se il nodo non viene trovato.
 *   - Se `attesoPresente` è false, il test fallisce se il nodo viene trovato.
 *
 * @param[in] radice Puntatore alla radice dell’albero di ricerca.
 * @param[in] targa Stringa contenente la targa del veicolo da cercare.
 * @param[in] attesoPresente Booleano che indica se ci si aspetta che il veicolo sia presente.
 * @param[in] LOGNAME Percorso del file di log dove registrare il risultato del test.
 *
 * @note La funzione è pensata esclusivamente per scopi di test.
 *
 * @warning L’albero deve essere correttamente costruito e la targa valida,
 * altrimenti il comportamento è indefinito.
 *
 * @see cercaNodoPerTargaLocal(), funcChecking()
 */
static void ricercaVeicoloPerTarga_testing(Nodo *radice, const char *targa, bool attesoPresente, const char *LOGNAME)
{
    funcChecking((radice == NULL), LOGNAME, (char *)"ricercaVeicoloPerTarga_testing()");
    funcChecking((targa == NULL), LOGNAME, (char *)"ricercaVeicoloPerTarga_testing()");
    Nodo *trovato = cercaNodoPerTargaLocal(radice, targa);
    if (attesoPresente)
    {
        funcChecking((trovato == NULL), LOGNAME, (char *)"ricercaVeicoloPerTarga_testing()");
    }
    else
    {
        funcChecking((trovato != NULL), LOGNAME, (char *)"ricercaVeicoloPerTarga_testing()");
    }
}

/**
 * @brief Funzione di test per verificare la corretta identificazione dei posti occupati.
 *
 * @details
 * La funzione testa la funzione `postoOccupato()` su un piccolo albero binario di veicoli.
 * Viene creato un veicolo con posto "A10" a partire da una riga CSV di esempio, inserito
 * in un albero e vengono effettuati i seguenti controlli:
 * - Il veicolo è stato creato correttamente.
 * - L’inserimento nell’albero ha avuto successo.
 * - Il posto "A10" risulta occupato.
 * - Il controllo è case-insensitive ("a10" è considerato occupato).
 * - Un posto non presente ("B20") risulta libero.
 *
 * Tutti i test registrano il risultato tramite `funcChecking()`. Al termine,
 * l’albero viene deallocato tramite `deallocaAlbero()`.
 *
 * @param[in] LOGNAME Percorso del file di log dove registrare i risultati dei test.
 *
 * @note La funzione è progettata esclusivamente per scopi di test.
 *
 * @warning L’albero e i veicoli devono essere creati correttamente prima della verifica.
 *
 * @see postoOccupato(), inserisciNodo(), costruisciVeicoloDaRigaCSV(), funcChecking(), deallocaAlbero()
 */
static void postoOccupato_testing(const char *LOGNAME)
{
    // Crea un veicolo con posto A10 e verifica occupazione
    int esito = 0;
    Veicolo v = costruisciVeicoloDaRigaCSV("TT123TT,Auto,08:00,A10,1", &esito);
    funcChecking((!esito), LOGNAME, (char *)"postoOccupato_testing()");
    Nodo *T = NULL;
    T = inserisciNodo(T, v);
    funcChecking((T == NULL), LOGNAME, (char *)"postoOccupato_testing()");

    funcChecking((!postoOccupato(T, "A10")), LOGNAME, (char *)"postoOccupato_testing()");
    funcChecking((!postoOccupato(T, "a10")), LOGNAME, (char *)"postoOccupato_testing()"); // case-insensitive
    funcChecking((postoOccupato(T, "B20")), LOGNAME, (char *)"postoOccupato_testing()");

    deallocaAlbero(T);
}

/**
 * @brief Funzione di test per verificare la validità delle targhe.
 *
 * @details
 * La funzione testa la funzione `isTargaValida()` con diversi casi:
 * - Targa valida in maiuscolo ("AB123CD") → deve restituire true.
 * - Targa in minuscolo ("ab123cd") → deve restituire false.
 * - Formato non corretto con lettere e numeri mischiati ("A123BCD") → deve restituire false.
 * - Targa con numero di caratteri errato ("AB12CD") → deve restituire false.
 *
 * Ogni controllo viene registrato tramite `funcChecking()` nel file di log
 * specificato da `LOGNAME`.
 *
 * @param[in] LOGNAME Percorso del file di log dove registrare i risultati dei test.
 *
 * @note La funzione è pensata esclusivamente per scopi di test e non modifica
 * le stringhe passate.
 *
 * @see isTargaValida(), funcChecking()
 */
static void isTargaValida_testing(const char *LOGNAME)
{
    funcChecking((!isTargaValida("AB123CD")), LOGNAME, (char *)"isTargaValida_testing()");
    funcChecking((isTargaValida("ab123cd")), LOGNAME, (char *)"isTargaValida_testing()");
    funcChecking((isTargaValida("A123BCD")), LOGNAME, (char *)"isTargaValida_testing()");
    funcChecking((isTargaValida("AB12CD")), LOGNAME, (char *)"isTargaValida_testing()");
}

/**
 * @brief Funzione di test per verificare il corretto mescolamento di veicoli.
 *
 * @details
 * La funzione testa `mescolaVeicoli()` creando un piccolo array di 4 veicoli
 * con targhe distinte e memorizzandone lo stato iniziale.
 * Dopo aver chiamato `mescolaVeicoli()`, verifica che:
 * - Ogni elemento nell’array mescolato corrisponda a uno degli elementi originali.
 * - Nessun elemento venga duplicato o perso.
 *
 * Tutti i controlli vengono registrati tramite `funcChecking()` nel file di log
 * specificato da `LOGNAME`.
 *
 * @param[in] LOGNAME Percorso del file di log dove registrare i risultati dei test.
 *
 * @note La funzione controlla solo la correttezza della permutazione, non l’effettiva
 * casualità del mescolamento.
 *
 * @warning Funzione progettata esclusivamente per scopi di test. L’array di veicoli
 * deve essere valido e contenere elementi unici.
 *
 * @see mescolaVeicoli(), funcChecking()
 */
static void mescolaVeicoli_testing(const char *LOGNAME)
{
    Veicolo v1 = costruisciVeicoloDaTarga("AA000AA");
    Veicolo v2 = costruisciVeicoloDaTarga("BB000BB");
    Veicolo v3 = costruisciVeicoloDaTarga("CC000CC");
    Veicolo v4 = costruisciVeicoloDaTarga("DD000DD");
    Veicolo *arr[4] = {&v1, &v2, &v3, &v4};
    Veicolo *before[4] = {&v1, &v2, &v3, &v4};
    mescolaVeicoli(arr, 4);
    // Verifica che sia una permutazione degli elementi iniziali
    int seen[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i)
    {
        int matched = 0;
        for (int j = 0; j < 4; ++j)
        {
            if (arr[i] == before[j])
            {
                seen[j]++;
                matched = 1;
                break;
            }
        }
        funcChecking((!matched), LOGNAME, (char *)"mescolaVeicoli_testing()");
    }
    for (int j = 0; j < 4; ++j)
    {
        funcChecking((seen[j] != 1), LOGNAME, (char *)"mescolaVeicoli_testing()");
    }
}

/**
 * @brief Funzione principale per l’avvio e l’esecuzione di tutti i test.
 *
 * @details
 * Questa funzione coordina l’esecuzione di tutti i test automatici del progetto,
 * registrando i risultati in un file di log generato automaticamente.
 * Le fasi principali includono:
 * 1. Creazione del file di log tramite `createLogFile()`.
 * 2. Silenziamento temporaneo di stdout e stderr per ridurre il rumore durante i test.
 * 3. Esecuzione dei test sulle principali funzionalità:
 *    - Lettura CSV (`leggiRigheCSV_testing`)
 *    - Costruzione albero e verifica conteggi (`costruisciAlberoCSV_testing`)
 *    - Inserimento e ricerca di nodi (`inserisciNodo_testing`, `ricercaVeicoloPerTarga_testing`)
 *    - Verifica posti occupati (`postoOccupato_testing`)
 *    - Validazione targhe (`isTargaValida_testing`)
 *    - Shuffle di veicoli (`mescolaVeicoli_testing`)
 *    - Raccolta e scrittura CSV di test
 *    - Conteggi per tipologia, visite BST e confronti
 *    - Accessori e confronto posti
 *    - Eliminazione nodi
 * 4. Ripristino di stdout e stderr.
 * 5. Cleanup finale della memoria allocata (`liberaRigheCSV_testing`, `deallocaAlbero`).
 *
 * @note Tutti i test registrano risultati dettagliati nel file di log. La funzione
 * è pensata per essere il punto di ingresso unico per l’esecuzione automatica
 * dei test su tutto il sistema.
 *
 * @warning La funzione blocca temporaneamente l’output su stdout/stderr, quindi
 * eventuali messaggi diretti su console durante l’esecuzione dei test potrebbero non apparire.
 * Assicurarsi che i file CSV di input esistano e siano validi.
 *
 * @see createLogFile(), funcChecking(), leggiRigheCSV_testing(), costruisciAlberoCSV_testing(),
 *      inserisciNodo_testing(), ricercaVeicoloPerTarga_testing(), postoOccupato_testing(),
 *      isTargaValida_testing(), mescolaVeicoli_testing(), liberaRigheCSV_testing(),
 *      deallocaAlbero()
 */
void avviaTest()
{
    printf("Avvio test.....\n");
    const char *LOGNAME = createLogFile();
    if (LOGNAME && strlen(LOGNAME) > 0)
    {
        printf("Log dei test disponibile nella cartella ./log del progetto.\n");
        printf("File di log: %s\n", LOGNAME);
    }
    else
    {
        printf("Impossibile determinare il nome del file di log.\n");
    }

    // Silenzia stdout/stderr durante l'esecuzione dei test per ridurre il rumore
    int saved_out = DUP(1);
    int saved_err = DUP(2);
    int devnull = OPEN(DEVNULL, O_WRONLY);
    if (devnull != -1)
    {
        fflush(stdout);
        fflush(stderr);
        DUP2(devnull, 1);
        DUP2(devnull, 2);
        CLOSE(devnull);
    }

    // 1) Lettura CSV
    int numRighe = 0;
    char **righe = leggiRigheCSV_testing("parcheggio.csv", &numRighe, LOGNAME);

    // 2) Costruzione albero e verifica conteggi
    Nodo *radice = costruisciAlberoCSV_testing("parcheggio.csv", LOGNAME);

    // 3) Inserimento BST minimale
    inserisciNodo_testing(LOGNAME);

    // 4) Ricerca su albero costruito
    if (radice && getVeicolo(radice))
    {
        const char *t0 = getTarga(getVeicolo(radice));
        if (t0)
        {
            ricercaVeicoloPerTarga_testing(radice, t0, true, LOGNAME);
            // Prova con minuscole
            char lc[8];
            strncpy(lc, t0, sizeof(lc));
            lc[7] = '\0';
            for (int i = 0; lc[i] != '\0'; ++i)
                lc[i] = (char)tolower((unsigned char)lc[i]);
            ricercaVeicoloPerTarga_testing(radice, lc, true, LOGNAME);
        }
    }
    ricercaVeicoloPerTarga_testing(radice, "ZZ999ZZ", false, LOGNAME);

    // 5) Posto occupato
    postoOccupato_testing(LOGNAME);

    // 6) Validazione targhe
    isTargaValida_testing(LOGNAME);

    // 7) Shuffle
    mescolaVeicoli_testing(LOGNAME);

    // 7b) Raccogli e scrivi CSV di test
    raccogliVeicoli_e_scriviCSV_testing("test_output.csv", LOGNAME);

    // 8) Conteggi per tipologia
    contaVeicoli_testing(LOGNAME);

    // 9) Visite BST
    visiteBST_testing(LOGNAME);

    // 10) Confronti targa
    confrontaVeicoliPerTarga_testing(LOGNAME);

    // 11) Confronto posti + accessor posto
    confrontaPosti_e_estraiPosto_testing(LOGNAME);

    // 12) Accessor getTarga/getEntry
    getAccessors_testing(LOGNAME);

    // 13) Eliminazione nodi (0/1/2 figli)
    eliminaNodo_testing(LOGNAME);

    // 14) Setter/Getters Veicolo (normalizzazioni)
    veicolo_setters_getters_testing(LOGNAME);

    // 15) CSV parsing edge cases
    costruisciVeicoloDaRigaCSV_invalid_testing(LOGNAME);

    // 16) Confronto targa con NULL
    confrontaVeicoliPerTarga_nullptr_testing(LOGNAME);

    // 17) Altri test su posto e costruttori ausiliari
    estraiPosto_e_costruisciDaPosto_additional_testing(LOGNAME);

    // 18) I/O CSV edge cases (header, file mancante, sovrascrittura)
    leggiRigheCSV_edge_testing(LOGNAME);
    scriviCSV_overwrite_testing(LOGNAME);

    // 19) Ordine di raccolta (pre-order) e duplicati inserimenti
    raccogliVeicoli_preorder_order_testing(LOGNAME);
    aggiungiVeicolo_duplicate_testing(LOGNAME);

    // 20) Utils: durata, casecmp, copia difensiva
    utils_ottieniDurata_testing(LOGNAME);
    utils_str_casecmp_testing(LOGNAME);
    utils_copiaStringaDifensiva_testing(LOGNAME);

    // 21) StrutturaDati: null-safety wrapper e dedup da CSV
    strutturaDati_null_safety_testing(LOGNAME);
    costruisciAlberoCSV_dedup_testing(LOGNAME);

    // 22) Accessor su puntatori NULL
    accessors_nullptr_testing(LOGNAME);

    // Ripristina stdout/stderr prima del cleanup finale
    fflush(stdout);
    fflush(stderr);
    if (saved_out != -1)
    {
        DUP2(saved_out, 1);
        CLOSE(saved_out);
    }
    if (saved_err != -1)
    {
        DUP2(saved_err, 2);
        CLOSE(saved_err);
    }

    // Cleanup
    liberaRigheCSV_testing(righe, numRighe, LOGNAME);
    deallocaAlbero(radice);
}

/**
 * @brief Funzione di test per la raccolta dei veicoli da un albero e scrittura su CSV.
 *
 * @details
 * La funzione verifica il corretto funzionamento di `raccogliVeicoli()` e `scriviCSV()`.
 * Procedura del test:
 * 1. Costruisce un piccolo albero binario di veicoli con tre nodi di tipi differenti (Auto, Moto, Furgone).
 * 2. Raccoglie i veicoli in un array tramite `raccogliVeicoli()`.
 * 3. Verifica che il numero di veicoli raccolti sia corretto.
 * 4. Scrive l’array su un file CSV di test con `scriviCSV()`.
 * 5. Conta le righe del file CSV per confermare che siano state scritte correttamente.
 * 6. Pulisce il file di test e dealloca l’albero.
 *
 * Tutti i passaggi vengono monitorati tramite `funcChecking()` e registrati nel file
 * di log specificato da `LOGNAME`.
 *
 * @param[in] outFile Percorso del file CSV di test da creare e verificare.
 * @param[in] LOGNAME Percorso del file di log dove registrare i risultati dei test.
 *
 * @note La funzione è progettata esclusivamente per scopi di test e non altera
 * permanentemente dati esterni grazie alla cancellazione del file CSV creato.
 *
 * @warning Assicurarsi che `outFile` sia un percorso valido e scrivibile. La funzione
 * dipende dal corretto funzionamento di tutte le funzioni ausiliarie utilizzate.
 *
 * @see raccogliVeicoli(), scriviCSV(), inserisciNodo(), costruisciVeicoloDaRigaCSV(), funcChecking(), deallocaAlbero()
 */
static void raccogliVeicoli_e_scriviCSV_testing(const char *outFile, const char *LOGNAME)
{
    funcChecking((outFile == NULL), LOGNAME, (char *)"raccogliVeicoli_e_scriviCSV_testing()");
    // Costruisci piccolo albero
    int es = 0;
    Veicolo v1 = costruisciVeicoloDaRigaCSV("AA111AA,Auto,08:00,A01,0", &es);
    funcChecking((!es), LOGNAME, (char *)"raccogliVeicoli_e_scriviCSV_testing()");
    Veicolo v2 = costruisciVeicoloDaRigaCSV("BB222BB,Moto,09:00,B02,1", &es);
    funcChecking((!es), LOGNAME, (char *)"raccogliVeicoli_e_scriviCSV_testing()");
    Veicolo v3 = costruisciVeicoloDaRigaCSV("CC333CC,Furgone,10:00,C03,2", &es);
    funcChecking((!es), LOGNAME, (char *)"raccogliVeicoli_e_scriviCSV_testing()");
    Nodo *T = NULL;
    T = inserisciNodo(T, v1);
    T = inserisciNodo(T, v2);
    T = inserisciNodo(T, v3);

    Veicolo *arr[8];
    int n = 0;
    raccogliVeicoli(T, arr, &n);
    funcChecking((n != 3), LOGNAME, (char *)"raccogliVeicoli_e_scriviCSV_testing()");

    // Scrittura CSV su file di test e verifica righe scritte
    FILE *pre = fopen(outFile, "w");
    if (pre)
        fclose(pre);
    scriviCSV(outFile, arr, n);
    FILE *fp = fopen(outFile, "r");
    funcChecking((fp == NULL), LOGNAME, (char *)"raccogliVeicoli_e_scriviCSV_testing()");
    int rows = 0;
    int c;
    while ((c = fgetc(fp)) != EOF)
    {
        if (c == '\n')
            rows++;
    }
    fclose(fp);
    funcChecking((rows != n), LOGNAME, (char *)"raccogliVeicoli_e_scriviCSV_testing()");

    // cleanup file e albero
    int rm = remove(outFile);
    funcChecking((rm != 0), LOGNAME, (char *)"raccogliVeicoli_e_scriviCSV_testing()");
    deallocaAlbero(T);
}

/**
 * @brief Funzione di test per la corretta contabilizzazione dei veicoli in un albero.
 *
 * @details
 * La funzione verifica `contaVeicoli()` costruendo un piccolo albero binario con tre veicoli:
 * - Un'Auto
 * - Una Moto
 * - Un Furgone
 *
 * Dopo aver inserito i veicoli nell’albero, vengono contati:
 * - Il numero totale di veicoli
 * - Il numero di veicoli per tipologia (Auto, Moto, Furgone)
 *
 * Tutti i controlli vengono registrati tramite `funcChecking()` nel file di log
 * specificato da `LOGNAME`. Alla fine, l’albero viene deallocato.
 *
 * @param[in] LOGNAME Percorso del file di log dove registrare i risultati dei test.
 *
 * @note La funzione è progettata esclusivamente per scopi di test. Verifica sia il totale
 * che il conteggio per tipologia.
 *
 * @warning Assicurarsi che le funzioni ausiliarie (`costruisciVeicoloDaRigaCSV`, `inserisciNodo`, `contaVeicoli`) funzionino correttamente.
 *
 * @see contaVeicoli(), inserisciNodo(), costruisciVeicoloDaRigaCSV(), funcChecking(), deallocaAlbero()
 */
static void contaVeicoli_testing(const char *LOGNAME)
{
    int es = 0;
    Veicolo a = costruisciVeicoloDaRigaCSV("AA111AA,Auto,08:00,A01,0", &es);
    funcChecking((!es), LOGNAME, (char *)"contaVeicoli_testing()");
    Veicolo m = costruisciVeicoloDaRigaCSV("BB222BB,Moto,09:00,B02,1", &es);
    funcChecking((!es), LOGNAME, (char *)"contaVeicoli_testing()");
    Veicolo f = costruisciVeicoloDaRigaCSV("CC333CC,Furgone,10:00,C03,2", &es);
    funcChecking((!es), LOGNAME, (char *)"contaVeicoli_testing()");
    Nodo *T = NULL;
    T = inserisciNodo(T, a);
    T = inserisciNodo(T, m);
    T = inserisciNodo(T, f);
    int na = 0, nm = 0, nf = 0;
    int tot = contaVeicoli(T, &na, &nm, &nf);
    funcChecking((tot != 3), LOGNAME, (char *)"contaVeicoli_testing()");
    funcChecking((na != 1 || nm != 1 || nf != 1), LOGNAME, (char *)"contaVeicoli_testing()");
    deallocaAlbero(T);
}

/**
 * @brief Funzione di test per le visite di un albero binario di ricerca (BST).
 *
 * @details
 * La funzione verifica che le funzioni di visita di un BST (`visitaInOrdine`,
 * `visitaPreOrdine`, `visitaPostOrdine`) possano essere eseguite correttamente.
 * Viene creato un piccolo albero con tre veicoli di esempio, inseriti in modo
 * da avere nodi a sinistra, radice e destra:
 * - Radice: "MM000MM" (Auto)
 * - Nodo sinistro: "CC000CC" (Moto)
 * - Nodo destro: "ZZ000ZZ" (Furgone)
 *
 * Dopo le visite, `funcChecking()` registra il test come superato.
 * L’albero viene deallocato al termine della funzione.
 *
 * @param[in] LOGNAME Percorso del file di log dove registrare i risultati del test.
 *
 * @note La funzione è progettata esclusivamente per scopi di test. Non verifica
 * l’output delle visite, ma assicura che le funzioni possano essere eseguite senza errori.
 *
 * @warning L’albero deve essere costruito correttamente. La funzione non controlla
 * il contenuto restituito dalle visite.
 *
 * @see visitaInOrdine(), visitaPreOrdine(), visitaPostOrdine(), inserisciNodo(),
 *      costruisciVeicoloDaRigaCSV(), funcChecking(), deallocaAlbero()
 */
static void visiteBST_testing(const char *LOGNAME)
{
    int es = 0;
    (void)LOGNAME;
    Veicolo v1 = costruisciVeicoloDaRigaCSV("MM000MMM,Auto,08:00,A01,0", &es);
    Veicolo v2 = costruisciVeicoloDaRigaCSV("CC000CC,Moto,09:00,B02,1", &es);
    Veicolo v3 = costruisciVeicoloDaRigaCSV("ZZ000ZZZ,Furgone,10:00,C03,2", &es);
    Nodo *T = NULL;
    T = inserisciNodo(T, v1);
    T = inserisciNodo(T, v2);
    T = inserisciNodo(T, v3);
    visitaInOrdine(T);
    visitaPreOrdine(T);
    visitaPostOrdine(T);
    funcChecking(0, LOGNAME, (char *)"visiteBST_testing()");
    deallocaAlbero(T);
}

/**
 * @brief Funzione di test per la comparazione di veicoli in base alla targa.
 *
 * @details
 * La funzione verifica il corretto funzionamento di `confrontaVeicoliPerTarga()`
 * confrontando tre veicoli:
 * - `t1` e `t2` con targhe diverse → deve restituire un valore negativo/positivo
 *   coerente con l’ordine lessicografico.
 * - `t2` e `t1` → deve restituire il valore opposto del confronto precedente.
 * - `t1` e `t3` con targhe identiche → deve restituire zero.
 *
 * Tutti i confronti vengono registrati tramite `funcChecking()` nel file di log
 * specificato da `LOGNAME`.
 *
 * @param[in] LOGNAME Percorso del file di log dove registrare i risultati dei test.
 *
 * @note La funzione è progettata esclusivamente per scopi di test.
 *
 * @warning I veicoli passati devono essere inizializzati correttamente tramite
 * `costruisciVeicoloDaTarga`.
 *
 * @see confrontaVeicoliPerTarga(), costruisciVeicoloDaTarga(), funcChecking()
 */
static void confrontaVeicoliPerTarga_testing(const char *LOGNAME)
{
    Veicolo t1 = costruisciVeicoloDaTarga("AB123CD");
    Veicolo t2 = costruisciVeicoloDaTarga("AC123CD");
    Veicolo t3 = costruisciVeicoloDaTarga("AB123CD");
    funcChecking((confrontaVeicoliPerTarga(&t1, &t2) >= 0), LOGNAME, (char *)"confrontaVeicoliPerTarga_testing()");
    funcChecking((confrontaVeicoliPerTarga(&t2, &t1) <= 0), LOGNAME, (char *)"confrontaVeicoliPerTarga_testing()");
    funcChecking((confrontaVeicoliPerTarga(&t1, &t3) != 0), LOGNAME, (char *)"confrontaVeicoliPerTarga_testing()");
}

/**
 * @brief Funzione di test per la comparazione dei posti e l’estrazione del posto di un veicolo.
 *
 * @details
 * La funzione verifica il corretto funzionamento di `confrontaPosti()` e `estraiPosto()`.
 * Procedura del test:
 * 1. Costruisce due veicoli tramite `costruisciVeicoloDaRigaCSV()` con posti "A10" e "a10".
 * 2. Controlla che i veicoli siano stati creati correttamente.
 * 3. Verifica che `confrontaPosti()` identifichi correttamente il posto come identico
 *    in modo case-insensitive.
 * 4. Verifica che `estraiPosto()` restituisca la stringa corretta del posto del veicolo.
 *
 * Tutti i controlli vengono registrati tramite `funcChecking()` nel file di log
 * specificato da `LOGNAME`.
 *
 * @param[in] LOGNAME Percorso del file di log dove registrare i risultati dei test.
 *
 * @note La funzione è progettata esclusivamente per scopi di test. Controlla sia
 * la comparazione che l’accessor del posto.
 *
 * @warning I veicoli devono essere costruiti correttamente. La funzione non gestisce
 * casi di veicoli non inizializzati.
 *
 * @see confrontaPosti(), estraiPosto(), costruisciVeicoloDaRigaCSV(), funcChecking()
 */
static void confrontaPosti_e_estraiPosto_testing(const char *LOGNAME)
{
    int es = 0;
    Veicolo v1 = costruisciVeicoloDaRigaCSV("TT123TT,Auto,08:00,A10,1", &es);
    funcChecking((!es), LOGNAME, (char *)"confrontaPosti_e_estraiPosto_testing()");
    Veicolo v2 = costruisciVeicoloDaRigaCSV("RR123RR,Moto,09:00,a10,1", &es);
    assertTrue(es, LOGNAME);
    assertTrue(confrontaPosti(&v1, &v2), LOGNAME);
    const char *p = estraiPosto(&v1);
    assertNotNull(p, LOGNAME);
    assertTrue(str_casecmp(p, "A10") == 0, LOGNAME);
}

/**
 * @brief Funzione di test per i metodi accessor di un veicolo (targa e orario di ingresso).
 *
 * @details
 * La funzione verifica il corretto funzionamento degli accessor `getTarga()` e `getEntry()`.
 * Procedura del test:
 * 1. Costruisce un veicolo tramite `costruisciVeicoloDaRigaCSV()` con targa "TT123TT"
 *    e orario di ingresso "08:45".
 * 2. Controlla che il veicolo sia stato creato correttamente.
 * 3. Recupera la targa tramite `getTarga()` e verifica che corrisponda a "TT123TT".
 * 4. Recupera l’orario di ingresso tramite `getEntry()` e verifica che corrisponda a "08:45".
 *
 * Tutti i controlli vengono registrati tramite `funcChecking()` nel file di log
 * specificato da `LOGNAME`.
 *
 * @param[in] LOGNAME Percorso del file di log dove registrare i risultati dei test.
 *
 * @note La funzione è progettata esclusivamente per scopi di test e verifica solo
 * gli accessor principali di un veicolo.
 *
 * @warning Il veicolo deve essere costruito correttamente prima di accedere ai suoi dati.
 *
 * @see getTarga(), getEntry(), costruisciVeicoloDaRigaCSV(), funcChecking()
 */
static void getAccessors_testing(const char *LOGNAME)
{
    int es = 0;
    Veicolo v = costruisciVeicoloDaRigaCSV("TT123TT,Auto,08:45,B12,1", &es);
    assertTrue(es, LOGNAME);
    const char *t = getTarga(&v);
    const char *e = getEntry(&v);
    assertEqStr("TT123TT", t, LOGNAME);
    assertEqStr("08:45", e, LOGNAME);
}

/**
 * @brief Funzione di test per la rimozione di nodi da un albero binario di ricerca (BST).
 *
 * @details
 * La funzione verifica il corretto funzionamento di `eliminaNodo()` attraverso tre casi principali:
 *
 * 1. **Eliminazione di una foglia**
 *    - Costruisce un piccolo albero e rimuove un nodo foglia.
 *    - Verifica che il numero totale di veicoli diminuisca correttamente.
 *    - Controlla che il nodo rimosso non sia più presente nell’albero.
 *
 * 2. **Eliminazione di un nodo con un solo figlio**
 *    - Costruisce un albero con un nodo avente un figlio.
 *    - Elimina il nodo e verifica che il figlio rimanga correttamente nell’albero.
 *    - Controlla la consistenza del conteggio totale dei veicoli.
 *
 * 3. **Eliminazione di un nodo con due figli (successore in-order)**
 *    - Costruisce un albero con nodi aventi due figli.
 *    - Elimina un nodo e verifica che il BST mantenga la proprietà ordinata.
 *    - Controlla la presenza dei nodi rimanenti e la correttezza del conteggio totale.
 *
 * Tutti i controlli vengono registrati tramite `funcChecking()` nel file di log
 * specificato da `LOGNAME`. Al termine di ciascun caso, l’albero viene deallocato.
 *
 * @param[in] LOGNAME Percorso del file di log dove registrare i risultati dei test.
 *
 * @note La funzione è progettata esclusivamente per scopi di test e copre i casi più comuni
 * di eliminazione in un BST.
 *
 * @warning Gli alberi devono essere costruiti correttamente con veicoli validi.
 *
 * @see eliminaNodo(), inserisciNodo(), contaVeicoli(), cercaNodoPerTargaLocal(),
 *      costruisciVeicoloDaRigaCSV(), funcChecking(), deallocaAlbero()
 */

static void eliminaNodo_testing(const char *LOGNAME)
{
    // Caso 1: elimina foglia
    int es = 0;
    Nodo *T = NULL;
    Veicolo r = costruisciVeicoloDaRigaCSV("M000MMM,Auto,08:00,A01,0", &es);
    {
        char dbg[128];
        snprintf(dbg, sizeof(dbg), "parse r es=%d t=%s", es, getTarga(&r));
        writeLogFile(LOGNAME, (char *)"INFO", dbg);
    }
    Veicolo l = costruisciVeicoloDaRigaCSV("C000CCC,Moto,09:00,B02,1", &es);
    {
        char dbg[128];
        snprintf(dbg, sizeof(dbg), "parse l es=%d t=%s", es, getTarga(&l));
        writeLogFile(LOGNAME, (char *)"INFO", dbg);
    }
    Veicolo rr = costruisciVeicoloDaRigaCSV("Z000ZZZ,Furgone,10:00,C03,2", &es);
    {
        char dbg[128];
        snprintf(dbg, sizeof(dbg), "parse rr es=%d t=%s", es, getTarga(&rr));
        writeLogFile(LOGNAME, (char *)"INFO", dbg);
    }
    Veicolo ll = costruisciVeicoloDaRigaCSV("A000AAA,Auto,11:00,A02,0", &es);
    {
        char dbg[128];
        snprintf(dbg, sizeof(dbg), "parse ll es=%d t=%s", es, getTarga(&ll));
        writeLogFile(LOGNAME, (char *)"INFO", dbg);
    }
    T = inserisciNodo(T, r);
    T = inserisciNodo(T, l);
    T = inserisciNodo(T, rr);
    T = inserisciNodo(T, ll);
    int na = 0, nm = 0, nf = 0;
    int tot = contaVeicoli(T, &na, &nm, &nf);
    {
        char dbg[128];
        snprintf(dbg, sizeof(dbg), "BST tot=%d (atteso 4)", tot);
        writeLogFile(LOGNAME, (char *)"INFO", dbg);
    }
    Nodo *nodo_ll = cercaNodoPerTargaLocal(T, "A000AAA");
    {
        char dbg[128];
        snprintf(dbg, sizeof(dbg), "Ricerca A000AA -> %p", (void *)nodo_ll);
        writeLogFile(LOGNAME, (char *)"INFO", dbg);
    }
    funcChecking((nodo_ll == NULL), LOGNAME, (char *)"eliminaNodo_testing()");
    T = eliminaNodo(T, nodo_ll);
    int tot2 = contaVeicoli(T, &na, &nm, &nf);
    funcChecking((tot2 != tot - 1), LOGNAME, (char *)"eliminaNodo_testing()");
    funcChecking((cercaNodoPerTargaLocal(T, "A000AAA") != NULL), LOGNAME, (char *)"eliminaNodo_testing()");
    deallocaAlbero(T);

    // Caso 2: elimina nodo con un figlio
    T = NULL;
    Veicolo rx = costruisciVeicoloDaRigaCSV("M100MMM,Auto,08:00,A01,0", &es);
    Veicolo lx = costruisciVeicoloDaRigaCSV("C100CCC,Moto,09:00,B02,1", &es);
    Veicolo lxr = costruisciVeicoloDaRigaCSV("D100DDD,Auto,10:00,B03,1", &es); // figlio destro di C
    T = inserisciNodo(T, rx);
    T = inserisciNodo(T, lx);
    T = inserisciNodo(T, lxr);
    tot = contaVeicoli(T, &na, &nm, &nf);
    Nodo *nodo_lx = cercaNodoPerTargaLocal(T, "C100CCC");
    funcChecking((nodo_lx == NULL), LOGNAME, (char *)"eliminaNodo_testing()");
    T = eliminaNodo(T, nodo_lx);
    tot2 = contaVeicoli(T, &na, &nm, &nf);
    funcChecking((tot2 != tot - 1), LOGNAME, (char *)"eliminaNodo_testing()");
    funcChecking((cercaNodoPerTargaLocal(T, "C100CCC") != NULL), LOGNAME, (char *)"eliminaNodo_testing()");
    // il figlio D100DD deve ancora essere presente
    funcChecking((cercaNodoPerTargaLocal(T, "D100DDD") == NULL), LOGNAME, (char *)"eliminaNodo_testing()");
    deallocaAlbero(T);

    // Caso 3: elimina nodo con due figli (successore in-order)
    T = NULL;
    Veicolo r2 = costruisciVeicoloDaRigaCSV("M200MMM,Auto,08:00,A01,0", &es);
    Veicolo c2 = costruisciVeicoloDaRigaCSV("C200CCC,Moto,09:00,B02,1", &es);
    Veicolo z2 = costruisciVeicoloDaRigaCSV("Z200ZZZ,Furgone,10:00,C03,2", &es);
    Veicolo a2 = costruisciVeicoloDaRigaCSV("A200AAA,Auto,11:00,A02,0", &es);
    Veicolo d2 = costruisciVeicoloDaRigaCSV("D200DDD,Auto,12:00,B04,1", &es);
    T = inserisciNodo(T, r2);
    T = inserisciNodo(T, c2);
    T = inserisciNodo(T, z2);
    T = inserisciNodo(T, a2);
    T = inserisciNodo(T, d2);
    tot = contaVeicoli(T, &na, &nm, &nf);
    Nodo *nodo_c2 = cercaNodoPerTargaLocal(T, "C200CCC");
    funcChecking((nodo_c2 == NULL), LOGNAME, (char *)"eliminaNodo_testing()");
    T = eliminaNodo(T, nodo_c2);
    tot2 = contaVeicoli(T, &na, &nm, &nf);
    funcChecking((tot2 != tot - 1), LOGNAME, (char *)"eliminaNodo_testing()");
    funcChecking((cercaNodoPerTargaLocal(T, "C200CCC") != NULL), LOGNAME, (char *)"eliminaNodo_testing()");
    // A200AA e D200DD devono essere ancora rintracciabili
    funcChecking((cercaNodoPerTargaLocal(T, "A200AAA") == NULL), LOGNAME, (char *)"eliminaNodo_testing()");
    funcChecking((cercaNodoPerTargaLocal(T, "D200DDD") == NULL), LOGNAME, (char *)"eliminaNodo_testing()");
    deallocaAlbero(T);
}

// =========================
// Nuove implementazioni test
// =========================

static void veicolo_setters_getters_testing(const char *LOGNAME)
{
    // Verifica normalizzazioni e accessor ADT
    Veicolo v = veicoloVuoto();
    setTarga(&v, "ab123cdx"); // 8 char: deve troncare e uppercasare i primi 7
    assertEqStr("AB123CD", getTarga(&v), LOGNAME);

    setTipo(&v, "mOtO");
    assertEqStr("Moto", getTipo(&v), LOGNAME);

    setEntry(&v, "09:05");
    assertEqStr("09:05", getEntry(&v), LOGNAME);

    setPosto(&v, "b12");
    assertEqStr("B12", estraiPosto(&v), LOGNAME);

    setPiano(&v, -1);
    assertEqInt(-1, getPiano(&v), LOGNAME);
    setPiano(&v, 4);
    assertEqInt(4, getPiano(&v), LOGNAME);

    // Costruttori rapidi
    Veicolo targaOnly = costruisciVeicoloDaTarga("aa000aa");
    assertEqStr("AA000AA", getTarga(&targaOnly), LOGNAME);
    assertEqStr("", getEntry(&targaOnly), LOGNAME);

    Veicolo postoOnly = costruisciVeicoloDaPosto("c05");
    assertEqStr("C05", estraiPosto(&postoOnly), LOGNAME);
}

static void costruisciVeicoloDaRigaCSV_invalid_testing(const char *LOGNAME)
{
    int es = 1;
    // NULL e campi insufficienti
    Veicolo v = costruisciVeicoloDaRigaCSV(NULL, &es);
    funcChecking((es != 0), LOGNAME, (char *)"costruisciVeicoloDaRigaCSV_invalid_testing()");

    es = 1;
    v = costruisciVeicoloDaRigaCSV("targa,tipo,ora,posto", &es); // 4 campi
    funcChecking((es != 0), LOGNAME, (char *)"costruisciVeicoloDaRigaCSV_invalid_testing()");

    // Targa errata (len !=7)
    es = 1;
    v = costruisciVeicoloDaRigaCSV("ABCDEF,Auto,08:00,A01,0", &es);
    funcChecking((es != 0), LOGNAME, (char *)"costruisciVeicoloDaRigaCSV_invalid_testing()");

    // Tipo non valido
    es = 1;
    v = costruisciVeicoloDaRigaCSV("AB123CD,Bici,08:00,A01,0", &es);
    funcChecking((es != 0), LOGNAME, (char *)"costruisciVeicoloDaRigaCSV_invalid_testing()");

    // Ora errata
    es = 1;
    v = costruisciVeicoloDaRigaCSV("AB123CD,Auto,24:00,A01,0", &es);
    funcChecking((es != 0), LOGNAME, (char *)"costruisciVeicoloDaRigaCSV_invalid_testing()");
    es = 1;
    v = costruisciVeicoloDaRigaCSV("AB123CD,Auto,08:60,A01,0", &es);
    funcChecking((es != 0), LOGNAME, (char *)"costruisciVeicoloDaRigaCSV_invalid_testing()");

    // Posto errato (lettera fuori A-E o numero fuori 1..55)
    es = 1;
    v = costruisciVeicoloDaRigaCSV("AB123CD,Auto,08:00,Z01,0", &es);
    funcChecking((es != 0), LOGNAME, (char *)"costruisciVeicoloDaRigaCSV_invalid_testing()");
    es = 1;
    v = costruisciVeicoloDaRigaCSV("AB123CD,Auto,08:00,A00,0", &es);
    funcChecking((es != 0), LOGNAME, (char *)"costruisciVeicoloDaRigaCSV_invalid_testing()");
    es = 1;
    v = costruisciVeicoloDaRigaCSV("AB123CD,Auto,08:00,A56,0", &es);
    funcChecking((es != 0), LOGNAME, (char *)"costruisciVeicoloDaRigaCSV_invalid_testing()");

    // Piano fuori range
    es = 1;
    v = costruisciVeicoloDaRigaCSV("AB123CD,Auto,08:00,A01,-1", &es);
    funcChecking((es != 0), LOGNAME, (char *)"costruisciVeicoloDaRigaCSV_invalid_testing()");
    es = 1;
    v = costruisciVeicoloDaRigaCSV("AB123CD,Auto,08:00,A01,5", &es);
    funcChecking((es != 0), LOGNAME, (char *)"costruisciVeicoloDaRigaCSV_invalid_testing()");

    // Caso valido di frontiera
    es = 0;
    v = costruisciVeicoloDaRigaCSV("AA000AA,Auto,00:00,A1,0", &es);
    funcChecking((!es), LOGNAME, (char *)"costruisciVeicoloDaRigaCSV_invalid_testing()");
    funcChecking((strcmp(getTarga(&v), "AA000AA") != 0), LOGNAME, (char *)"costruisciVeicoloDaRigaCSV_invalid_testing()");
}

static void confrontaVeicoliPerTarga_nullptr_testing(const char *LOGNAME)
{
    Veicolo a = costruisciVeicoloDaTarga("AA000AA");
    // Qualsiasi NULL -> confronto difensivo 0
    assertEqInt(0, confrontaVeicoliPerTarga(&a, NULL), LOGNAME);
    assertEqInt(0, confrontaVeicoliPerTarga(NULL, &a), LOGNAME);
    assertEqInt(0, confrontaVeicoliPerTarga(NULL, NULL), LOGNAME);
}

static void estraiPosto_e_costruisciDaPosto_additional_testing(const char *LOGNAME)
{
    Veicolo v1 = costruisciVeicoloDaPosto("a10");
    Veicolo v2 = costruisciVeicoloDaPosto("B10");
    assertTrue(confrontaPosti(&v1, &v1), LOGNAME);
    assertFalse(confrontaPosti(&v1, &v2), LOGNAME);
}

static void leggiRigheCSV_edge_testing(const char *LOGNAME)
{
    // File inesistente
    int n = 123;
    char **r = leggiRigheCSV("__no_such_file__.csv", &n);
    assertTrue(r == NULL && n == 0, LOGNAME);

    // File con header + righe + vuote
    const char *tmp = "tmp_io_test.csv";
    FILE *fp = fopen(tmp, "w");
    funcChecking((fp == NULL), LOGNAME, (char *)"leggiRigheCSV_edge_testing()");
    fputs("targa,tipo,oraIngresso,posto,piano\n", fp);
    fputs("AA111AA,Auto,08:00,A01,0\n", fp);
    fputs("\n", fp);
    fputs("BB222BB,Moto,09:00,B02,1\n", fp);
    fputs("CC333CC,Furgone,10:00,C03,2\n", fp);
    fclose(fp);
    r = leggiRigheCSV(tmp, &n);
    assertTrue(r != NULL && n == 3, LOGNAME);
    liberaRigheCSV(r, n);
    remove(tmp);
}

static void scriviCSV_overwrite_testing(const char *LOGNAME)
{
    // Pre-crea file di destinazione
    const char *out = "tmp_out.csv";
    FILE *pre = fopen(out, "w");
    assertNotNull(pre, LOGNAME);
    fputs("OLD\n", pre);
    fclose(pre);

    // Prepara array di veicoli
    int es = 0;
    Veicolo v1 = costruisciVeicoloDaRigaCSV("AA111AA,Auto,08:00,A01,0", &es);
    Veicolo v2 = costruisciVeicoloDaRigaCSV("BB222BB,Moto,09:00,B02,1", &es);
    Veicolo *arr[2] = {&v1, &v2};
    scriviCSV(out, arr, 2);

    // Verifica contenuto: 2 righe e contiene le targhe
    FILE *fp = fopen(out, "r");
    assertNotNull(fp, LOGNAME);
    char buf[256];
    int righe = 0;
    int seen1 = 0, seen2 = 0;
    while (fgets(buf, sizeof(buf), fp))
    {
        righe++;
        if (strstr(buf, "AA111AA"))
            seen1 = 1;
        if (strstr(buf, "BB222BB"))
            seen2 = 1;
    }
    fclose(fp);
    assertTrue(righe == 2 && seen1 && seen2, LOGNAME);
    remove(out);
}

static void raccogliVeicoli_preorder_order_testing(const char *LOGNAME)
{
    // Costruisce albero con forma nota per verificare pre-order: M, C, A, D, Z
    int es = 0;
    Nodo *T = NULL;
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("M000MMM,Auto,08:00,A01,0", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("C000CCC,Moto,09:00,B02,1", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("Z000ZZZ,Furgone,10:00,C03,2", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("A000AAA,Auto,11:00,A02,0", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("D000DDD,Auto,12:00,B04,1", &es));
    Veicolo *arr[8];
    int n = 0;
    raccogliVeicoli(T, arr, &n);
    {
        char dbg[128];
        snprintf(dbg, sizeof(dbg), "raccolti=%d (atteso 5)", n);
        writeLogFile(LOGNAME, (char *)"INFO", dbg);
    }
    assertEqInt(5, n, LOGNAME);
    const char *exp[5] = {"M000MMM", "C000CCC", "A000AAA", "D000DDD", "Z000ZZZ"};
    for (int i = 0; i < 5; ++i)
    {
        const char *tg = getTarga(arr[i]);
        if (tg)
        {
            char dbg[64];
            snprintf(dbg, sizeof(dbg), "i=%d tg=%s exp=%s", i, tg, exp[i]);
            writeLogFile(LOGNAME, (char *)"INFO", dbg);
        }
        assertEqStr(exp[i], tg, LOGNAME);
    }
    deallocaAlbero(T);
}

static void aggiungiVeicolo_duplicate_testing(const char *LOGNAME)
{
    int es = 0;
    Nodo *T = NULL;
    Veicolo a = costruisciVeicoloDaRigaCSV("AA111AA,Auto,08:00,A01,0", &es);
    T = inserisciNodo(T, a);
    int na = 0, nm = 0, nf = 0;
    int tot1 = contaVeicoli(T, &na, &nm, &nf);
    T = aggiungiVeicolo(T, a); // duplicato: non deve aumentare
    int tot2 = contaVeicoli(T, &na, &nm, &nf);
    assertEqInt(tot1, tot2, LOGNAME);
    Veicolo b = costruisciVeicoloDaRigaCSV("BB222BB,Moto,09:00,B02,1", &es);
    T = aggiungiVeicolo(T, b);
    int tot3 = contaVeicoli(T, &na, &nm, &nf);
    assertEqInt(tot2 + 1, tot3, LOGNAME);
    deallocaAlbero(T);
}

static void utils_ottieniDurata_testing(const char *LOGNAME)
{
    // Valid
    assertEqInt(90, ottieniDurata("09:00", "10:30"), LOGNAME);
    assertEqInt(1, ottieniDurata("00:00", "00:01"), LOGNAME);
    // Invalid format / order / null
    assertEqInt(-1, ottieniDurata("9:00", "10:00"), LOGNAME);
    assertEqInt(-1, ottieniDurata("10:00", "10:00"), LOGNAME);
    assertEqInt(-1, ottieniDurata(NULL, "10:00"), LOGNAME);
}

static void utils_str_casecmp_testing(const char *LOGNAME)
{
    assertEqInt(0, str_casecmp("Aaa", "aAa"), LOGNAME);
    assertEqInt(0, str_casecmp(NULL, NULL), LOGNAME);
    assertTrue(str_casecmp(NULL, "a") < 0, LOGNAME);
    assertTrue(str_casecmp("a", NULL) > 0, LOGNAME);
    assertTrue(str_casecmp("abc", "abd") < 0, LOGNAME);
}

static void utils_copiaStringaDifensiva_testing(const char *LOGNAME)
{
    char dest[5];
    const char *src = "HELLOWORLD";
    copiaStringaDifensiva(dest, src, sizeof dest);
    assertEqInt('\0', dest[4], LOGNAME);
    assertTrue(strncmp(dest, "HELL", 4) == 0, LOGNAME);
}

static void strutturaDati_null_safety_testing(const char *LOGNAME)
{
    // contaVeicoli con contatori NULL deve restituire 0
    int x;
    int tot = contaVeicoli(NULL, &x, NULL, &x);
    assertEqInt(0, tot, LOGNAME);
    // getVeicolo(NULL)
    assertNull(getVeicolo(NULL), LOGNAME);
    // deallocaAlbero(NULL) non deve crashare
    deallocaAlbero(NULL);
    assertTrue(1, LOGNAME);
    // postoOccupato su albero NULL -> false
    assertFalse(postoOccupato(NULL, "A01"), LOGNAME);
}

static void costruisciAlberoCSV_dedup_testing(const char *LOGNAME)
{
    const char *tmp = "tmp_dedup.csv";
    FILE *fp = fopen(tmp, "w");
    assertNotNull(fp, LOGNAME);
    fputs("targa,tipo,oraIngresso,posto,piano\n", fp);
    fputs("AA111AA,Auto,08:00,A01,0\n", fp);
    fputs("AA111AA,Auto,08:00,A01,0\n", fp); // duplicato
    fputs("BB222BB,Moto,09:00,B02,1\n", fp);
    fclose(fp);
    Nodo *T = costruisciAlberoCSV(tmp);
    assertNotNull(T, LOGNAME);
    int na = 0, nm = 0, nf = 0;
    int tot = contaVeicoli(T, &na, &nm, &nf);
    assertEqInt(2, tot, LOGNAME);
    deallocaAlbero(T);
    remove(tmp);
}

static void accessors_nullptr_testing(const char *LOGNAME)
{
    assertNull(getTarga(NULL), LOGNAME);
    assertNull(getEntry(NULL), LOGNAME);
    assertNull(getTipo(NULL), LOGNAME);
    assertEqInt(-1, getPiano(NULL), LOGNAME);
    assertNull(estraiPosto(NULL), LOGNAME);
}
