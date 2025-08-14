#include "dominioVeicoli.h"
#include "StrutturaDati.h"
#include <stdio.h>
#include <stdlib.h>

Nodo* ricercaVeicolo(Nodo* radice) {
    char targa[8];
    printf("Inserisci la targa da cercare: ");
    scanf("%7s", targa);
    while (getchar() != '\n');

    Nodo* corrente = radice;
    Veicolo temp=costruisciVeicoloDaTarga(targa);
    while (corrente != NULL) {
        int cmp = confrontaVeicoliPerTarga(&temp, corrente->dato);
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

Nodo* modificaVeicolo(Nodo* radice, Nodo* nodo) {
    if (!nodo || !nodo->dato) {
        printf("Nodo non valido.\n");
        return radice;
    }

    printf("\n--- Inserisci i nuovi dati per il veicolo selezionato ---\n");
    Veicolo nuovo = acquisisciVeicoloDaTastiera();

    // Rimuove il veicolo precedente e inserisce quello nuovo
    radice = eliminaNodoAUX(radice, nodo->dato);
    radice = aggiungiVeicolo(radice, nuovo);

    printf("Veicolo aggiornato correttamente.\n");
    return radice;
}