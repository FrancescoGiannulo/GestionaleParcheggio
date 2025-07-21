#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "StrutturaDati.h"
#include "managementVeicoli.h"
#include "IOfun.h"
#include "utils.h"


Nodo* costruisciAlberoCSV(const char* nomeFileCSV) {
    if (nomeFileCSV == NULL) {
        fprintf(stderr, "Errore: nome del file CSV passato a costruisciAlberoCSV nullo.\n");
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
        Veicolo* copia = malloc(sizeof(Veicolo));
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

Nodo* aggiungiVeicolo(Nodo* radice, Veicolo v) {

    Nodo* corrente = radice;
    while (corrente != NULL) {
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

RegistroUscita* eliminaVeicolo(Nodo** radice, const char *targa) {
    // Creazione di un Veicolo temporaneo con sola targa valorizzata
    Veicolo veicoloChiave = costruisciVeicoloDaTarga(targa);

    Nodo* corrente = *radice;
    Nodo* padre = NULL;

    // Ricerca del nodo da eliminare
    while (corrente != NULL) {
        int cmp = confrontaVeicoliPerTarga(&veicoloChiave, corrente->dato);
        if (cmp == 0) {
            break;  // nodo trovato
        }
        padre = corrente;
        corrente = (cmp < 0) ? corrente->sinistra : corrente->destra;
    }

    // Nodo non trovato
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

void visitaInOrdine(Nodo* radice) {
    if (radice == NULL) return;
    visitaInOrdine(radice->sinistra);
    stampaVeicolo(radice->dato);
    visitaInOrdine(radice->destra);
}

void visitaPreOrdine(Nodo* radice) {
    if (radice == NULL) return;
    stampaVeicolo(radice->dato);
    visitaPreOrdine(radice->sinistra);
    visitaPreOrdine(radice->destra);
}

void visitaPostOrdine(Nodo* radice) {
    if (radice == NULL) return;
    visitaPostOrdine(radice->sinistra);
    visitaPostOrdine(radice->destra);
    stampaVeicolo(radice->dato);
}

bool postoOccupato(Nodo* radice, const char* postoRicercato) {
    if (radice == NULL || postoRicercato == NULL) return false;

    Veicolo veicoloFittizio = costruisciVeicoloDaPosto(postoRicercato);

    if (confrontaPosti(radice->dato, &veicoloFittizio)) {
        return true;
    }

    return postoOccupato(radice->sinistra, postoRicercato) ||
           postoOccupato(radice->destra, postoRicercato);
}

void raccogliVeicoli(Nodo* radice, Veicolo** array, int* indice) {
    if (radice == NULL || array == NULL || indice == NULL) return;

    array[*indice] = radice->dato;
    (*indice)++;

    raccogliVeicoli(radice->sinistra, array, indice);
    raccogliVeicoli(radice->destra, array, indice);
}

