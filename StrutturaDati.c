#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "IOfun.h"
#include "utils.h"
#include "StrutturaDati.h"
#include "managementVeicoli.h"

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
static int cmpVeicoloTarga_qsort(const void* a, const void* b) {
    const Veicolo* va = (const Veicolo*)a;
    const Veicolo* vb = (const Veicolo*)b;
    return confrontaVeicoliPerTarga(va, vb);
}

static Nodo* inserisciDaArrayBilanciato(Nodo* radice, Veicolo* arr, int left, int right) {
    if (left > right) return radice;
    int mid = left + (right - left) / 2;
    radice = inserisciNodo(radice, arr[mid]);
    radice = inserisciDaArrayBilanciato(radice, arr, left, mid - 1);
    radice = inserisciDaArrayBilanciato(radice, arr, mid + 1, right);
    return radice;
}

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

    // 1) Parsing righe CSV -> array di Veicolo validi
    int validi = 0, malformate = 0;
    Veicolo* buffer = malloc(sizeof(Veicolo) * numRighe);
    if (!buffer) {
        fprintf(stderr, "Errore di allocazione memoria per buffer veicoli.\n");
        liberaRigheCSV(righe, numRighe);
        return NULL;
    }

    for (int i = 0; i < numRighe; i++) {
        int esito = 0;
        Veicolo v = costruisciVeicoloDaRigaCSV(righe[i], &esito);
        if (esito) {
            buffer[validi++] = v; // copia by-value
        } else {
            malformate++;
            fprintf(stderr, "Riga malformata ignorata: \"%s\"\n", righe[i]);
        }
    }

    // Deallocazione memoria delle righe lette (non piu' necessarie)
    liberaRigheCSV(righe, numRighe);

    if (validi == 0) {
        free(buffer);
        return NULL;
    }

    // 2) Ordina per targa e rimuovi duplicati per costruzione bilanciata stabile
    qsort(buffer, validi, sizeof(Veicolo), cmpVeicoloTarga_qsort);

    Veicolo* unici = malloc(sizeof(Veicolo) * validi);
    if (!unici) {
        fprintf(stderr, "Errore di allocazione memoria per array veicoli unici.\n");
        free(buffer);
        return NULL;
    }

    int nUnici = 0;
    for (int i = 0; i < validi; i++) {
        if (nUnici == 0 || confrontaVeicoliPerTarga(&buffer[i], &unici[nUnici - 1]) != 0) {
            unici[nUnici++] = buffer[i];
        }
    }

    int duplicati = validi - nUnici;

    // 3) Inserimento in ordine bilanciato (median-first) per ridurre degenerazione del BST
    Nodo* radice = NULL;
    radice = inserisciDaArrayBilanciato(radice, unici, 0, nUnici - 1);

    // 4) Cleanup buffer temporanei
    free(buffer);
    free(unici);

    // 5) Messaggio riepilogativo
    fprintf(stderr, "CSV: righe=%d, validi=%d, malformate=%d, duplicati=%d, inseriti=%d\n",
            numRighe, validi, malformate, duplicati, nUnici);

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

Nodo* aggiungiVeicolo(Nodo* radice, Veicolo v) {

    Nodo* corrente = radice;
    while (corrente != NULL) {
        int cmp = confrontaVeicoliPerTarga(&v, corrente->dato);
        if (cmp == 0) {
            const char* t = getTarga(&v);
            printf("Veicolo con targa \"%s\" gia' presente. Inserimento annullato.\n", t ? t : "(sconosciuta)");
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

int contaVeicoli(Nodo* radice, int* numAuto, int* numMoto, int* numFurgoni) {
    if (!numAuto || !numMoto || !numFurgoni) {
        fprintf(stderr, "Errore: puntatori nulli passati a contaVeicoli.\n");
        return 0;
    }

    *numAuto = *numMoto = *numFurgoni = 0;
    return contaVeicoliRicorsiva(radice, numAuto, numMoto, numFurgoni);
}

int contaVeicoliRicorsiva(Nodo* nodo, int* numAuto, int* numMoto, int* numFurgoni) {
    if (nodo == NULL) return 0;

    int sinistra = contaVeicoliRicorsiva(nodo->sinistra, numAuto, numMoto, numFurgoni);
    int destra = contaVeicoliRicorsiva(nodo->destra, numAuto, numMoto, numFurgoni);

    if (isAuto(nodo->dato)) (*numAuto)++;
    else if (isMoto(nodo->dato)) (*numMoto)++;
    else if (isFurgone(nodo->dato)) (*numFurgoni)++;

    return 1 + sinistra + destra;
}

void deallocaAlbero(Nodo* radice) {
    if (radice == NULL)
        return;

    deallocaAlbero(radice->sinistra);
    deallocaAlbero(radice->destra);

    free(radice->dato); // il dato e' un puntatore a Veicolo, allocato dinamicamente
    free(radice);       // libera il nodo stesso
}

Veicolo* getVeicolo(Nodo* nodo) {
    if (!nodo) {
        return NULL;  // programmazione difensiva
    }
    return nodo->dato;
}

// Helper interno con reporting dello stato di "trovato"
static Nodo* eliminaNodo_impl(Nodo* radice, Nodo* daEliminare, int* trovato) {
    if (radice == NULL) {
        return NULL;
    }

    if (radice == daEliminare) {
        // Validazioni sui puntatori ai figli e al dato
        if (radice->dato == NULL) {
            fprintf(stderr, "eliminaNodo: dato nullo nel nodo da eliminare\n");
        }

        // Caso 0 o 1 figlio
        if (radice->sinistra == NULL) {
            Nodo* destra = radice->destra;
            if (radice->dato == NULL) {
                fprintf(stderr, "eliminaNodo: invariante violata (dato NULL)\n");
            }
            free(radice->dato);
            free(radice);
            *trovato = 1;
            return destra;
        }
        if (radice->destra == NULL) {
            Nodo* sinistra = radice->sinistra;
            if (radice->dato == NULL) {
                fprintf(stderr, "eliminaNodo: invariante violata (dato NULL)\n");
            }
            free(radice->dato);
            free(radice);
            *trovato = 1;
            return sinistra;
        }

        // Caso 2 figli: successore in-order (minimo del sottoalbero destro)
        Nodo* padreSucc = radice;
        Nodo* succ = radice->destra;
        while (succ && succ->sinistra != NULL) {
            padreSucc = succ;
            succ = succ->sinistra;
        }
        if (succ == NULL) {
            fprintf(stderr, "eliminaNodo: impossibile trovare il successore in-order\n");
            return radice; // abbandona senza eliminare per non corrompere l'albero
        }
        if (succ->dato == NULL) {
            fprintf(stderr, "eliminaNodo: successore senza dato (invariante violata)\n");
            return radice; // non procedere allo swap
        }

        // Scambia i puntatori al dato tra radice e successore
        Veicolo* tmp = radice->dato;
        radice->dato = succ->dato;
        succ->dato = tmp;

        // Elimina ricorsivamente il successore nella posizione corretta
        if (padreSucc == radice) {
            padreSucc->destra = eliminaNodo_impl(padreSucc->destra, succ, trovato);
        } else {
            padreSucc->sinistra = eliminaNodo_impl(padreSucc->sinistra, succ, trovato);
        }
        // In questo percorso "trovato" deve essere impostato a 1 dal passo ricorsivo
        if (!*trovato) {
            fprintf(stderr, "eliminaNodo: fallita eliminazione del successore\n");
        }
        return radice;
    }

    // Validazioni sui dati per il confronto
    if (daEliminare == NULL) {
        fprintf(stderr, "eliminaNodo: nodo da eliminare nullo\n");
        return radice;
    }
    if (daEliminare->dato == NULL) {
        fprintf(stderr, "eliminaNodo: veicolo del nodo da eliminare nullo\n");
        return radice;
    }
    if (radice->dato == NULL) {
        fprintf(stderr, "eliminaNodo: dato nullo nel nodo corrente (invariante violata)\n");
        // prova comunque a cercare ricorsivamente su entrambi i sottoalberi
        radice->sinistra = eliminaNodo_impl(radice->sinistra, daEliminare, trovato);
        if (!*trovato) {
            radice->destra = eliminaNodo_impl(radice->destra, daEliminare, trovato);
        }
        return radice;
    }

    // Navigazione in base al confronto per targa; gestisce caso cmp==0 con pointer mismatch
    int cmp = confrontaVeicoliPerTarga(daEliminare->dato, radice->dato);
    if (cmp < 0) {
        radice->sinistra = eliminaNodo_impl(radice->sinistra, daEliminare, trovato);
    } else if (cmp > 0) {
        radice->destra = eliminaNodo_impl(radice->destra, daEliminare, trovato);
    } else {
        // Stessa chiave ma non e' lo stesso nodo: struttura anomala (duplicati) o puntatore non in albero
        fprintf(stderr, "eliminaNodo: chiave duplicata o puntatore incoerente, ricerca completa in corso\n");
        radice->sinistra = eliminaNodo_impl(radice->sinistra, daEliminare, trovato);
        if (!*trovato) {
            radice->destra = eliminaNodo_impl(radice->destra, daEliminare, trovato);
        }
    }
    return radice;
}

// Eliminazione di un nodo dato il puntatore al nodo da rimuovere, con error handling
Nodo* eliminaNodo(Nodo* radice, Nodo* daEliminare) {
    if (radice == NULL) {
        fprintf(stderr, "eliminaNodo: radice nulla\n");
        return NULL;
    }
    if (daEliminare == NULL) {
        fprintf(stderr, "eliminaNodo: nodo da eliminare nullo\n");
        return radice;
    }

    int trovato = 0;
    Nodo* nuovaRadice = eliminaNodo_impl(radice, daEliminare, &trovato);
    if (!trovato) {
        fprintf(stderr, "eliminaNodo: nodo non trovato nell'albero\n");
    }
    return nuovaRadice;
}
