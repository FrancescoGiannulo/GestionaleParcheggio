#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "strutturaDati.h"
#include "managementVeicoli.h"
#include "IOfun.h"


Nodo* costruisciAlberoDaCSV(const char* nomeFileCSV) {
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
        nuovo->veicolo = veicolo;
        nuovo->sinistro = nuovo->destro = NULL;
        return nuovo;
    }

    int cmp = confrontaVeicoliPerTarga(&veicolo, &(radice->veicolo));

    if (cmp < 0) {
        radice->sinistro = inserisciNodo(radice->sinistro, veicolo);
    } else if (cmp > 0) {
        radice->destro = inserisciNodo(radice->destro, veicolo);
    } else {
        fprintf(stderr, "Targa duplicata: (inserimento ignorato)\n");
    }

    return radice;
}
