#include "dominioVeicoli.h"
#include "StrutturaDati.h"
#include "managementVeicoli.h"
#include "utils.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

Nodo* ricercaVeicolo(Nodo* radice) {
    char targa[8];
    printf("Inserisci la targa da cercare: ");
    scanf("%7s", targa);
    flushLine();
    // Normalizzazione input: converti a maiuscolo per confronto case-insensitive a monte
    for (int i = 0; targa[i] != '\0'; ++i) targa[i] = (char)toupper((unsigned char)targa[i]);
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

void modificaVeicolo(Nodo *radice){
    if (radice == NULL) {
        printf("Albero vuoto: nessun veicolo da modificare.\n");
        return;
    }

    Nodo *mod = ricercaVeicolo(radice);
    if (mod == NULL) {
        return; // Messaggio gia' stampato da ricercaVeicolo
    }

    Veicolo *v = getVeicolo(mod); // Accesso tramite getter esterno (ADT Nodo)
    if (v == NULL) {
        fprintf(stderr, "Errore interno: veicolo nullo nel nodo selezionato.\n");
        return;
    }

    int scelta = 0;
    do {
        const char* targa = getTarga(v);
        printf("\nModifica veicolo (targa: %s)\n", targa ? targa : "(sconosciuta)");
        printf("1. Modifica tipo (Auto/Moto/Furgone)\n");
        printf("2. Modifica ora ingresso (HH:MM)\n");
        printf("3. Modifica posto (es. A12)\n");
        printf("4. Modifica piano (0-4)\n");
        printf("5. Visualizza dati correnti\n");
        printf("0. Fine modifiche\n");
        printf("Scelta: ");

        if (scanf("%d", &scelta) != 1) {
            flushLine();
            printf("Input non valido. Riprova.\n");
            continue;
        }
        flushLine(); // pulizia buffer

        switch (scelta) {
            case 1: {
                char buffer[16];
                int valida = 0;
                do {
                    printf("Nuovo tipo (Auto, Moto, Furgone): ");
                    if (scanf("%15s", buffer) != 1) { flushLine(); continue; }
                    flushLine();
                    formattaStringa(buffer);
                    if (strcmp(buffer, "Auto") == 0 || strcmp(buffer, "Moto") == 0 || strcmp(buffer, "Furgone") == 0) {
                        valida = 1;
                    } else {
                        printf("Tipo non valido. Ammessi: Auto, Moto, Furgone.\n");
                    }
                } while (!valida);
                // ADT Veicolo: modifica tramite puntatore ottenuto dal getter del Nodo
                strncpy(v->tipo, buffer, sizeof(v->tipo)-1);
                v->tipo[sizeof(v->tipo)-1] = '\0';
                printf("Tipo aggiornato.\n");
                break;
            }
            case 2: {
                char buffer[8];
                int valida = 0;
                do {
                    printf("Nuova ora ingresso (HH:MM): ");
                    if (scanf("%7s", buffer) != 1) { flushLine(); continue; }
                    flushLine();
                    if (strlen(buffer) == 5 && buffer[2] == ':') {
                        int hh = atoi(buffer);
                        int mm = atoi(buffer + 3);
                        if (hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59) {
                            valida = 1;
                        } else {
                            printf("Valori ora non validi. Ore 0-23, minuti 0-59.\n");
                        }
                    } else {
                        printf("Formato ora non corretto.\n");
                    }
                } while (!valida);
                strncpy(v->oraIngresso, buffer, sizeof(v->oraIngresso)-1);
                v->oraIngresso[sizeof(v->oraIngresso)-1] = '\0';
                printf("Ora ingresso aggiornata.\n");
                break;
            }
            case 3: {
                char buffer[8];
                int valida = 0;
                const char* vecchioPosto = estraiPosto(v);
                do {
                    printf("Nuovo posto (es. A12): ");
                    if (scanf("%7s", buffer) != 1) { flushLine(); continue; }
                    flushLine();

                    size_t len = strlen(buffer);
                    if (len < 2 || len > 4) { printf("Formato posto non valido.\n"); continue; }
                    if (!isalpha((unsigned char)buffer[0])) { printf("Il primo carattere deve essere una lettera.\n"); continue; }
                    int numero = atoi(buffer + 1);
                    if (numero < 1 || numero > 55) { printf("Numero posto fuori intervallo (1-55).\n"); continue; }

                    buffer[0] = (char)toupper((unsigned char)buffer[0]);

                    // Se il posto non cambia, accetta subito
                    Veicolo vTmp = costruisciVeicoloDaPosto(buffer);
                    if (confrontaPosti(v, &vTmp)) {
                        valida = 1;
                    } else {
                        if (postoOccupato(radice, buffer)) {
                            printf("Posto gia' occupato. Riprova.\n");
                        } else {
                            // Conferma modifica posto
                            char conf;
                            printf("Confermi modifica posto da %s a %s? (s/n): ", vecchioPosto ? vecchioPosto : "?", buffer);
                            if (scanf(" %c", &conf) != 1) { flushLine(); continue; }
                            flushLine();
                            if (conf == 's' || conf == 'S') {
                                valida = 1;
                            } else {
                                printf("Modifica posto annullata.\n");
                                continue;
                            }
                        }
                    }
                } while (!valida);
                strncpy(v->posto, buffer, sizeof(v->posto)-1);
                v->posto[sizeof(v->posto)-1] = '\0';
                printf("Posto aggiornato.\n");
                break;
            }
            case 4: {
                int nuovoPiano;
                int valida = 0;
                do {
                    printf("Nuovo piano (0-4): ");
                    if (scanf("%d", &nuovoPiano) != 1) {
                        flushLine();
                        printf("Input non valido. Inserisci un intero.\n");
                        continue;
                    }
                    flushLine();
                    if (nuovoPiano < 0 || nuovoPiano > 4) {
                        printf("Valore fuori intervallo (0-4).\n");
                    } else {
                        valida = 1;
                    }
                } while (!valida);
                v->piano = nuovoPiano;
                printf("Piano aggiornato.\n");
                break;
            }
            case 5: {
                printf("Dati correnti del veicolo:\n");
                stampaVeicolo(v);
                break;
            }
            case 0:
                printf("Uscita dalla modifica.\n");
                break;
            default:
                printf("Scelta non valida.\n");
                break;
        }
    } while (scelta != 0);
}

// --- Stampa tabellare per visite ---
static void stampaIntestazioneTabella(void) {
    printf("\n%-8s %-8s %-6s %-6s %-5s\n", "Targa", "Tipo", "Ora", "Posto", "Piano");
    printf("%-8s %-8s %-6s %-6s %-5s\n", "------", "----", "----", "-----", "-----");
}

static void stampaRigaTabella(const Veicolo* v) {
    if (!v) return;
    const char* targa = getTarga(v);
    const char* tipo  = getTipo(v);
    const char* ora   = getEntry(v);
    const char* posto = estraiPosto(v);
    int piano         = getPiano(v);
    printf("%-8s %-8s %-6s %-6s %-5d\n",
           targa ? targa : "?",
           tipo ? tipo : "?",
           ora ? ora : "?",
           posto ? posto : "?",
           piano);
}

static void visitaInOrdineTab_(Nodo* n) {
    if (!n) return;
    visitaInOrdineTab_(n->sinistra);
    stampaRigaTabella(getVeicolo(n));
    visitaInOrdineTab_(n->destra);
}

static void visitaPreOrdineTab_(Nodo* n) {
    if (!n) return;
    stampaRigaTabella(getVeicolo(n));
    visitaPreOrdineTab_(n->sinistra);
    visitaPreOrdineTab_(n->destra);
}

static void visitaPostOrdineTab_(Nodo* n) {
    if (!n) return;
    visitaPostOrdineTab_(n->sinistra);
    visitaPostOrdineTab_(n->destra);
    stampaRigaTabella(getVeicolo(n));
}

void stampaTabellaInOrdine(Nodo* radice) {
    stampaIntestazioneTabella();
    visitaInOrdineTab_(radice);
}

void stampaTabellaPreOrdine(Nodo* radice) {
    stampaIntestazioneTabella();
    visitaPreOrdineTab_(radice);
}

void stampaTabellaPostOrdine(Nodo* radice) {
    stampaIntestazioneTabella();
    visitaPostOrdineTab_(radice);
}
