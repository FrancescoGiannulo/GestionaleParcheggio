#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include "managementVeicoli.h"
#include "ctype.h"
#include "string.h"
#include "utils.h"
#include "IOfun.h"
#include "StrutturaDati.h"


Veicolo costruisciVeicoloDaRigaCSV(const char* rigaCSV, int* esito) {
    Veicolo v = {0};          // Inizializza tutti i campi a 0
    *esito = 0;               // Di default fallimento

    if (rigaCSV == NULL) return v;

    // Copia difensiva della riga (evita modificare input originale)
    char buffer[128];
    copiaStringaDifensiva(buffer, rigaCSV, sizeof(buffer));

    // Tokenizzazione della riga CSV
    char* campi[5];
    int i = 0;
    char* token = strtok(buffer, ",");

    while (token != NULL && i < 5) {
        campi[i++] = token;
        token = strtok(NULL, ",");
    }

    if (i != 5) {
        // Errore: numero errato di campi
        return v;
    }

    // ---------- Validazione campo 1: Targa ----------
    if (strlen(campi[0]) != 7) return v;
    copiaStringaDifensiva(v.targa, campi[0], sizeof(v.targa));

    // ---------- Validazione campo 2: Tipo ----------
    if (strcmp(campi[1], "Auto") != 0 &&
        strcmp(campi[1], "Moto") != 0 &&
        strcmp(campi[1], "Furgone") != 0)
        return v;
    copiaStringaDifensiva(v.tipo, campi[1], sizeof(v.tipo));

    // ---------- Validazione campo 3: Ora ingresso (HH:MM) ----------
    if (strlen(campi[2]) != 5 || campi[2][2] != ':') return v;
    int hh = atoi(campi[2]);
    int mm = atoi(campi[2] + 3);
    if (hh < 0 || hh > 23 || mm < 0 || mm > 59) return v;
    copiaStringaDifensiva(v.oraIngresso, campi[2], sizeof(v.oraIngresso));

    // ---------- Validazione campo 4: Posto (formato A1–E55) ----------
    size_t lenPosto = strlen(campi[3]);
    if (lenPosto < 2 || lenPosto > 4) return v;
    if (campi[3][0] < 'A' || campi[3][0] > 'E') return v;
    int numPosto = atoi(campi[3] + 1);
    if (numPosto < 1 || numPosto > 55) return v;
    copiaStringaDifensiva(v.posto, campi[3], sizeof(v.posto));

    // ---------- Validazione campo 5: Piano ----------
    int piano = atoi(campi[4]);
    if (piano < 0 || piano > 4) return v;
    v.piano = piano;

    // Se siamo arrivati fin qui, la struct è valida
    *esito = 1;
    return v;
}

int confrontaVeicoliPerTarga(const Veicolo* v1, const Veicolo* v2) {
    if (!v1 || !v2) return 0; // fallback difensivo
    return strcmp(v1->targa, v2->targa);
}
