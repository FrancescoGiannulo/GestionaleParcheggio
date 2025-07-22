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
#include "StrutturaDati.h"
#include "testing.h"
#include "utils.h"
#include "IOfun.h"
#include "managementVeicoli.h"

int NUMERO_TEST = 0; // Incrementale per numerare i test effettuati

#define MAX_RIGA   128    // Lunghezza massima di una riga CSV (incluso '\0')
#define MAX_RIGHE  10     // Numero massimo di righe gestibili (escludendo intestazione)

void funcChecking(int condizione, const char *LOGNAME, char *nomeFunzione) {
    char messaggio[100];
    if (condizione) {
        snprintf(messaggio, sizeof(messaggio),
        "TEST N %d FALLITO %s",
        NUMERO_TEST,
        nomeFunzione);
        writeLogFile(LOGNAME,"ERROR", messaggio);
        assert(condizione); // interrompe se falso
    } else{
        snprintf(messaggio, sizeof(messaggio),
        "TEST N %d Completato con successo per funzione %s",
        NUMERO_TEST,
        nomeFunzione);
        printf("%s", messaggio);
        writeLogFile(LOGNAME, "INFO", messaggio);
    }
    NUMERO_TEST ++;
}


char** leggiRigheCSV_testing(const char* nomeFileCSV, int* numRighe, const char *LOGNAME) {
    FILE* fp = NULL;
    char buffer[MAX_RIGA];
    char** righe = NULL;

    *numRighe = 0; // Inizializza a 0 in caso di errore

    // Validazione parametro di input
    funcChecking((nomeFileCSV == NULL), LOGNAME, "leggiRigheCSV_testing()");
    if (nomeFileCSV == NULL) {
        fprintf(stderr, "Errore: nome file CSV nullo passato a leggiRigheCSV_testing.\n");
        return NULL;
    }

    // Apertura file in modalit� lettura
    fp = fopen(nomeFileCSV, "r");
    funcChecking((!fp), LOGNAME, "leggiRigheCSV_testing()");
    if (!fp) {
        perror("Errore apertura file di gestione in leggiRigheCSV_testing");
        return NULL;
    }

    // Allocazione array di puntatori alle righe
    righe = malloc(sizeof(char*) * MAX_RIGHE);
    funcChecking((!righe), LOGNAME, "leggiRigheCSV_testing()");
    if (!righe) {
        fprintf(stderr, "Errore di allocazione memoria per array righe in leggiRigheCSV_testing.\n");
        fclose(fp);
        return NULL;
    }

    // Salta l�intestazione
    funcChecking((!fgets(buffer, sizeof(buffer), fp)), LOGNAME, "leggiRigheCSV_testing()");
    if (!fgets(buffer, sizeof(buffer), fp)) {
        // File vuoto o errore
        fclose(fp);
        free(righe);
        return NULL;
    }

    int count = 0;

    // Lettura riga per riga fino a fine file o limite massimo
    funcChecking((fgets(buffer, sizeof(buffer), fp) && count < MAX_RIGHE), LOGNAME, "leggiRigheCSV_testing()");
    while (fgets(buffer, sizeof(buffer), fp) && count < MAX_RIGHE) {
        // Rimozione newline (\n o \r\n)
        buffer[strcspn(buffer, "\r\n")] = '\0';

        // Salta righe completamente vuote
        funcChecking((strlen(buffer) == 0), LOGNAME, "leggiRigheCSV_testing()");
        if (strlen(buffer) == 0) continue;

        // Alloca spazio per la riga
        righe[count] = malloc(strlen(buffer) + 1);
        funcChecking((!righe[count]), LOGNAME, "leggiRigheCSV_testing()");
        if (!righe[count]) {
            fprintf(stderr, "Errore di allocazione per la riga %d.\n", count);
            break;
        }

        // Copia contenuto in memoria
        strcpy(righe[count], buffer);
        count++;
    }

    fclose(fp);

    *numRighe = count;
    return righe;
}

void scriviCSV_testing(const char* nomeFile, Veicolo** array, int n, const char *LOGNAME) {
    const char* tempFile = "temp.csv";

    FILE* fp = fopen(tempFile, "w");
    funcChecking((!fp), LOGNAME, "scriviCSV_testing()");

    if (!fp) {
        fprintf(stderr, "Errore apertura file temporaneo %s per scrittura.\n", tempFile);
        return;
    }

    for (int i = 0; i < n; i++) {
        salvaVeicoloCSV(fp, array[i]);
    }

    fclose(fp);

    funcChecking((remove(nomeFile) != 0), LOGNAME, "scriviCSV_testing()");
    if (remove(nomeFile) != 0) {
        fprintf(stderr, "Errore eliminazione del vecchio file %s.\n", nomeFile);
        return;
    }

    funcChecking((rename(tempFile, nomeFile) != 0), LOGNAME, "scriviCSV_testing()");
    if (rename(tempFile, nomeFile) != 0) {
        fprintf(stderr, "Errore rinomina file %s in %s.\n", tempFile, nomeFile);
        return;
    }
}
Veicolo costruisciVeicoloDaRigaCSV_testing(const char* rigaCSV, int* esito, const char *LOGNAME) {
    Veicolo v = {0};          // Inizializza tutti i campi a 0
    *esito = 0;               // Di default fallimento

    funcChecking((rigaCSV == NULL), LOGNAME, "costruisciVeicoloDaRigaCSV_testing()");
    if (rigaCSV == NULL) return v;

    // Copia difensiva della riga (evita modificare input originale)
    char buffer[128];
    copiaStringaDifensiva(buffer, rigaCSV, sizeof(buffer));

    // Tokenizzazione della riga CSV
    char* campi[5];
    int i = 0;
    char* token = strtok(buffer, ",");

    funcChecking((token != NULL && i < 5), LOGNAME, "costruisciVeicoloDaRigaCSV_testing()");
    while (token != NULL && i < 5) {
        campi[i++] = token;
        token = strtok(NULL, ",");
    }

    funcChecking((i!= 5), LOGNAME, "costruisciVeicoloDaRigaCSV_testing()");
    if (i != 5) {
        // Errore: numero errato di campi
        return v;
    }

    // ---------- Validazione campo 1: Targa ----------
    funcChecking((strlen(campi[0]) != 7), LOGNAME, "costruisciVeicoloDaRigaCSV_testing()");
    if (strlen(campi[0]) != 7) return v;
    copiaStringaDifensiva(v.targa, campi[0], sizeof(v.targa));

    // ---------- Validazione campo 2: Tipo ----------
    funcChecking(
    (strcmp(campi[1], "Auto") != 0 &&
        strcmp(campi[1], "Moto") != 0 &&
        strcmp(campi[1], "Furgone") != 0), LOGNAME, "costruisciVeicoloDaRigaCSV_testing()");

    if (strcmp(campi[1], "Auto") != 0 &&
        strcmp(campi[1], "Moto") != 0 &&
        strcmp(campi[1], "Furgone") != 0)
        return v;
    copiaStringaDifensiva(v.tipo, campi[1], sizeof(v.tipo));

    // ---------- Validazione campo 3: Ora ingresso (HH:MM) ----------
    funcChecking((strlen(campi[2]) != 5 || campi[2][2] != ':'), LOGNAME, "costruisciVeicoloDaRigaCSV_testing()");
    if (strlen(campi[2]) != 5 || campi[2][2] != ':') return v;
    int hh = atoi(campi[2]);
    int mm = atoi(campi[2] + 3);
    if (hh < 0 || hh > 23 || mm < 0 || mm > 59) return v;
    funcChecking((hh < 0 || hh > 23 || mm < 0 || mm > 59), LOGNAME, "costruisciVeicoloDaRigaCSV_testing()");
    copiaStringaDifensiva(v.oraIngresso, campi[2], sizeof(v.oraIngresso));

    // ---------- Validazione campo 4: Posto (formato A1�E55) ----------
    size_t lenPosto = strlen(campi[3]);
    funcChecking((lenPosto < 2 || lenPosto > 4), LOGNAME, "costruisciVeicoloDaRigaCSV_testing()");
    if (lenPosto < 2 || lenPosto > 4) return v;

    funcChecking((campi[3][0] < 'A' || campi[3][0] > 'E'), LOGNAME, "costruisciVeicoloDaRigaCSV_testing()");
    if (campi[3][0] < 'A' || campi[3][0] > 'E') return v;

    int numPosto = atoi(campi[3] + 1);
    funcChecking((numPosto < 1 || numPosto > 55), LOGNAME, "costruisciVeicoloDaRigaCSV_testing()");
    if (numPosto < 1 || numPosto > 55) return v;

    copiaStringaDifensiva(v.posto, campi[3], sizeof(v.posto));

    // ---------- Validazione campo 5: Piano ----------
    int piano = atoi(campi[4]);
    funcChecking((piano < 0 || piano > 4), LOGNAME, "costruisciVeicoloDaRigaCSV_testing()");
    if (piano < 0 || piano > 4) return v;
    v.piano = piano;

    // Se siamo arrivati fin qui, la struct � valida
    *esito = 1;
    return v;
}

Veicolo acquisisciVeicoloDaTastiera_testing(const char *LOGNAME) {
    Veicolo v;
    char buffer[32];

    // TARGA: LLNNNLL
    int valida = 0;
    do {
        printf("Inserisci la targa (formato LLNNNLL, es. AB123CD): ");
        scanf("%7s", buffer);
        while (getchar() != '\n');
        funcChecking(
            (strlen(buffer) == 7 &&
            isalpha(buffer[0]) && isalpha(buffer[1]) &&
            isdigit(buffer[2]) && isdigit(buffer[3]) && isdigit(buffer[4]) &&
            isalpha(buffer[5]) && isalpha(buffer[6])), LOGNAME, "acquisisciVeicoloDaTastiera_testing()");

        if (strlen(buffer) == 7 &&
            isalpha(buffer[0]) && isalpha(buffer[1]) &&
            isdigit(buffer[2]) && isdigit(buffer[3]) && isdigit(buffer[4]) &&
            isalpha(buffer[5]) && isalpha(buffer[6])) {
            valida = 1;
        } else {
            printf("Formato targa non valido. Riprova.\n");
        }
    } while (!valida);
    strcpy(v.targa, buffer);

    // TIPO: Auto, Moto, Furgone
    valida = 0;
    do {
        printf("Inserisci il tipo di veicolo (Auto, Moto, Furgone): ");
        scanf("%9s", buffer);
        while (getchar() != '\n');
        formattaStringa(buffer);
        funcChecking((strcmp(buffer, "Auto") == 0 || strcmp(buffer, "Moto") == 0 || strcmp(buffer, "Furgone") == 0),
         LOGNAME, "acquisisciVeicoloDaTastiera_testing()");
        if (strcmp(buffer, "Auto") == 0 || strcmp(buffer, "Moto") == 0 || strcmp(buffer, "Furgone") == 0) {
            valida = 1;
        } else {
            printf("Tipo non valido. Ammessi: Auto, Moto, Furgone.\n");
        }
    } while (!valida);
    strcpy(v.tipo, buffer);

    // ORA INGRESSO: HH:MM
    valida = 0;
    do {
        printf("Inserisci l'orario di ingresso (formato HH:MM): ");
        scanf("%5s", buffer);
        while (getchar() != '\n');
        funcChecking((strlen(buffer) == 5 && buffer[2] == ':'), LOGNAME, "acquisisciVeicoloDaTastiera_testing()");
        if (strlen(buffer) == 5 && buffer[2] == ':') {
            char hh[3], mm[3];
            strncpy(hh, buffer, 2); hh[2] = '\0';
            strncpy(mm, buffer + 3, 2); mm[2] = '\0';

            int h = atoi(hh);
            int m = atoi(mm);

            funcChecking((h >= 0 && h <= 23 && m >= 0 && m <= 59), LOGNAME, "acquisisciVeicoloDaTastiera_testing()");
            if (h >= 0 && h <= 23 && m >= 0 && m <= 59) {
                valida = 1;
            } else {
                printf("Valori ora non validi. Ore 0�23, minuti 0�59.\n");
            }
        } else {
            printf("Formato ora non corretto. Riprova.\n");
        }
    } while (!valida);
    strcpy(v.oraIngresso, buffer);

    // POSTO: es. A12 (lettera + 1-55)
    valida = 0;
    do {
        printf("Inserisci il numero del posto (es. A12): ");
        scanf("%4s", buffer);
        while (getchar() != '\n');
        funcChecking((strlen(buffer) >= 2 && strlen(buffer) <= 4 && isalpha(buffer[0])), LOGNAME, "acquisisciVeicoloDaTastiera_testing()");
        if (strlen(buffer) >= 2 && strlen(buffer) <= 4 && isalpha(buffer[0])) {
            int numero = atoi(buffer + 1);
            if (numero >= 1 && numero <= 55) {
                valida = 1;
            } else {
                printf("Numero posto fuori intervallo (1–55).\n");
            }
        } else {
            printf("Formato posto non valido. Usa formato come A12.\n");
        }
    } while (!valida);
    strcpy(v.posto, buffer);

    // PIANO: 0�4
    valida = 0;
    do {
        printf("Inserisci il piano (intero da 0 a 4): ");
        funcChecking((scanf("%d", &v.piano) != 1),
         LOGNAME, "acquisisciVeicoloDaTastiera_testing()");
        if (scanf("%d", &v.piano) != 1) {
            while (getchar() != '\n');
            printf("Input non valido. Inserisci un numero intero.\n");
        } else if (v.piano < 0 || v.piano > 4) {
            printf("Valore piano fuori intervallo (0�4).\n");
        } else {
            valida = 1;
        }
    } while (!valida);
    while (getchar() != '\n');

    return v;
}
int confrontaVeicoliPerTarga_testing(const Veicolo* v1, const Veicolo* v2, const char *LOGNAME) {
    funcChecking((!v1 || !v2), LOGNAME, "confrontaVeicoliPerTarga_testing()");
    if (!v1 || !v2) return 0; // fallback confrontaVeicoliPerTarga_testing
    return strcmp(v1->targa, v2->targa);
}


void stampaVeicolo_testing(Veicolo *v, const char *LOGNAME) {
//    funcChecking((*v), LOGNAME, "stampaVeicolo_testing()"); tipo incompatibile per il controllo !
    printf("Targa:           %s\n", v->targa);
    printf("Tipo:            %s\n", v->tipo);
    printf("Ora ingresso:    %s\n", v->oraIngresso);
    printf("Posto assegnato: %s\n", v->posto);
    printf("Piano:           %d\n", v->piano);
}

Veicolo costruisciVeicoloDaTarga_testing(const char* targa, const char *LOGNAME) {
    Veicolo v;
    //    funcChecking((v), LOGNAME, "costruisciVeicoloDaTarga_testing()"); tipo incompatibile per il controllo !
    memset(&v, 0, sizeof(Veicolo));            // Azzeramento completo per sicurezza
    strncpy(v.targa, targa, sizeof(v.targa) - 1);
    v.targa[sizeof(v.targa) - 1] = '\0';        // Null-terminate forzata
    return v;
}

RegistroUscita *registraUscita_testing(Veicolo v, const char *LOGNAME){
    RegistroUscita *registro = malloc(sizeof(RegistroUscita));
//    funcChecking((registro), LOGNAME, "registraUscita_testing()");  tipo incompatibile per il controllo !
    if (registro == NULL) {
        fprintf(stderr, "Errore di allocazione memoria per RegistroUscita.\n");
        return NULL;
    }

    strncpy(registro->targa, v.targa, sizeof(registro->targa));
    registro->targa[sizeof(registro->targa) - 1] = '\0';

    strncpy(registro->oraIngresso, v.oraIngresso, sizeof(registro->oraIngresso));
    registro->oraIngresso[sizeof(registro->oraIngresso) - 1] = '\0';

    // I campi oraUscita e tariffa verranno completati successivamente
    char input[6];
    bool orarioValido = false;
    funcChecking((!orarioValido), LOGNAME, "registraUscita_testing()");

    while (!orarioValido) {
        printf("Inserisci orario di uscita (formato HH:MM): ");
        funcChecking((scanf("%5s", input) != 1), LOGNAME, "registraUscita_testing()");
        if (scanf("%5s", input) != 1) {
            printf("Errore lettura input. Riprova.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');
        funcChecking((strlen(input) != 5 || input[2] != ':' ||
            !isdigit(input[0]) || !isdigit(input[1]) ||
            !isdigit(input[3]) || !isdigit(input[4])), LOGNAME, "registraUscita_testing()");

        if (strlen(input) != 5 || input[2] != ':' ||
            !isdigit(input[0]) || !isdigit(input[1]) ||
            !isdigit(input[3]) || !isdigit(input[4])) {
            printf("Formato non valido. Usa HH:MM.\n");
            continue;
        }

        int hh = (input[0] - '0') * 10 + (input[1] - '0');
        int mm = (input[3] - '0') * 10 + (input[4] - '0');
        funcChecking((hh < 0 || hh > 23 || mm < 0 || mm > 59), LOGNAME, "registraUscita_testing()");
        if (hh < 0 || hh > 23 || mm < 0 || mm > 59) {
            printf("Orario non valido. Ore [0-23], minuti [0-59].\n");
            continue;
        }

        orarioValido = true;
        strncpy(registro->oraUscita, input, sizeof(registro->oraUscita));
        registro->oraUscita[sizeof(registro->oraUscita) - 1] = '\0';
    }
        // Calcolo durata del parcheggio in minuti
    int h_in, m_in, h_out, m_out;
    sscanf(v.oraIngresso, "%2d:%2d", &h_in, &m_in);
    sscanf(registro->oraUscita, "%2d:%2d", &h_out, &m_out);

    int minutiIngresso = h_in * 60 + m_in;
    int minutiUscita = h_out * 60 + m_out;
    int durataMinuti = minutiUscita - minutiIngresso;

    while (durataMinuti < 0) {
        funcChecking((durataMinuti < 0), LOGNAME, "registraUscita_testing()");
        printf("Errore: orario di uscita precedente all'ingresso.\n");
        printf("Reinserisci orario di uscita (formato HH:MM): ");
        funcChecking((scanf("%5s", input) != 1), LOGNAME, "registraUscita_testing()");
        if (scanf("%5s", input) != 1) {
            printf("Errore lettura input. Riprova.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');
        funcChecking((strlen(input) != 5 || input[2] != ':' ||
            !isdigit(input[0]) || !isdigit(input[1]) ||
            !isdigit(input[3]) || !isdigit(input[4])), LOGNAME, "registraUscita_testing()");

        if (strlen(input) != 5 || input[2] != ':' ||
            !isdigit(input[0]) || !isdigit(input[1]) ||
            !isdigit(input[3]) || !isdigit(input[4])) {
            printf("Formato non valido. Usa HH:MM.\n");
            continue;
        }

        int hh = (input[0] - '0') * 10 + (input[1] - '0');
        int mm = (input[3] - '0') * 10 + (input[4] - '0');

        funcChecking((hh < 0 || hh > 23 || mm < 0 || mm > 59), LOGNAME, "registraUscita_testing()");
        if (hh < 0 || hh > 23 || mm < 0 || mm > 59) {
            printf("Orario non valido. Ore [0-23], minuti [0-59].\n");
            continue;
        }

        strncpy(registro->oraUscita, input, sizeof(registro->oraUscita));
        registro->oraUscita[sizeof(registro->oraUscita) - 1] = '\0';

        sscanf(registro->oraUscita, "%2d:%2d", &h_out, &m_out);
        minutiUscita = h_out * 60 + m_out;
        durataMinuti = minutiUscita - minutiIngresso;
    }

    int quartiOra = (durataMinuti + 14) / 15;

    float tariffaPerQuarto = 0.0f;

    // QUI che assert utilizzare?
    if (strcmp(v.tipo, "Auto") == 0)
        tariffaPerQuarto = 0.375f;
    else if (strcmp(v.tipo, "Moto") == 0)
        tariffaPerQuarto = 0.25f;
    else if (strcmp(v.tipo, "Furgone") == 0)
        tariffaPerQuarto = 0.50f;
    else {
        printf("Tipo veicolo sconosciuto. Tariffa base applicata: 0.375 € per 15min.\n");
        tariffaPerQuarto = 0.375f;
    }

    registro->tariffa = quartiOra * tariffaPerQuarto;

    // Stampa riepilogo
    printf("\n--- Riepilogo Uscita Veicolo ---\n");
    printf("Targa:          %s\n", registro->targa);
    printf("Tipo veicolo:   %s\n", v.tipo);
    printf("Ingresso:       %s\n", registro->oraIngresso);
    printf("Uscita:         %s\n", registro->oraUscita);
    printf("Durata:         %d minuti (%d quarti d’ora)\n", durataMinuti, quartiOra);
    printf("Tariffa:        €%.2f\n", registro->tariffa);
    printf("-------------------------------\n");

    return registro;
}

bool confrontaPosti_testing(const Veicolo* v1, const Veicolo* v2, const char *LOGNAME) {
    funcChecking((!v1 || !v2), LOGNAME, "confrontaPosti_testing()");
    if (!v1 || !v2) return false;
    return strcasecmp(v1->posto, v2->posto) == 0; // confronto case-insensitive
}

Veicolo costruisciVeicoloDaPosto_testing(const char* posto, const char *LOGNAME) {
    Veicolo v;
    memset(&v, 0, sizeof(Veicolo));
//    funcChecking((posto), LOGNAME, "costruisciVeicoloDaPosto_testing()"); TIPO NO NCOMPATIBILE
    if (posto) {
        strncpy(v.posto, posto, sizeof(v.posto));
        v.posto[sizeof(v.posto) - 1] = '\0';
    }
    return v;
}


void salvaVeicoloCSV_testing(FILE* fp, const Veicolo* v, const char *LOGNAME) {
    funcChecking((!fp || !v), LOGNAME, "costruisciVeicoloDaPosto_testing()");
    if (!fp || !v) return;
    fprintf(fp, "%s,%s,%s,%s,%d\n",
            v->targa,
            v->tipo,
            v->oraIngresso,
            v->posto,
            v->piano);
}

const char* estraiPosto_testing(const Veicolo* v, const char *LOGNAME) {
    funcChecking((!v), LOGNAME, "estraiPosto_testing()");
    if (!v) return NULL;
    return v->posto;
}



Nodo* costruisciAlberoCSV_testing(const char* nomeFileCSV, const char *LOGNAME) {
    funcChecking((nomeFileCSV == NULL), LOGNAME, "costruisciAlberoCSV_testing()");
    if (nomeFileCSV == NULL) {
        fprintf(stderr, "Errore: nome del file CSV passato a costruisciAlberoCSV nullo.\n");
        return NULL;
    }

    int numRighe = 0;
    char** righe = leggiRigheCSV(nomeFileCSV, &numRighe);

    funcChecking((!righe || numRighe == 0), LOGNAME, "costruisciAlberoCSV_testing()");
    if (!righe || numRighe == 0) {
        fprintf(stderr, "Errore: nessuna riga valida trovata in %s.\n", nomeFileCSV);
        return NULL;
    }

    Nodo* radice = NULL;

    // Ciclo principale: costruzione dell'albero nodo per nodo
    for (int i = 0; i < numRighe; i++) {
        int esito = 0;
        Veicolo v = costruisciVeicoloDaRigaCSV(righe[i], &esito);
        funcChecking((esito), LOGNAME, "costruisciAlberoCSV_testing()");

        if (esito) {
            radice = inserisciNodo(radice, v);
        } else {
            fprintf(stderr, "Riga malformata ignorata: \"%s\"\n", righe[i]);
        }
    }

    // Deallocazione memoria delle righe lette
    liberaRigheCSV(righe, numRighe);

    return radice;
}
Nodo* inserisciNodo_testing(Nodo* radice, Veicolo veicolo, const char *LOGNAME) {
    funcChecking((radice == NULL), LOGNAME, "inserisciNodo_testing()");
    if (radice == NULL) {
        Nodo* nuovo = malloc(sizeof(Nodo));
//        funcChecking((nuovo), LOGNAME, "inserisciNodo_testing()"); TIPO NON COMPATIBILE
        if (!nuovo) {
            fprintf(stderr, "Errore di allocazione memoria in inserisciNodo.\n");
            return NULL;
        }
        Veicolo* copia = malloc(sizeof(Veicolo));
        funcChecking((!copia), LOGNAME, "inserisciNodo_testing()");
        if (!copia) {
            fprintf(stderr, "Errore di allocazione per Veicolo.\n");
            free(nuovo);
            return NULL;
        }
    *copia = veicolo;  // Copia effettiva del contenuto
    nuovo->dato = copia;
        nuovo->sinistra = nuovo->destra = NULL;
        return nuovo;
    }

    int cmp = confrontaVeicoliPerTarga(&veicolo, radice->dato);

    // QUI
    if (cmp < 0) {
        radice->sinistra = inserisciNodo(radice->sinistra, veicolo);
    } else if (cmp > 0) {
        radice->destra = inserisciNodo(radice->destra, veicolo);
    } else {
        fprintf(stderr, "Targa duplicata: (inserimento ignorato)\n");
    }

    return radice;
}


Nodo* ricercaVeicolo_testing(Nodo* radice, const char *LOGNAME) {
    char targa[8];
    printf("Inserisci la targa da cercare: ");
    scanf("%7s", targa);
    while (getchar() != '\n');

    Nodo* corrente = radice;
    Veicolo temp=costruisciVeicoloDaTarga(targa);
    funcChecking((corrente != NULL), LOGNAME, "ricercaVeicolo_testing()");
    while (corrente != NULL) {
        int cmp = confrontaVeicoliPerTarga(&temp, corrente->dato);
        //  QUI
        if (cmp == 0) {
            printf("Veicolo trovato:\n");
            stampaVeicolo(corrente->dato);
            return corrente;
        } else if (cmp < 0) {
            corrente = corrente->sinistra;
        } else {
            corrente = corrente->destra;
        }
    }

    printf("Nessun veicolo trovato con la targa \"%s\".\n", targa);
    return NULL;
}

Nodo* aggiungiVeicolo_testing(Nodo* radice, Veicolo v, const char *LOGNAME) {
    Nodo* corrente = radice;
    while (corrente != NULL) {
        funcChecking((corrente != NULL), LOGNAME, "aggiungiVeicolo_testing()");
        int cmp = confrontaVeicoliPerTarga(&v, corrente->dato);
        if (cmp == 0) {
            printf("Veicolo con targa \"%s\" gi� presente. Inserimento annullato.\n", v.targa);
            return radice;
        } else if (cmp < 0) {
            corrente = corrente->sinistra;
        } else {
            corrente = corrente->destra;
        }
    }

    radice = inserisciNodo(radice, v);
    printf("Veicolo inserito correttamente:\n");
    stampaVeicolo(&v);

    return radice;
}


RegistroUscita* eliminaVeicolo_testing(Nodo** radice, const char *targa, const char *LOGNAME) {
    // Creazione di un Veicolo temporaneo con sola targa valorizzata
//    funcChecking((radice), LOGNAME, "eliminaVeicolo_testing()");
//    funcChecking((targa), LOGNAME, "eliminaVeicolo_testing()");
    Veicolo veicoloChiave = costruisciVeicoloDaTarga(targa);

    Nodo* corrente = *radice;
    Nodo* padre = NULL;

    // Ricerca del nodo da eliminare
    while (corrente != NULL) {
        int cmp = confrontaVeicoliPerTarga(&veicoloChiave, corrente->dato);
        funcChecking((cmp == 0), LOGNAME, "eliminaVeicolo_testing()");
        if (cmp == 0) {
            break;  // nodo trovato
        }
        padre = corrente;
        corrente = (cmp < 0) ? corrente->sinistra : corrente->destra;
    }

    // Nodo non trovato
    funcChecking((corrente != NULL), LOGNAME, "eliminaVeicolo_testing()");
    if (corrente == NULL) {
        printf("Nessun veicolo trovato con la targa \"%s\".\n", targa);
        return NULL;
    }

    printf("Veicolo trovato:\n");
    stampaVeicolo(corrente->dato);
    RegistroUscita* registro = registraUscita(*(corrente->dato));

    // Eliminazione del nodo trovato

    // Caso 1: nodo con al pi� un figlio
    Nodo* nuovoSottoalbero = NULL;
    if (corrente->sinistra == NULL) {
        nuovoSottoalbero = corrente->destra;
    } else if (corrente->destra == NULL) {
        nuovoSottoalbero = corrente->sinistra;
    } else {
        // Caso 2: nodo con due figli
        // Si cerca il successore in-order (minimo nel sottoalbero destro)
        Nodo* successore = corrente->destra;
        Nodo* padreSuccessore = corrente;

        while (successore->sinistra != NULL) {
            padreSuccessore = successore;
            successore = successore->sinistra;
        }

        // Sostituzione del contenuto del nodo corrente con quello del successore
        corrente->dato = successore->dato;

        // Eliminazione fisica del successore
        if (padreSuccessore->sinistra == successore) {
            padreSuccessore->sinistra = successore->destra;
        } else {
            padreSuccessore->destra = successore->destra;
        }

        free(successore);

        printf("Veicolo con targa \"%s\" eliminato correttamente.\n", targa);
        return registro;
    }

    // Collegamento del nuovo sottoalbero al padre
    funcChecking((padre != NULL), LOGNAME, "eliminaVeicolo_testing()");
    if (padre == NULL) {
        // Il nodo eliminato era la radice
        free(corrente);
        *radice = nuovoSottoalbero;
        printf("Veicolo con targa \"%s\" eliminato correttamente (era la radice).\n", targa);
        return registro;
    }

    if (padre->sinistra == corrente) {
        padre->sinistra = nuovoSottoalbero;
    } else {
        padre->destra = nuovoSottoalbero;
    }

    free(corrente);
    printf("Veicolo con targa \"%s\" eliminato correttamente.\n", targa);
    return registro;
}


void visitaInOrdine_testing(Nodo* radice, const char *LOGNAME) {
    funcChecking((radice == NULL), LOGNAME, "visitaInOrdine_testing()");
    if (radice == NULL) return;
    visitaInOrdine(radice->sinistra);
    stampaVeicolo(radice->dato);
    visitaInOrdine(radice->destra);
}

void visitaPreOrdine_testing(Nodo* radice, const char *LOGNAME) {
    funcChecking((radice == NULL), LOGNAME, "visitaPreOrdine_testing()");
    if (radice == NULL) return;
    stampaVeicolo(radice->dato);
    visitaPreOrdine(radice->sinistra);
    visitaPreOrdine(radice->destra);
}

void visitaPostOrdine_testing(Nodo* radice, const char *LOGNAME) {
    funcChecking((radice == NULL), LOGNAME, "visitaPostOrdine_testing()");
    if (radice == NULL) return;
    visitaPostOrdine(radice->sinistra);
    visitaPostOrdine(radice->destra);
    stampaVeicolo(radice->dato);
}


bool postoOccupato_testing(Nodo* radice, const char* postoRicercato, const char *LOGNAME) {
    funcChecking((radice == NULL  || postoRicercato == NULL ), LOGNAME, "postoOccupato_testing()");
    if (radice == NULL || postoRicercato == NULL) return false;

    Veicolo veicoloFittizio = costruisciVeicoloDaPosto(postoRicercato);

    funcChecking((confrontaPosti(radice->dato, &veicoloFittizio)), LOGNAME, "postoOccupato_testing()");
    if (confrontaPosti(radice->dato, &veicoloFittizio)) {
        return true;
    }

    return postoOccupato(radice->sinistra, postoRicercato) ||
           postoOccupato(radice->destra, postoRicercato);
}


void raccogliVeicoli_testing(Nodo* radice, Veicolo** array, int* indice, const char *LOGNAME) {
    funcChecking((radice == NULL || array == NULL || indice == NULL), LOGNAME, "raccogliVeicoli_testing()");
    if (radice == NULL || array == NULL || indice == NULL) return;

    array[*indice] = radice->dato;
    (*indice)++;

    raccogliVeicoli(radice->sinistra, array, indice);
    raccogliVeicoli(radice->destra, array, indice);
}


bool isTargaValida_testing(const char *targa,const char *LOGNAME){
    funcChecking((!targa || strlen(targa) != 7 ), LOGNAME, "isTargaValida_testing()");
    if (!targa || strlen(targa) != 7)
        return false;

    for (int i = 0; i < 7; i++)
    {
        funcChecking(((i < 2 || i > 4) && !isupper(targa[i])), LOGNAME, "isTargaValida_testing()");
        if ((i < 2 || i > 4) && !isupper(targa[i]))
            return false;
        funcChecking((i >= 2 && i <= 4 && !isdigit(targa[i])), LOGNAME, "isTargaValida_testing()");
        if (i >= 2 && i <= 4 && !isdigit(targa[i]))
            return false;
    }

    return true;
}

void mescolaVeicoli_testing(Veicolo** array, int n, const char *LOGNAME) {
    funcChecking((!array || n <= 1), LOGNAME, "mescolaVeicoli_testing()");
    if (!array || n <= 1) return;
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Veicolo* temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void copiaStringaDifensiva_testing(char *dest, const char *src, size_t maxLen, const char *LOGNAME)
{
    funcChecking((true), LOGNAME, "copiaStringaDifensiva_testing()");
    strncpy(dest, src, maxLen);
    dest[maxLen - 1] = '\0';
}

void liberaRigheCSV_testing(char **righe, int numRighe, const char *LOGNAME)
{
    funcChecking((righe == NULL || numRighe <= 0), LOGNAME, "liberaRigheCSV_testing()");
    if (righe == NULL || numRighe <= 0)
        return;

    for (int i = 0; i < numRighe; i++)
    {
        free(righe[i]); // libera ciascuna riga
    }

    free(righe); // libera l�array di puntatori
}

void formattaStringa_testing(char *str, const char *LOGNAME)
{
    bool inizioParola = true;

    for (int i = 0; str[i] != '\0'; i++)
    {
        funcChecking((isalpha(str[i])), LOGNAME, "formattaStringa_testing()");
        if (isalpha(str[i]))
        {
            funcChecking((inizioParola), LOGNAME, "formattaStringa_testing()");
            if (inizioParola)
            {
                str[i] = toupper(str[i]);
                inizioParola = false;
            }
            else
            {
                str[i] = tolower(str[i]);
            }
        }
        else
        {
            inizioParola = true;
        }
    }
}

bool checkLogDir_testing(const char *LOGNAME)
{
    /* controlliamo che la directory log
    nella quale andremo ad inserire i file .log
    */
    DIR *dir = opendir("./log/");
//    funcChecking((dir), LOGNAME, "checkLogDir_testing()"); TIPO INCOMPATIBILE PER IL CONTROLLO
    if (dir)
    {
        // directory esistente restituisco una flag
        closedir(dir);
        return true;
    }
    else if (ENOENT == errno)
    {
        #ifdef _WIN32
            mkdir("./log", 0777);
        #else
            mkdir("./log", 0777);
        #endif
        // directory inesistente percio la creo
        // il valore numerico in argomento e la modalita di creazione della cartella
        // https://linux.die.net/man/2/mkdir
        return true;
    }
    else
    {
        /*
        In caso di eccezioni non gestite
        o di eventuali problemi ad accedere alla
        dir, la funzione annulla la creazione e
        restituisce la flag
        */
        return false;
    }
}


void avviaTest(){
    printf("Avvio test.....\n");
    // Creazione di file di LOG + variabili di test
    const char *LOGNAME = createLogFile();
    int numRighe = 10;
//    Veicolo* v1;
//    Veicolo* v2;
//    FILE *fp;

    // I/O - Functions
    char** righe = leggiRigheCSV_testing("parcheggio.csv", &numRighe, LOGNAME);
/*     scriviCSV_testing("parcheggio.csv", v1, numRighe, LOGNAME);
 *
 *     // ManagenetVeicoli Functions
 *     costruisciVeicoloDaRigaCSV_testing(righe, 10, LOGNAME);
 *     v1 = acquisisciVeicoloDaTastiera_testing(LOGNAME);
 *     v2 = v1;
 *     int result = confrontaVeicoliPerTarga_testing(v1, v2, LOGNAME);
 *     stampaVeicolo(v1);
 *     Veicolo costruisciVeicoloDaTarga_testing("AB123CD", LOGNAME);
 *     RegistroUscita *registraUscita_testing(v1, LOGNAME);
 *     Veicolo* v3 = Veicolo costruisciVeicoloDaPosto_testing("A1", LOGNAME);
 *     salvaVeicoloCSV_testing(fp, v1, LOGNAME);
 *     const char* postoEstratto = estraiPosto_testing(v1,LOGNAME);
 *
 *     // StutturaDati Functions
 *     Nodo* n = costruisciAlberoCSV_testing("parcheggio.csv", LOGNAME);
 *     Nodo* n1 = inserisciNodo_testing(n, v1, LOGNAME);
 *     Nodo* n2 = ricercaVeicolo_testing(n, LOGNAME);
 *     Nodo* radice = aggiungiVeicolo_testing(n, v1, LOGNAME);
 *     RegistroUscita* ru = eliminaVeicolo_testing(radice, "AB123CD", LOGNAME);
 *     visitaInOrdine_testing(radice, LOGNAME);
 *     visitaPreOrdine_testing(radice, LOGNAME);
 *     visitaPostOrdine_testing(radice, LOGNAME);
 *     bool postoOccupato = postoOccupato_testing(radice, "A1", LOGNAME);
 *     raccogliVeicoli_testing(Nodo* radice, Veicolo** array, int* indice, LOGNAME);
 *
 *     // Utils Functions
 *     bool istargaValida = isTargaValida_testing("AB123CD",LOGNAME);
 *     mescolaVeicoli_testing(Veicolo** array, int n, LOGNAME);
 *     void copiaStringaDifensiva_testing(char *dest, const char *src, size_t maxLen, LOGNAME);
 *     void liberaRigheCSV_testing(char **righe, int numRighe, LOGNAME);
 *     void formattaStringa_testing(char *str, LOGNAME);
 *     bool checkLogDir_testing(LOGNAME);
 */
    // Sul serio dobbiamo testare anche le funzioni di LOG?!
}
