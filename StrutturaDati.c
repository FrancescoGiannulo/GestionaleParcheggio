#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "StrutturaDati.h"
#include "managementVeicoli.h"
#include "IOfun.h"
#include "utils.h"


Nodo* costruisciAlberoCSV(const char* nomeFileCSV) {
    if (nomeFileCSV == NULL) {
        fprintf(stderr, "Errore: nome del file CSV nullo.\n");
        return NULL;
    }

    int numRighe = 0;
    char** righe = leggiRigheCSV(nomeFileCSV, &numRighe);

    if (!righe || numRighe == 0) {
        fprintf(stderr, "Errore: nessuna riga valida trovata in %s.\n", nomeFileCSV);
        return NULL;
    }

    Nodo* radice = NULL;

    // Ciclo principale: costruzione dell'albero nodo per nodo
    for (int i = 0; i < numRighe; i++) {
        int esito = 0;
        Veicolo v = costruisciVeicoloDaRigaCSV(righe[i], &esito);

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

Nodo* inserisciNodo(Nodo* radice, Veicolo veicolo) {
    if (radice == NULL) {
        Nodo* nuovo = malloc(sizeof(Nodo));
        if (!nuovo) {
            fprintf(stderr, "Errore di allocazione memoria in inserisciNodo.\n");
            return NULL;
        }
        nuovo->dato = &veicolo;
        nuovo->sinistra = nuovo->destra = NULL;
        return nuovo;
    }

    int cmp = confrontaVeicoliPerTarga(&veicolo, &(radice->dato));

    if (cmp < 0) {
        radice->sinistra = inserisciNodo(radice->sinistra, veicolo);
    } else if (cmp > 0) {
        radice->destra = inserisciNodo(radice->destra, veicolo);
    } else {
        fprintf(stderr, "Targa duplicata: (inserimento ignorato)\n");
    }

    return radice;
}

Nodo* ricercaVeicolo(Nodo* radice) {
    char targa[8];
    printf("Inserisci la targa da cercare: ");
    scanf("%7s", targa);
    while (getchar() != '\n');

    Nodo* corrente = radice;

    while (corrente != NULL) {
        int cmp = confrontaVeicoliPerTarga(targa, corrente->dato);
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
