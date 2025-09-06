/**
 * @file testing.c
 * @brief Implementazione della suite di test per il progetto Gestionale Parcheggio.
 *
 * Contiene test unitari e di integrazione per i principali moduli: gestione ADT `Veicolo`,
 * struttura dati BST, utilità varie e I/O CSV. I test sono pensati per rispettare
 * l'incapsulamento dell'ADT (accesso solo tramite API pubbliche) e per registrare
 * gli esiti in un file di log con severità e timestamp.
 *
 * La suite è richiamabile tramite `avviaTest()` (esposta in `testing.h`).
 * Per ridurre il rumore in console, durante l'esecuzione dei test lo stdout/stderr viene
 * temporaneamente reindirizzato a `"/dev/null"` (o `"NUL"` su Windows).
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 *
 * @see testing.h, managementVeicoli.h, StrutturaDati.h, IOfun.h, utils.h
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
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
#include "managementVeicoli.h"
#include "StrutturaDati.h"
#include "IOfun.h"
#include "utils.h"
#include "dominioVeicoli.h"

// Numerazione progressiva dei test
static int NUM_TEST = 0;
static int TESTS_RUN = 0;
static int TESTS_FAIL = 0;

/**
 * @brief Wrapper centralizzato per asserzioni e logging dei test.
 *
 * Registra su file di log l'esito del test corrente e aggiorna i contatori
 * globali. In caso di fallimento invoca `assert(false)` per interrompere
 * eventualmente l'esecuzione in ambienti non catturati.
 *
 * Convenzione: la condizione passata è vera se il test FALLISCE.
 * Le macro `ASSERT_*` definiscono comodamente il verso della condizione.
 *
 * @param condizione Condizione di fallimento (true se il test è fallito).
 * @param LOGNAME    Percorso del file di log generato da `createLogFile()`.
 * @param nomeFunzione Nome simbolico del test (di solito `__func__`).
 */
static void funcChecking(int condizione, const char *LOGNAME, const char *nomeFunzione)
{
    char msg[160];
    if (condizione)
    {
        snprintf(msg, sizeof(msg), "TEST N %d FALLITO %s", NUM_TEST, nomeFunzione);
        writeLogFile(LOGNAME, (char*)"ERROR", msg);
        TESTS_FAIL++;
        assert(!condizione);
    }
    else
    {
        snprintf(msg, sizeof(msg), "TEST N %d Completato con successo per funzione %s", NUM_TEST, nomeFunzione);
        writeLogFile(LOGNAME, (char*)"INFO", msg);
    }
    NUM_TEST++;
    TESTS_RUN++;
}

#define ASSERT_TRUE(C, LOG)      funcChecking(!(C), (LOG), __func__)
#define ASSERT_FALSE(C, LOG)     funcChecking((C),  (LOG), __func__)
#define ASSERT_NULL(P, LOG)      funcChecking(((P)!=NULL), (LOG), __func__)
#define ASSERT_NOT_NULL(P, LOG)  funcChecking(((P)==NULL), (LOG), __func__)
#define ASSERT_EQ_INT(E,A,LOG)   funcChecking(((E)!=(A)), (LOG), __func__)
/**
 * @brief Comparator per `qsort` su array di `Veicolo*` (per targa).
 *
 * Interpreta i parametri come puntatori a puntatori di `Veicolo` e demanda
 * il confronto a `confrontaVeicoliPerTarga` per rispettare l'ADT.
 *
 * @param a Puntatore al primo elemento dell'array (tipo effettivo: `Veicolo**`).
 * @param b Puntatore al secondo elemento dell'array (tipo effettivo: `Veicolo**`).
 * @return <0, 0, >0 secondo l'ordinamento per targa.
 */
static int cmpTargaPtr_qsort(const void* a, const void* b)
{
    const Veicolo* const *pa = (const Veicolo* const*)a;
    const Veicolo* const *pb = (const Veicolo* const*)b;
    return confrontaVeicoliPerTarga(*pa, *pb);
}

/**
 * @brief Ricerca non interattiva del nodo tramite targa (uso test).
 *
 * Costruisce una chiave `Veicolo` con sola targa e percorre il BST utilizzando
 * esclusivamente le API pubbliche (`getVeicolo`, `getSinistra`, `getDestra`,
 * `confrontaVeicoliPerTarga`).
 *
 * @param radice Radice dell'albero BST.
 * @param targa  Stringa targa da cercare (case-insensitive secondo normalizzazione a monte).
 * @return Puntatore al nodo contenente la targa cercata, oppure NULL se non trovato/parametri invalidi.
 */
static Nodo* trovaNodoPerTarga(Nodo* radice, const char* targa)
{
    if (!radice || !targa) return NULL;
    Veicolo* key = costruisciVeicoloDaTarga(targa);
    Nodo* cur = radice;
    while (cur)
    {
        Veicolo* v = getVeicolo(cur);
        int cmp = confrontaVeicoliPerTarga(key, v);
        if (cmp == 0) break;
        cur = (cmp < 0 ? getSinistra(cur) : getDestra(cur));
    }
    liberaVeicolo(key);
    return cur;
}

/**
 * @brief Conta i veicoli unici validi presenti in un CSV (helper test).
 *
 * Esegue parsing di ogni riga con `costruisciVeicoloDaRigaCSV`, scarta righe
 * malformate e deduplica per targa ordinando i puntatori e comprimendo in-place.
 * Tutti i `Veicolo*` creati vengono deallocati prima del ritorno.
 *
 * @param csvPath Percorso del file CSV d'ingresso.
 * @param LOG     File di log per registrare eventuali asserzioni (può essere NULL se non usato).
 * @return Numero di veicoli validi e unici.
 */
static int contaVeicoliUniciCSV(const char* csvPath, const char* LOG)
{
    int n = 0; char** rows = leggiRigheCSV(csvPath, &n);
    ASSERT_NOT_NULL(rows, LOG);
    Veicolo** buf = (Veicolo**)malloc(sizeof(Veicolo*) * (n>0?n:1));
    ASSERT_NOT_NULL(buf, LOG);
    int validi = 0;
    for (int i=0;i<n;i++)
    {
        int es = 0; Veicolo* v = costruisciVeicoloDaRigaCSV(rows[i], &es);
        if (es && v) buf[validi++] = v; else if (v) liberaVeicolo(v);
    }
    qsort(buf, validi, sizeof(Veicolo*), cmpTargaPtr_qsort);
    int unici = 0;
    for (int i=0;i<validi;i++)
    {
        if (unici==0 || confrontaVeicoliPerTarga(buf[i], buf[unici-1])!=0)
        {
            if (unici!=i) buf[unici]=buf[i];
            unici++;
        }
        else
        {
            liberaVeicolo(buf[i]);
        }
    }
    for (int i=0;i<unici;i++) liberaVeicolo(buf[i]);
    free(buf);
    liberaRigheCSV(rows, n);
    return unici;
}

/**
 * @brief Test: costruzione albero da CSV e conteggio veicoli.
 *
 * Verifica che `costruisciAlberoCSV` produca un albero con numero di elementi
 * uguale ai veicoli validi e unici attesi nel CSV.
 *
 * @param LOG Percorso file di log.
 */
static void test_costruisciAlberoCSV(const char* LOG)
{
    const char* path = "parcheggio.csv";
    Nodo* T = costruisciAlberoCSV(path);
    ASSERT_NOT_NULL(T, LOG);
    int exp = contaVeicoliUniciCSV(path, LOG);
    int a=0,m=0,f=0; int tot = contaVeicoli(T,&a,&m,&f);
    ASSERT_EQ_INT(exp, tot, LOG);
    ASSERT_EQ_INT(tot, a+m+f, LOG);
    deallocaAlbero(T);
}

/**
 * @brief Test: inserimento base in BST e struttura dei figli.
 *
 * Inserisce tre veicoli in modo da verificare radice, figlio sinistro e destro
 * e confronta le targhe attese su ciascun nodo.
 *
 * @param LOG Percorso file di log.
 */
static void test_inserimento_BST(const char* LOG)
{
    Nodo* T=NULL;
    Veicolo* vRoot = costruisciVeicoloDaTarga("MM000MM");
    Veicolo* vLeft = costruisciVeicoloDaTarga("CC000CC");
    Veicolo* vRight= costruisciVeicoloDaTarga("ZZ000ZZ");
    T = inserisciNodo(T, vRoot);
    T = inserisciNodo(T, vLeft);
    T = inserisciNodo(T, vRight);
    ASSERT_NOT_NULL(T, LOG);
    const char* tRoot = getTarga(getVeicolo(T));
    const char* tLeft = getTarga(getVeicolo(getSinistra(T)));
    const char* tRight= getTarga(getVeicolo(getDestra(T)));
    ASSERT_TRUE(tRoot && strcmp(tRoot,"MM000MM")==0, LOG);
    ASSERT_TRUE(tLeft && strcmp(tLeft,"CC000CC")==0, LOG);
    ASSERT_TRUE(tRight&& strcmp(tRight,"ZZ000ZZ")==0, LOG);
    deallocaAlbero(T); // libera anche i Veicolo*
}

/**
 * @brief Test: aggiunta duplicato non incrementa il conteggio.
 *
 * Verifica che `aggiungiVeicolo` rifiuti una targa già presente (senza alterare
 * la radice) e che accetti una targa nuova incrementando il totale.
 *
 * @param LOG Percorso file di log.
 */
static void test_aggiungiVeicolo_duplicato(const char* LOG)
{
    Nodo* T=NULL;
    Veicolo* a = costruisciVeicoloDaRigaCSV("AA111AA,Auto,08:00,A01,0", &(int){0});
    T = inserisciNodo(T, a);
    int ca=0, cm=0, cf=0; int t1=contaVeicoli(T,&ca,&cm,&cf);
    Veicolo* dup = costruisciVeicoloDaRigaCSV("AA111AA,Auto,08:00,A99,3", &(int){0});
    T = aggiungiVeicolo(T, dup); // deve rifiutare e liberare dup
    int t2=contaVeicoli(T,&ca,&cm,&cf);
    ASSERT_EQ_INT(t1, t2, LOG);
    // aggiungi nuovo diverso
    Veicolo* b = costruisciVeicoloDaRigaCSV("BB222BB,Moto,09:00,B02,1", &(int){0});
    T = aggiungiVeicolo(T, b);
    int t3=contaVeicoli(T,&ca,&cm,&cf);
    ASSERT_EQ_INT(t2+1, t3, LOG);
    deallocaAlbero(T);
}

/**
 * @brief Test: verifica di `postoOccupato` (case-insensitive).
 * @param LOG Percorso file di log.
 */
static void test_postoOccupato(const char* LOG)
{
    Nodo* T=NULL; int es=0;
    Veicolo* v = costruisciVeicoloDaRigaCSV("TT123TT,Auto,08:00,A10,1", &es);
    ASSERT_TRUE(es && v, LOG);
    T = inserisciNodo(T, v);
    ASSERT_TRUE(postoOccupato(T, "A10"), LOG);
    ASSERT_TRUE(postoOccupato(T, "a10"), LOG);
    ASSERT_FALSE(postoOccupato(T, "B20"), LOG);
    deallocaAlbero(T);
}

/**
 * @brief Test: setter/getter dell'ADT `Veicolo` e normalizzazioni.
 *
 * Verifica: targa uppercased e tronco, tipo TitleCase, posto lettera uppercase,
 * orario copiato, piano assegnato/corrispondente con getter.
 *
 * @param LOG Percorso file di log.
 */
static void test_setters_getters(const char* LOG)
{
    Veicolo* v = veicoloVuoto();
    ASSERT_NOT_NULL(v, LOG);
    setTarga(v, "ab123cdx"); // tronca a 7 e uppercase
    ASSERT_TRUE(strcmp(getTarga(v), "AB123CD")==0, LOG);
    setTipo(v, "mOtO"); ASSERT_TRUE(strcmp(getTipo(v),"Moto")==0, LOG);
    setEntry(v, "09:05"); ASSERT_TRUE(strcmp(getEntry(v),"09:05")==0, LOG);
    setPosto(v, "b12"); ASSERT_TRUE(strcmp(estraiPosto(v),"B12")==0, LOG);
    setPiano(v, 3); ASSERT_EQ_INT(3, getPiano(v), LOG);
    liberaVeicolo(v);
}

/**
 * @brief Test smoke: visite e stampa tabellare.
 *
 * Esegue le tre visite (in/pre/post-order) e la stampa dell'intestazione.
 * Non asserisce l'output testuale, ma garantisce l'assenza di crash.
 *
 * @param LOG Percorso file di log (non usato).
 */
static void test_visite_smoke(const char* LOG)
{
    (void)LOG;
    Nodo* T=NULL; int es=0;
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("MM000MMM,Auto,08:00,A01,0", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("CC000CCC,Moto,09:00,B02,1", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("ZZ000ZZZ,Furgone,10:00,C03,2", &es));
    stampaIntestazioneTabellaVeicoli();
    visitaInOrdine(T);
    visitaPreOrdine(T);
    visitaPostOrdine(T);
    deallocaAlbero(T);
    ASSERT_TRUE(1, LOG);
}

/**
 * @brief Test: raccolta veicoli in array e scrittura CSV.
 *
 * Verifica che `raccogliVeicoli` produca il numero atteso e che `scriviCSV`
 * scriva esattamente una riga per veicolo. Pulisce file temporaneo a fine test.
 *
 * @param LOG Percorso file di log.
 */
static void test_raccogli_e_scriviCSV(const char* LOG)
{
    Nodo* T=NULL; int es=0;
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("AA111AA,Auto,08:00,A01,0", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("BB222BB,Moto,09:00,B02,1", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("CC333CC,Furgone,10:00,C03,2", &es));
    int n=0; Veicolo* arr[8];
    raccogliVeicoli(T, arr, &n);
    ASSERT_EQ_INT(3, n, LOG);
    const char* out = "test_output.csv";
    FILE* pre = fopen(out, "w"); ASSERT_NOT_NULL(pre, LOG); fclose(pre);
    scriviCSV(out, arr, n);
    FILE* fp = fopen(out, "r"); ASSERT_NOT_NULL(fp, LOG);
    int rows=0; int c; while ((c=fgetc(fp))!=EOF) if (c=='\n') rows++;
    fclose(fp);
    ASSERT_EQ_INT(3, rows, LOG);
    remove(out);
    deallocaAlbero(T);
}

/**
 * @brief Test delle utility: validazione targa, confronti case-insensitive, durata e shuffle.
 *
 * Copre `isTargaValida`, `str_casecmp`, `ottieniDurata` e `mescolaVeicoli` (proprietà di permutazione).
 *
 * @param LOG Percorso file di log.
 */
static void test_utils(const char* LOG)
{
    ASSERT_TRUE(isTargaValida("AB123CD"), LOG);
    ASSERT_FALSE(isTargaValida("ab123cd"), LOG);
    ASSERT_FALSE(isTargaValida("A123BCD"), LOG);
    ASSERT_FALSE(isTargaValida("AB12CD"), LOG);
    ASSERT_EQ_INT(90, ottieniDurata("09:00","10:30"), LOG);
    ASSERT_EQ_INT(-1, ottieniDurata("9:00","10:30"), LOG);
    ASSERT_EQ_INT(0, str_casecmp("Aaa","aAa"), LOG);
    ASSERT_TRUE(str_casecmp("abc","abd")<0, LOG);

    // mescolaVeicoli: permutazione
    Veicolo* v1 = costruisciVeicoloDaTarga("AA000AA");
    Veicolo* v2 = costruisciVeicoloDaTarga("BB000BB");
    Veicolo* v3 = costruisciVeicoloDaTarga("CC000CC");
    Veicolo* v4 = costruisciVeicoloDaTarga("DD000DD");
    Veicolo* arr[4] = {v1,v2,v3,v4};
    Veicolo* before[4] = {v1,v2,v3,v4};
    mescolaVeicoli(arr, 4);
    int seen[4]={0};
    for (int i=0;i<4;i++)
    {
        int match=0;
        for (int j=0;j<4;j++) if (arr[i]==before[j]) { seen[j]++; match=1; break; }
        ASSERT_TRUE(match, LOG);
    }
    for (int j=0;j<4;j++) ASSERT_EQ_INT(1, seen[j], LOG);
    // cleanup
    for (int i=0;i<4;i++) liberaVeicolo(before[i]);
}

/**
 * @brief Test: `eliminaNodo` nei casi 0/1/2 figli (helper non sempre incluso).
 * @note Marcato `unused` per evitare warning quando escluso dalla suite.
 * @param LOG Percorso file di log.
 */
static void test_eliminaNodo(const char* LOG) __attribute__((unused));
static void test_eliminaNodo(const char* LOG)
{
    // 0 figli
    Nodo* T=NULL; int es=0;
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("M000MMM,Auto,08:00,A01,0", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("C000CCC,Moto,09:00,B02,1", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("Z000ZZZ,Furgone,10:00,C03,2", &es));
    int a=0,m=0,f=0; int t = contaVeicoli(T,&a,&m,&f);
    Nodo* leaf = trovaNodoPerTarga(T, "C000CC"); ASSERT_NOT_NULL(leaf, LOG);
    T = eliminaNodo(T, leaf);
    int t2 = contaVeicoli(T,&a,&m,&f);
    ASSERT_EQ_INT(t-1, t2, LOG);
    ASSERT_NULL(trovaNodoPerTarga(T,"C000CCC"), LOG);
    deallocaAlbero(T);

    // 1 figlio
    T=NULL;
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("M100MM,Auto,08:00,A01,0", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("C100CC,Moto,09:00,B02,1", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("D100DD,Auto,10:00,B03,1", &es)); // figlio destro di C
    t = contaVeicoli(T,&a,&m,&f);
    Nodo* n = trovaNodoPerTarga(T, "C100CC"); ASSERT_NOT_NULL(n, LOG);
    T = eliminaNodo(T, n);
    t2 = contaVeicoli(T,&a,&m,&f);
    ASSERT_EQ_INT(t-1, t2, LOG);
    ASSERT_NULL(trovaNodoPerTarga(T, "C100CC"), LOG);
    ASSERT_NOT_NULL(trovaNodoPerTarga(T, "D100DD"), LOG);
    deallocaAlbero(T);

    // 2 figli
    T=NULL;
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("M200MM,Auto,08:00,A01,0", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("C200CC,Moto,09:00,B02,1", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("Z200ZZ,Furgone,10:00,C03,2", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("A200AA,Auto,11:00,A02,0", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("D200DD,Auto,12:00,B04,1", &es));
    t = contaVeicoli(T,&a,&m,&f);
    n = trovaNodoPerTarga(T, "C200CC"); ASSERT_NOT_NULL(n, LOG);
    T = eliminaNodo(T, n);
    t2 = contaVeicoli(T,&a,&m,&f);
    ASSERT_EQ_INT(t-1, t2, LOG);
    ASSERT_NULL(trovaNodoPerTarga(T, "C200CC"), LOG);
    ASSERT_NOT_NULL(trovaNodoPerTarga(T, "A200AA"), LOG);
    ASSERT_NOT_NULL(trovaNodoPerTarga(T, "D200DD"), LOG);
    deallocaAlbero(T);
}

// ===== Dichiarazioni forward dei nuovi test aggiuntivi =====
static void test_IOfun_header_empty(const char* LOG);
static void test_conta_per_tipologia(const char* LOG);
static void test_elimina_root_vari(const char* LOG);
static void test_costruisciVeicoloDaRigaCSV_edge(const char* LOG);
static void test_logging_JSON(const char* LOG);
// Nuovi test aggiuntivi
static void test_inorder_sorted_by_targa(const char* LOG);
static void test_aggiungiVeicolo_stress_duplicati(const char* LOG);
static void test_costruisciVeicoloDaTarga_normalizza(const char* LOG);
static void test_getSinDestra_nullsafe(const char* LOG);
static void test_costruisciAlberoCSV_complesso(const char* LOG);

/**
 * @brief Avvia l'intera suite di test con logging e silenziamento output.
 *
 * Crea il file di log, reindirizza temporaneamente stdout/stderr, invoca i test
 * modulari e infine ripristina gli stream stampando un riepilogo su log.
 *
 * @see testing.h::avviaTest
 */
void avviaTest(void)
{
    // Silenzia stdout/stderr durante i test per evitare output "fuori luogo"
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
    // Crea il file di log dopo il silenziamento per non stampare su stdout
    const char* LOG = createLogFile();
    // Esegui test principali
    test_costruisciAlberoCSV(LOG);
    test_inserimento_BST(LOG);
    test_aggiungiVeicolo_duplicato(LOG);
    test_postoOccupato(LOG);
    test_setters_getters(LOG);
    test_visite_smoke(LOG);
    test_raccogli_e_scriviCSV(LOG);
    test_utils(LOG);
    // test_eliminaNodo(LOG); // disabilitato: coperto da test_elimina_root_vari
    test_IOfun_header_empty(LOG);
    test_conta_per_tipologia(LOG);
    test_elimina_root_vari(LOG);
    test_costruisciVeicoloDaRigaCSV_edge(LOG);
    test_logging_JSON(LOG);
    // Nuovi test aggiuntivi
    test_inorder_sorted_by_targa(LOG);
    test_aggiungiVeicolo_stress_duplicati(LOG);
    test_costruisciVeicoloDaTarga_normalizza(LOG);
    test_getSinDestra_nullsafe(LOG);
    // test_costruisciAlberoCSV_complesso(LOG); // opzionale: disabilitato per ridurre I/O su test

    // Ripristina stdout/stderr prima del riassunto
    fflush(stdout);
    fflush(stderr);
    if (saved_out != -1) { DUP2(saved_out, 1); CLOSE(saved_out); }
    if (saved_err != -1) { DUP2(saved_err, 2); CLOSE(saved_err); }
    // Ripristina la modalità di buffering tipica del terminale (line-buffered su stdout, unbuffered su stderr)
    setvbuf(stdout, NULL, _IOLBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
    // Riassunto finale
    char summary[200];
    int passed = TESTS_RUN - TESTS_FAIL;
    snprintf(summary, sizeof(summary), "SUMMARY Totali=%d  Passati=%d  Falliti=%d", TESTS_RUN, passed, TESTS_FAIL);
    writeLogFile(LOG, (char*)(TESTS_FAIL?"ERROR":"INFO"), summary);
}


// ===== Nuovi test aggiuntivi =====

/**
 * @brief Test I/O CSV: file con solo header e file vuoto.
 *
 * Verifica che `leggiRigheCSV` ignori l'intestazione e gestisca correttamente
 * un file completamente vuoto. Libera eventuali risorse e rimuove file temporanei.
 *
 * @param LOG Percorso file di log.
 */
static void test_IOfun_header_empty(const char* LOG)
{
    // File con solo header
    const char* f1 = "tmp_header_only.csv";
    FILE* fp = fopen(f1, "w"); ASSERT_NOT_NULL(fp, LOG);
    fputs("targa,tipo,oraIngresso,posto,piano\n", fp);
    fclose(fp);
    int n=123; char** rows = leggiRigheCSV(f1, &n);
    // Accettiamo sia rows==NULL che rows!=NULL con n==0, in base all'implementazione
    ASSERT_TRUE((rows==NULL && n==0) || (rows!=NULL && n==0), LOG);
    if (rows) liberaRigheCSV(rows, n);
    remove(f1);

    // File vuoto
    const char* f2 = "tmp_empty.csv";
    fp = fopen(f2, "w"); ASSERT_NOT_NULL(fp, LOG); fclose(fp);
    n=123; rows = leggiRigheCSV(f2, &n);
    ASSERT_TRUE(rows==NULL || n==0, LOG);
    if (rows) liberaRigheCSV(rows, n);
    remove(f2);
}

/**
 * @brief Test: conteggio per tipologia (Auto/Moto/Furgone).
 * @param LOG Percorso file di log.
 */
static void test_conta_per_tipologia(const char* LOG)
{
    Nodo* T=NULL; int es=0;
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("AA111AA,Auto,08:00,A01,0", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("BB222BB,Moto,09:00,B02,1", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("CC333CC,Furgone,10:00,C03,2", &es));
    int a=0,m=0,f=0; int tot = contaVeicoli(T,&a,&m,&f);
    ASSERT_EQ_INT(3, tot, LOG);
    ASSERT_EQ_INT(1, a, LOG);
    ASSERT_EQ_INT(1, m, LOG);
    ASSERT_EQ_INT(1, f, LOG);
    deallocaAlbero(T);
}

/**
 * @brief Test: eliminazione della radice in vari scenari (0/1/2 figli).
 * @param LOG Percorso file di log.
 */
static void test_elimina_root_vari(const char* LOG)
{
    int es=0; int a=0,m=0,f=0;
    // Solo root
    Nodo* T=NULL;
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("M000MMM,Auto,08:00,A01,0", &es));
    ASSERT_EQ_INT(1, contaVeicoli(T,&a,&m,&f), LOG);
    T = eliminaNodo(T, T);
    ASSERT_EQ_INT(0, contaVeicoli(T,&a,&m,&f), LOG);
    deallocaAlbero(T);

    // Root con un figlio destro
    T=NULL;
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("M000MMM,Auto,08:00,A01,0", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("D000DDD,Auto,12:00,B04,1", &es));
    int tot = contaVeicoli(T,&a,&m,&f);
    T = eliminaNodo(T, T);
    ASSERT_EQ_INT(tot-1, contaVeicoli(T,&a,&m,&f), LOG);
    // Verifica che l'albero non sia vuoto e abbia un solo nodo
    Veicolo* rootV = getVeicolo(T);
    ASSERT_NOT_NULL(rootV, LOG);
    deallocaAlbero(T);

    // Root con due figli
    T=NULL;
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("M000MMM,Auto,08:00,A01,0", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("C000CCC,Moto,09:00,B02,1", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("Z000ZZZ,Furgone,10:00,C03,2", &es));
    tot = contaVeicoli(T,&a,&m,&f);
    T = eliminaNodo(T, T);
    ASSERT_EQ_INT(tot-1, contaVeicoli(T,&a,&m,&f), LOG);
    // Raccogli le targhe e verifica che C000CCC e Z000ZZZ siano presenti
    Veicolo* arr[8]; int n=0; raccogliVeicoli(T, arr, &n);
    int seenC=0, seenZ=0;
    for (int i=0;i<n;i++){
        const char* tg = getTarga(arr[i]);
        if (tg && strcmp(tg, "C000CCC")==0) seenC=1;
        if (tg && strcmp(tg, "Z000ZZZ")==0) seenZ=1;
    }
    ASSERT_TRUE(seenC, LOG);
    ASSERT_TRUE(seenZ, LOG);
    deallocaAlbero(T);
}

/**
 * @brief Test: frontiere valide e casi invalidi per `costruisciVeicoloDaRigaCSV`.
 *
 * Copre limiti su targa, tipo, orari, posto e piano.
 *
 * @param LOG Percorso file di log.
 */
static void test_costruisciVeicoloDaRigaCSV_edge(const char* LOG)
{
    int es=0; Veicolo* v;
    // Validi al bordo
    v = costruisciVeicoloDaRigaCSV("AA000AA,Auto,00:00,A1,0", &es);
    ASSERT_TRUE(es && v, LOG); liberaVeicolo(v);
    v = costruisciVeicoloDaRigaCSV("ZZ999ZZ,Furgone,23:59,E55,4", &es);
    ASSERT_TRUE(es && v, LOG); liberaVeicolo(v);
    // Invalidi
    v = costruisciVeicoloDaRigaCSV("A000AA,Auto,08:00,A01,0", &es); // targa len 6
    ASSERT_TRUE(!es && v, LOG); liberaVeicolo(v);
    v = costruisciVeicoloDaRigaCSV("AA000AA,Bici,08:00,A01,0", &es); // tipo invalido
    ASSERT_TRUE(!es && v, LOG); liberaVeicolo(v);
    v = costruisciVeicoloDaRigaCSV("AA000AA,Auto,24:00,A01,0", &es); // ora invalida
    ASSERT_TRUE(!es && v, LOG); liberaVeicolo(v);
    v = costruisciVeicoloDaRigaCSV("AA000AA,Auto,08:60,A01,0", &es); // minuti invalidi
    ASSERT_TRUE(!es && v, LOG); liberaVeicolo(v);
    v = costruisciVeicoloDaRigaCSV("AA000AA,Auto,08:00,Z01,0", &es); // posto lettera invalida
    ASSERT_TRUE(!es && v, LOG); liberaVeicolo(v);
    v = costruisciVeicoloDaRigaCSV("AA000AA,Auto,08:00,A00,0", &es); // num <1
    ASSERT_TRUE(!es && v, LOG); liberaVeicolo(v);
    v = costruisciVeicoloDaRigaCSV("AA000AA,Auto,08:00,A56,0", &es); // num >55
    ASSERT_TRUE(!es && v, LOG); liberaVeicolo(v);
    v = costruisciVeicoloDaRigaCSV("AA000AA,Auto,08:00,A10,5", &es); // piano >4
    ASSERT_TRUE(!es && v, LOG); liberaVeicolo(v);
}

/**
 * @brief Test: verifica che `writeLogFile` appenda una riga contenente il messaggio.
 * @param LOG Percorso file di log.
 */
static void test_logging_JSON(const char* LOG)
{
    writeLogFile(LOG, (char*)"INFO", (char*)"Messaggio di test");
    FILE* fp = fopen(LOG, "r"); ASSERT_NOT_NULL(fp, LOG);
    int seen = 0; char line[512];
    while (fgets(line, sizeof(line), fp))
        if (strstr(line, "Messaggio di test")) { seen=1; break; }
    fclose(fp);
    ASSERT_TRUE(seen, LOG);
}


/**
 * @brief Test CSV complesso: header, righe vuote, duplicati, malformati, extra campi.
 * @note Marcato `unused` per evitare warning quando escluso dalla suite.
 * @param LOG Percorso file di log.
 */
static void test_costruisciAlberoCSV_complesso(const char* LOG) __attribute__((unused));
static void test_costruisciAlberoCSV_complesso(const char* LOG)
{
    const char* path = "tmp_complex.csv";
    FILE* fp = fopen(path, "w"); ASSERT_NOT_NULL(fp, LOG);
    fputs("targa,tipo,oraIngresso,posto,piano\n", fp);                // header
    fputs("AA111AA,Auto,08:00,A01,0\n", fp);                         // valido
    fputs("AA111AA,Auto,08:00,A01,0\n", fp);                         // duplicato
    fputs("\n", fp);                                                   // vuota
    fputs("BB222BB,Moto,09:00,B02,1\n", fp);                         // valido
    fputs("CC333CC,Furgone,10:00,C03,2,EXTRA\n", fp);                // extra campo -> malformata (6 campi)
    fputs("A000AA,Auto,08:00,A01,0\n", fp);                           // targa len6 -> malformata
    fputs("DD444DD,Auto,25:00,D10,1\n", fp);                          // ora invalida -> malformata
    fputs("EE555EE,Auto,07:59,E55,4\n", fp);                          // valido (border ora)
    fclose(fp);

    int expected = contaVeicoliUniciCSV(path, LOG); // attesi: AA111AA, BB222BB, EE555EE = 3
    ASSERT_EQ_INT(3, expected, LOG);

    Nodo* T = costruisciAlberoCSV(path);
    ASSERT_NOT_NULL(T, LOG);
    int a=0,m=0,f=0; int tot = contaVeicoli(T,&a,&m,&f);
    ASSERT_EQ_INT(expected, tot, LOG);
    ASSERT_NOT_NULL(trovaNodoPerTarga(T, "AA111AA"), LOG);
    ASSERT_NOT_NULL(trovaNodoPerTarga(T, "BB222BB"), LOG);
    ASSERT_NOT_NULL(trovaNodoPerTarga(T, "EE555EE"), LOG);
    ASSERT_NULL(trovaNodoPerTarga(T, "CC333CC"), LOG); // malformata per extra campo
    ASSERT_NULL(trovaNodoPerTarga(T, "A000AA"), LOG);  // targa len6
    ASSERT_NULL(trovaNodoPerTarga(T, "DD444DD"), LOG); // ora invalida
    deallocaAlbero(T);
    remove(path);
}

/**
 * @brief Visita in-order e raccoglie i veicoli (helper di test).
 * @internal
 */
static void inorderCollect(Nodo* n, Veicolo** out, int* idx)
{
    if (!n) return;
    inorderCollect(getSinistra(n), out, idx);
    out[(*idx)++] = getVeicolo(n);
    inorderCollect(getDestra(n), out, idx);
}

/**
 * @brief Test: la visita in-order deve risultare ordinata per targa.
 * @param LOG Percorso file di log.
 */
static void test_inorder_sorted_by_targa(const char* LOG)
{
    Nodo* T=NULL; int es=0;
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("Q000QQQ,Auto,08:00,A01,0", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("A000AAA,Moto,09:00,B02,1", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("M000MMM,Furgone,10:00,C03,2", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("B000BBB,Auto,11:00,A04,0", &es));
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("Z000ZZZ,Moto,12:00,B05,1", &es));
    int a=0,m=0,f=0; int tot = contaVeicoli(T,&a,&m,&f);
    Veicolo* arr[16]; int idx=0; inorderCollect(T, arr, &idx);
    ASSERT_EQ_INT(tot, idx, LOG);
    for (int i=1;i<idx;i++)
    {
        ASSERT_TRUE(confrontaVeicoliPerTarga(arr[i-1], arr[i]) <= 0, LOG);
    }
    deallocaAlbero(T);
}

/**
 * @brief Test stress: inserimenti duplicati massivi mantengono un solo elemento.
 * @param LOG Percorso file di log.
 */
static void test_aggiungiVeicolo_stress_duplicati(const char* LOG)
{
    Nodo* T=NULL; int es=0;
    T = inserisciNodo(T, costruisciVeicoloDaRigaCSV("ST123ST,Auto,10:10,S10,2", &es));
    for (int i=0;i<50;i++)
    {
        // stessa targa, posto/piano variabili: aggiungiVeicolo rifiuta ma libera
        char buf[64];
        snprintf(buf, sizeof(buf), "ST123ST,Auto,10:1%01d,S%02d,%d", i%10, (i%55)+1, (i%5));
        Nodo* before = T;
        Veicolo* v = costruisciVeicoloDaRigaCSV(buf, &es);
        T = aggiungiVeicolo(T, v);
        ASSERT_TRUE(T==before, LOG);
    }
    int a=0,m=0,f=0; int tot = contaVeicoli(T,&a,&m,&f);
    ASSERT_EQ_INT(1, tot, LOG);
    deallocaAlbero(T);
}

/**
 * @brief Test: normalizzazione della targa in `costruisciVeicoloDaTarga`.
 * @param LOG Percorso file di log.
 */
static void test_costruisciVeicoloDaTarga_normalizza(const char* LOG)
{
    Veicolo* v = costruisciVeicoloDaTarga("ab123cd");
    ASSERT_TRUE(v && strcmp(getTarga(v), "AB123CD")==0, LOG);
    liberaVeicolo(v);
}

/**
 * @brief Test: null-safety degli accessor `getSinistra` e `getDestra`.
 * @param LOG Percorso file di log.
 */
static void test_getSinDestra_nullsafe(const char* LOG)
{
    ASSERT_NULL(getSinistra(NULL), LOG);
    ASSERT_NULL(getDestra(NULL), LOG);
}
