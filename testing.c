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
  #define DUP  _dup
  #define DUP2 _dup2
  #define OPEN _open
  #define CLOSE _close
  #define O_WRONLY _O_WRONLY
#else
  #include <unistd.h>
  #include <fcntl.h>
  #define DEVNULL "/dev/null"
  #define DUP  dup
  #define DUP2 dup2
  #define OPEN open
  #define CLOSE close
#endif
#include "StrutturaDati.h"
#include "testing.h"
#include "utils.h"
#include "IOfun.h"
#include "managementVeicoli.h"

/*
 * @file testing.c
 * @brief Suite di test automatizzati con logging per Gestionale Parcheggio.
 */

int NUMERO_TEST = 0; // Incrementale

#define MAX_RIGA   128
#define MAX_RIGHE  10

void funcChecking(int condizione, const char *LOGNAME, char *nomeFunzione) {
    char messaggio[100];
    if (condizione) {
        snprintf(messaggio, sizeof(messaggio),
                 "TEST N %d FALLITO %s",
                 NUMERO_TEST, nomeFunzione);
        writeLogFile(LOGNAME, "ERROR", messaggio);
        assert(condizione);
    } else {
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

// Helper locale: ricerca non interattiva per targa
static Nodo* cercaNodoPerTargaLocal(Nodo* radice, const char* targa) {
    if (!targa) return NULL;
    Veicolo chiave = costruisciVeicoloDaTarga(targa);
    Nodo* curr = radice;
    while (curr) {
        int cmp = confrontaVeicoliPerTarga(&chiave, curr->dato);
        if (cmp == 0) return curr;
        curr = (cmp < 0) ? curr->sinistra : curr->destra;
    }
    return NULL;
}

char** leggiRigheCSV_testing(const char* nomeFileCSV, int* numRighe, const char *LOGNAME) {
    funcChecking((nomeFileCSV == NULL), LOGNAME, (char*)"leggiRigheCSV_testing()");
    int n = 0;
    char** righe = leggiRigheCSV(nomeFileCSV, &n);
    funcChecking((righe == NULL), LOGNAME, (char*)"leggiRigheCSV_testing()");
    funcChecking((n <= 0), LOGNAME, (char*)"leggiRigheCSV_testing()");
    if (numRighe) *numRighe = n;
    return righe;
}

void liberaRigheCSV_testing(char **righe, int numRighe, const char *LOGNAME) {
    liberaRigheCSV(righe, numRighe);
    funcChecking(0, LOGNAME, (char*)"liberaRigheCSV_testing()");
}

static int cmpVeicoloTarga_qsort_test(const void* a, const void* b) {
    const Veicolo* va = (const Veicolo*)a;
    const Veicolo* vb = (const Veicolo*)b;
    return confrontaVeicoliPerTarga(va, vb);
}

Nodo* costruisciAlberoCSV_testing(const char* nomeFileCSV, const char *LOGNAME) {
    funcChecking((nomeFileCSV == NULL), LOGNAME, (char*)"costruisciAlberoCSV_testing()");

    // Costruzione albero reale
    Nodo* radice = costruisciAlberoCSV(nomeFileCSV);
    funcChecking((radice == NULL), LOGNAME, (char*)"costruisciAlberoCSV_testing()");

    // Calcolo del numero atteso: parsing + dedup su CSV
    int numRighe = 0;
    char** righe = leggiRigheCSV(nomeFileCSV, &numRighe);
    funcChecking((righe == NULL || numRighe <= 0), LOGNAME, (char*)"costruisciAlberoCSV_testing()");

    Veicolo* buf = malloc(sizeof(Veicolo) * (numRighe > 0 ? numRighe : 1));
    funcChecking((buf == NULL), LOGNAME, (char*)"costruisciAlberoCSV_testing()");
    int validi = 0;
    for (int i = 0; i < numRighe; ++i) {
        int esito = 0;
        Veicolo v = costruisciVeicoloDaRigaCSV(righe[i], &esito);
        if (esito) buf[validi++] = v;
    }
    liberaRigheCSV(righe, numRighe);
    funcChecking((validi <= 0), LOGNAME, (char*)"costruisciAlberoCSV_testing()");

    qsort(buf, validi, sizeof(Veicolo), cmpVeicoloTarga_qsort_test);
    Veicolo* unici = malloc(sizeof(Veicolo) * validi);
    funcChecking((unici == NULL), LOGNAME, (char*)"costruisciAlberoCSV_testing()");
    int nUnici = 0;
    for (int i = 0; i < validi; ++i) {
        if (nUnici == 0 || confrontaVeicoliPerTarga(&buf[i], &unici[nUnici-1]) != 0) {
            unici[nUnici++] = buf[i];
        }
    }

    int numAuto=0, numMoto=0, numFurgoni=0;
    int tot = contaVeicoli(radice, &numAuto, &numMoto, &numFurgoni);
    funcChecking((tot != nUnici), LOGNAME, (char*)"costruisciAlberoCSV_testing()");
    funcChecking((tot != (numAuto + numMoto + numFurgoni)), LOGNAME, (char*)"costruisciAlberoCSV_testing()");

    free(buf);
    free(unici);
    return radice;
}

void inserisciNodo_testing(const char *LOGNAME) {
    // Costruzione di un piccolo BST: radice=M..., sinistra=C..., destra=Z...
    Veicolo vRoot = costruisciVeicoloDaTarga("M000AAA");
    Veicolo vLeft = costruisciVeicoloDaTarga("C000AAA");
    Veicolo vRight = costruisciVeicoloDaTarga("Z000AAA");
    Nodo* T = NULL;
    T = inserisciNodo(T, vRoot);
    T = inserisciNodo(T, vLeft);
    T = inserisciNodo(T, vRight);

    funcChecking((T == NULL), LOGNAME, (char*)"inserisciNodo_testing()");
    const char* tRoot = getTarga(T->dato);
    const char* tLeft = getTarga(T->sinistra ? T->sinistra->dato : NULL);
    const char* tRight = getTarga(T->destra ? T->destra->dato : NULL);
    funcChecking((tRoot == NULL || strcmp(tRoot, "M000AAA") != 0), LOGNAME, (char*)"inserisciNodo_testing()");
    funcChecking((tLeft == NULL || strcmp(tLeft, "C000AAA") != 0), LOGNAME, (char*)"inserisciNodo_testing()");
    funcChecking((tRight == NULL || strcmp(tRight, "Z000AAA") != 0), LOGNAME, (char*)"inserisciNodo_testing()");

    deallocaAlbero(T);
}

void ricercaVeicoloPerTarga_testing(Nodo* radice, const char* targa, bool attesoPresente, const char *LOGNAME) {
    funcChecking((radice == NULL), LOGNAME, (char*)"ricercaVeicoloPerTarga_testing()");
    funcChecking((targa == NULL), LOGNAME, (char*)"ricercaVeicoloPerTarga_testing()");
    Nodo* trovato = cercaNodoPerTargaLocal(radice, targa);
    if (attesoPresente) {
        funcChecking((trovato == NULL), LOGNAME, (char*)"ricercaVeicoloPerTarga_testing()");
    } else {
        funcChecking((trovato != NULL), LOGNAME, (char*)"ricercaVeicoloPerTarga_testing()");
    }
}

void postoOccupato_testing(const char *LOGNAME) {
    // Crea un veicolo con posto A10 e verifica occupazione
    int esito = 0;
    Veicolo v = costruisciVeicoloDaRigaCSV("TT123TT,Auto,08:00,A10,1", &esito);
    funcChecking((!esito), LOGNAME, (char*)"postoOccupato_testing()");
    Nodo* T = NULL;
    T = inserisciNodo(T, v);
    funcChecking((T == NULL), LOGNAME, (char*)"postoOccupato_testing()");

    funcChecking((!postoOccupato(T, "A10")), LOGNAME, (char*)"postoOccupato_testing()");
    funcChecking((!postoOccupato(T, "a10")), LOGNAME, (char*)"postoOccupato_testing()"); // case-insensitive
    funcChecking((postoOccupato(T, "B20")), LOGNAME, (char*)"postoOccupato_testing()");

    deallocaAlbero(T);
}

void isTargaValida_testing(const char *LOGNAME) {
    funcChecking((!isTargaValida("AB123CD")), LOGNAME, (char*)"isTargaValida_testing()");
    funcChecking((isTargaValida("ab123cd")), LOGNAME, (char*)"isTargaValida_testing()");
    funcChecking((isTargaValida("A123BCD")), LOGNAME, (char*)"isTargaValida_testing()");
    funcChecking((isTargaValida("AB12CD")), LOGNAME, (char*)"isTargaValida_testing()");
}

void mescolaVeicoli_testing(const char *LOGNAME) {
    Veicolo v1 = costruisciVeicoloDaTarga("AA000AA");
    Veicolo v2 = costruisciVeicoloDaTarga("BB000BB");
    Veicolo v3 = costruisciVeicoloDaTarga("CC000CC");
    Veicolo v4 = costruisciVeicoloDaTarga("DD000DD");
    Veicolo* arr[4] = { &v1, &v2, &v3, &v4 };
    Veicolo* before[4] = { &v1, &v2, &v3, &v4 };
    mescolaVeicoli(arr, 4);
    // Verifica che sia una permutazione degli elementi iniziali
    int seen[4] = {0,0,0,0};
    for (int i = 0; i < 4; ++i) {
        int matched = 0;
        for (int j = 0; j < 4; ++j) {
            if (arr[i] == before[j]) { seen[j]++; matched = 1; break; }
        }
        funcChecking((!matched), LOGNAME, (char*)"mescolaVeicoli_testing()");
    }
    for (int j = 0; j < 4; ++j) {
        funcChecking((seen[j] != 1), LOGNAME, (char*)"mescolaVeicoli_testing()");
    }
}

void avviaTest(){
    printf("Avvio test.....\n");
    const char *LOGNAME = createLogFile();
    if (LOGNAME && strlen(LOGNAME) > 0) {
        printf("Log dei test disponibile nella cartella ./log del progetto.\n");
        printf("File di log: %s\n", LOGNAME);
    } else {
        printf("Impossibile determinare il nome del file di log.\n");
    }

    // Silenzia stdout/stderr durante l'esecuzione dei test per ridurre il rumore
    int saved_out = DUP(1);
    int saved_err = DUP(2);
    int devnull = OPEN(DEVNULL, O_WRONLY);
    if (devnull != -1) {
        fflush(stdout);
        fflush(stderr);
        DUP2(devnull, 1);
        DUP2(devnull, 2);
        CLOSE(devnull);
    }

    // 1) Lettura CSV
    int numRighe = 0;
    char** righe = leggiRigheCSV_testing("parcheggio.csv", &numRighe, LOGNAME);

    // 2) Costruzione albero e verifica conteggi
    Nodo* radice = costruisciAlberoCSV_testing("parcheggio.csv", LOGNAME);

    // 3) Inserimento BST minimale
    inserisciNodo_testing(LOGNAME);

    // 4) Ricerca su albero costruito
    if (radice && radice->dato) {
        const char* t0 = getTarga(radice->dato);
        if (t0) {
            ricercaVeicoloPerTarga_testing(radice, t0, true, LOGNAME);
            // Prova con minuscole
            char lc[8];
            strncpy(lc, t0, sizeof(lc)); lc[7] = '\0';
            for (int i = 0; lc[i] != '\0'; ++i) lc[i] = (char)tolower((unsigned char)lc[i]);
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

    // Ripristina stdout/stderr prima del cleanup finale
    fflush(stdout);
    fflush(stderr);
    if (saved_out != -1) { DUP2(saved_out, 1); CLOSE(saved_out); }
    if (saved_err != -1) { DUP2(saved_err, 2); CLOSE(saved_err); }

    // Cleanup
    liberaRigheCSV_testing(righe, numRighe, LOGNAME);
    deallocaAlbero(radice);
}

void raccogliVeicoli_e_scriviCSV_testing(const char* outFile, const char *LOGNAME) {
    funcChecking((outFile == NULL), LOGNAME, (char*)"raccogliVeicoli_e_scriviCSV_testing()");
    // Costruisci piccolo albero
    int es = 0;
    Veicolo v1 = costruisciVeicoloDaRigaCSV("AA111AA,Auto,08:00,A01,0", &es); funcChecking((!es), LOGNAME, (char*)"raccogliVeicoli_e_scriviCSV_testing()");
    Veicolo v2 = costruisciVeicoloDaRigaCSV("BB222BB,Moto,09:00,B02,1", &es); funcChecking((!es), LOGNAME, (char*)"raccogliVeicoli_e_scriviCSV_testing()");
    Veicolo v3 = costruisciVeicoloDaRigaCSV("CC333CC,Furgone,10:00,C03,2", &es); funcChecking((!es), LOGNAME, (char*)"raccogliVeicoli_e_scriviCSV_testing()");
    Nodo* T = NULL; T = inserisciNodo(T, v1); T = inserisciNodo(T, v2); T = inserisciNodo(T, v3);

    Veicolo* arr[8]; int n = 0;
    raccogliVeicoli(T, arr, &n);
    funcChecking((n != 3), LOGNAME, (char*)"raccogliVeicoli_e_scriviCSV_testing()");

    // Scrittura CSV su file di test e verifica righe scritte
    FILE* pre = fopen(outFile, "w");
    if (pre) fclose(pre);
    scriviCSV(outFile, arr, n);
    FILE* fp = fopen(outFile, "r");
    funcChecking((fp == NULL), LOGNAME, (char*)"raccogliVeicoli_e_scriviCSV_testing()");
    int rows = 0; int c;
    while ((c = fgetc(fp)) != EOF) { if (c == '\n') rows++; }
    fclose(fp);
    funcChecking((rows != n), LOGNAME, (char*)"raccogliVeicoli_e_scriviCSV_testing()");

    // cleanup file e albero
    int rm = remove(outFile);
    funcChecking((rm != 0), LOGNAME, (char*)"raccogliVeicoli_e_scriviCSV_testing()");
    deallocaAlbero(T);
}

void contaVeicoli_testing(const char *LOGNAME) {
    int es = 0;
    Veicolo a = costruisciVeicoloDaRigaCSV("AA111AA,Auto,08:00,A01,0", &es); funcChecking((!es), LOGNAME, (char*)"contaVeicoli_testing()");
    Veicolo m = costruisciVeicoloDaRigaCSV("BB222BB,Moto,09:00,B02,1", &es); funcChecking((!es), LOGNAME, (char*)"contaVeicoli_testing()");
    Veicolo f = costruisciVeicoloDaRigaCSV("CC333CC,Furgone,10:00,C03,2", &es); funcChecking((!es), LOGNAME, (char*)"contaVeicoli_testing()");
    Nodo* T = NULL; T = inserisciNodo(T, a); T = inserisciNodo(T, m); T = inserisciNodo(T, f);
    int na=0,nm=0,nf=0; int tot = contaVeicoli(T, &na, &nm, &nf);
    funcChecking((tot != 3), LOGNAME, (char*)"contaVeicoli_testing()");
    funcChecking((na != 1 || nm != 1 || nf != 1), LOGNAME, (char*)"contaVeicoli_testing()");
    deallocaAlbero(T);
}

void visiteBST_testing(const char *LOGNAME) {
    int es = 0; (void)LOGNAME;
    Veicolo v1 = costruisciVeicoloDaRigaCSV("MM000MM,Auto,08:00,A01,0", &es);
    Veicolo v2 = costruisciVeicoloDaRigaCSV("CC000CC,Moto,09:00,B02,1", &es);
    Veicolo v3 = costruisciVeicoloDaRigaCSV("ZZ000ZZ,Furgone,10:00,C03,2", &es);
    Nodo* T = NULL; T = inserisciNodo(T, v1); T = inserisciNodo(T, v2); T = inserisciNodo(T, v3);
    visitaInOrdine(T); visitaPreOrdine(T); visitaPostOrdine(T);
    funcChecking(0, LOGNAME, (char*)"visiteBST_testing()");
    deallocaAlbero(T);
}

void confrontaVeicoliPerTarga_testing(const char *LOGNAME) {
    Veicolo t1 = costruisciVeicoloDaTarga("AB123CD");
    Veicolo t2 = costruisciVeicoloDaTarga("AC123CD");
    Veicolo t3 = costruisciVeicoloDaTarga("AB123CD");
    funcChecking((confrontaVeicoliPerTarga(&t1,&t2) >= 0), LOGNAME, (char*)"confrontaVeicoliPerTarga_testing()");
    funcChecking((confrontaVeicoliPerTarga(&t2,&t1) <= 0), LOGNAME, (char*)"confrontaVeicoliPerTarga_testing()");
    funcChecking((confrontaVeicoliPerTarga(&t1,&t3) != 0), LOGNAME, (char*)"confrontaVeicoliPerTarga_testing()");
}

void confrontaPosti_e_estraiPosto_testing(const char *LOGNAME) {
    int es = 0;
    Veicolo v1 = costruisciVeicoloDaRigaCSV("TT123TT,Auto,08:00,A10,1", &es); funcChecking((!es), LOGNAME, (char*)"confrontaPosti_e_estraiPosto_testing()");
    Veicolo v2 = costruisciVeicoloDaRigaCSV("RR123RR,Moto,09:00,a10,1", &es); funcChecking((!es), LOGNAME, (char*)"confrontaPosti_e_estraiPosto_testing()");
    funcChecking((!confrontaPosti(&v1,&v2)), LOGNAME, (char*)"confrontaPosti_e_estraiPosto_testing()");
    const char* p = estraiPosto(&v1);
    funcChecking((p == NULL || strcasecmp(p, "A10") != 0), LOGNAME, (char*)"confrontaPosti_e_estraiPosto_testing()");
}

void getAccessors_testing(const char *LOGNAME) {
    int es = 0;
    Veicolo v = costruisciVeicoloDaRigaCSV("TT123TT,Auto,08:45,B12,1", &es); funcChecking((!es), LOGNAME, (char*)"getAccessors_testing()");
    const char* t = getTarga(&v);
    const char* e = getEntry(&v);
    funcChecking((t == NULL || strcmp(t, "TT123TT") != 0), LOGNAME, (char*)"getAccessors_testing()");
    funcChecking((e == NULL || strcmp(e, "08:45") != 0), LOGNAME, (char*)"getAccessors_testing()");
}

void eliminaNodo_testing(const char *LOGNAME) {
    // Caso 1: elimina foglia
    int es = 0; Nodo* T = NULL;
    Veicolo r = costruisciVeicoloDaRigaCSV("M000MM,Auto,08:00,A01,0", &es);
    Veicolo l = costruisciVeicoloDaRigaCSV("C000CC,Moto,09:00,B02,1", &es);
    Veicolo rr = costruisciVeicoloDaRigaCSV("Z000ZZ,Furgone,10:00,C03,2", &es);
    Veicolo ll = costruisciVeicoloDaRigaCSV("A000AA,Auto,11:00,A02,0", &es);
    T = inserisciNodo(T, r); T = inserisciNodo(T, l); T = inserisciNodo(T, rr); T = inserisciNodo(T, ll);
    int na=0,nm=0,nf=0; int tot = contaVeicoli(T,&na,&nm,&nf);
    Nodo* nodo_ll = cercaNodoPerTargaLocal(T, "A000AA"); funcChecking((nodo_ll==NULL), LOGNAME, (char*)"eliminaNodo_testing()");
    T = eliminaNodo(T, nodo_ll);
    int tot2 = contaVeicoli(T,&na,&nm,&nf);
    funcChecking((tot2 != tot-1), LOGNAME, (char*)"eliminaNodo_testing()");
    funcChecking((cercaNodoPerTargaLocal(T, "A000AA") != NULL), LOGNAME, (char*)"eliminaNodo_testing()");
    deallocaAlbero(T);

    // Caso 2: elimina nodo con un figlio
    T = NULL;
    Veicolo rx = costruisciVeicoloDaRigaCSV("M100MM,Auto,08:00,A01,0", &es);
    Veicolo lx = costruisciVeicoloDaRigaCSV("C100CC,Moto,09:00,B02,1", &es);
    Veicolo lxr = costruisciVeicoloDaRigaCSV("D100DD,Auto,10:00,B03,1", &es); // figlio destro di C
    T = inserisciNodo(T, rx); T = inserisciNodo(T, lx); T = inserisciNodo(T, lxr);
    tot = contaVeicoli(T,&na,&nm,&nf);
    Nodo* nodo_lx = cercaNodoPerTargaLocal(T, "C100CC"); funcChecking((nodo_lx==NULL), LOGNAME, (char*)"eliminaNodo_testing()");
    T = eliminaNodo(T, nodo_lx);
    tot2 = contaVeicoli(T,&na,&nm,&nf);
    funcChecking((tot2 != tot-1), LOGNAME, (char*)"eliminaNodo_testing()");
    funcChecking((cercaNodoPerTargaLocal(T, "C100CC") != NULL), LOGNAME, (char*)"eliminaNodo_testing()");
    // il figlio D100DD deve ancora essere presente
    funcChecking((cercaNodoPerTargaLocal(T, "D100DD") == NULL), LOGNAME, (char*)"eliminaNodo_testing()");
    deallocaAlbero(T);

    // Caso 3: elimina nodo con due figli (successore in-order)
    T = NULL;
    Veicolo r2 = costruisciVeicoloDaRigaCSV("M200MM,Auto,08:00,A01,0", &es);
    Veicolo c2 = costruisciVeicoloDaRigaCSV("C200CC,Moto,09:00,B02,1", &es);
    Veicolo z2 = costruisciVeicoloDaRigaCSV("Z200ZZ,Furgone,10:00,C03,2", &es);
    Veicolo a2 = costruisciVeicoloDaRigaCSV("A200AA,Auto,11:00,A02,0", &es);
    Veicolo d2 = costruisciVeicoloDaRigaCSV("D200DD,Auto,12:00,B04,1", &es);
    T = inserisciNodo(T, r2); T = inserisciNodo(T, c2); T = inserisciNodo(T, z2); T = inserisciNodo(T, a2); T = inserisciNodo(T, d2);
    tot = contaVeicoli(T,&na,&nm,&nf);
    Nodo* nodo_c2 = cercaNodoPerTargaLocal(T, "C200CC"); funcChecking((nodo_c2==NULL), LOGNAME, (char*)"eliminaNodo_testing()");
    T = eliminaNodo(T, nodo_c2);
    tot2 = contaVeicoli(T,&na,&nm,&nf);
    funcChecking((tot2 != tot-1), LOGNAME, (char*)"eliminaNodo_testing()");
    funcChecking((cercaNodoPerTargaLocal(T, "C200CC") != NULL), LOGNAME, (char*)"eliminaNodo_testing()");
    // A200AA e D200DD devono essere ancora rintracciabili
    funcChecking((cercaNodoPerTargaLocal(T, "A200AA") == NULL), LOGNAME, (char*)"eliminaNodo_testing()");
    funcChecking((cercaNodoPerTargaLocal(T, "D200DD") == NULL), LOGNAME, (char*)"eliminaNodo_testing()");
    deallocaAlbero(T);
}
