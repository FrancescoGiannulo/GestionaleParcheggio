#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include "StrutturaDati.h"
#include "testing.h"
#include "utils.h"
#include "IOfun.h"
#include "managementVeicoli.h"
#include "dominioVeicoli.h"
#include "analisiUscite.h"
#include "ricercaFiltrata.h"

/**
 * @file main.c
 * @brief Entry point del progetto Gestionale Parcheggio.
 *
 * Questo modulo rappresenta il punto di ingresso del programma gestionale per un parcheggio multipiano.
 * Il programma carica i dati iniziali da un file CSV utilizzando un albero binario di ricerca (BST) come struttura dati principale,
 * ed espone un'interfaccia testuale che consente all'utente di eseguire diverse operazioni gestionali.
 *
 * Le operazioni disponibili includono:
 * - Visualizzazione dei veicoli presenti nel parcheggio con diverse modalita' di visita dell'albero (in-order, pre-order, post-order)
 * - Registrazione di nuovi veicoli, con verifica difensiva di disponibilita' del posto
 * - Registrazione delle uscite dei veicoli, con aggiornamento del registro uscite
 * - Ricerca di un veicolo tramite targa
 * - Modifica delle informazioni relative a un veicolo gia' registrato
 * - Generazione di un file JSON di log
 * - Visualizzazione delle statistiche della sessione corrente (sia per veicoli presenti che per uscite)
 * - Salvataggio su file CSV al termine della sessione, con mescolamento casuale dell'ordine
 * - Uscita senza salvataggio
 *
 * Il modulo non accede mai direttamente alla struttura interna del tipo Veicolo, rispettando il paradigma ADT.
 * Tutti gli accessi e modifiche ai membri della struttura sono effettuati tramite le funzioni esposte nel modulo `managementVeicoli.c`.
 * La funzione `main()` e' robusta e gestisce input errati con tecniche di programmazione difensiva.
 * Migliorie UX: conferme su eliminazioni e cambio posto, sottomenù "Gestione veicoli" con scorciatoie, stampa tabellare.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco - matricola 830947
 *
 * @date Luglio 2025
 *
 * @note Compilato e testato con Code::Blocks
 *
 * @par Esecuzione test
 * La suite di test (`avviaTest`) viene eseguita automaticamente all'avvio,
 * prima di presentare il menu dell'applicazione.
 *
 * @see StrutturaDati.h
 * @see managementVeicoli.h
 * @see IOfun.h
 * @see utils.h
 * @see testing.h
 */
/**
 * @brief Entry point dell'applicazione Gestionale Parcheggio.
 *
 * Esegue la suite di test automatizzati all'avvio, costruisce l'albero dei veicoli
 * a partire dal file CSV `parcheggio.csv` e presenta un menu testuale per:
 * - visualizzare i veicoli (visite in-order, pre-order, post-order);
 * - effettuare ricerche filtrate;
 * - aggiungere veicoli con validazioni difensive;
 * - registrare l'uscita di un veicolo (con registrazione e tariffazione);
 * - cercare e modificare veicoli;
 * - visualizzare statistiche di sessione;
 * - salvare su CSV o uscire senza salvare.
 *
 * @return 0 in caso di terminazione regolare.
 */
int main()
{
    // Esegue sempre la suite di test ad ogni run
    avviaTest();

    Nodo *radice = costruisciAlberoCSV("parcheggio.csv");
    Nodo *cerc = NULL;
    printf("Benvenuto nel programma gestionale parcheggio multipiano.\n");
    printf("Albero di gestione costruito con successo.\n");
    int choice;
    do
    {
        printf("\n===== Menu =====\n");
        printf("1. Visualizza veicoli presenti\n");
        printf("2. Registra nuovo veicolo\n");
        printf("3. Registra uscita veicolo\n");
        printf("4. Cerca veicolo\n");
        printf("5. Visualizza statistiche sessione\n");
        printf("6. Esci (salva le modifiche)\n");
        printf("7. Esci senza salvare\n");
        printf("8. Modifica veicolo gia' presente\n");
        printf("Scelta: ");

        if (scanf("%d", &choice) != 1)
        {
            // Input non numerico -> errore
            printf("Input non valido. Inserire un numero compreso tra 1 e 8.\n");
            flushLine();
            continue;
        }
        flushLine();

        switch (choice)
        {
        case 1:
        {
            int visitaChoice;
            printf("Seleziona modalita' di visita:\n");
            printf("1. Visita in-order\n");
            printf("2. Visita pre-order\n");
            printf("3. Visita post-order\n");
            printf("4. Ricerca filtrata\n");
            printf("Scelta: ");

            if (scanf("%d", &visitaChoice) != 1)
            {
                printf("Input non valido. Inserire un numero tra 1 e 3.\n");
                flushLine();
                break;
            }
            flushLine(); // Pulizia buffer

            switch (visitaChoice)
            {
            case 1:
                printf("Avvio visita in-order (tabellare):\n");
                visitaInOrdine(radice);
                break;
            case 2:
                printf("Avvio visita pre-order (tabellare):\n");
                visitaPreOrdine(radice);
                break;
            case 3:
                printf("Avvio visita post-order (tabellare):\n");
                visitaPostOrdine(radice);
                break;
            case 4:
                ricercaFiltrata(radice);
                break;
            default:
                printf("Scelta non valida. Inserire un numero compreso tra 1 e 4.\n");
                break;
            }

            break;
        }
        case 2:
        {
            Veicolo *agg = NULL;
            char posto[5];
            do
            {
                if (agg) { liberaVeicolo(agg); agg = NULL; }
                agg = acquisisciVeicoloDaTastiera();
                strcpy(posto, estraiPosto(agg));
                if (postoOccupato(radice, posto))
                {
                    printf("Posto gia' occupato. Riprova con un altro posto.\n");
                }
            } while (postoOccupato(radice, posto));

            radice = aggiungiVeicolo(radice, agg);
            break;
        }
        case 3:
        {
            cerc = ricercaVeicolo(radice);
            if(cerc==NULL){
                break;
            }
            // Conferma uscita
            const char* t = getTarga(getVeicolo(cerc));
            char conf;
            printf("Confermi l'uscita del veicolo %s? (s/n): ", t ? t : "(sconosciuta)");
            if (scanf(" %c", &conf) != 1) { flushLine(); break; }
            flushLine();
            if (conf=='s' || conf=='S') {
                memorizzaUscita(getVeicolo(cerc));
                radice = eliminaNodo(radice, cerc);
            } else {
                printf("Uscita annullata.\n");
            }
            
            break;
        }
        case 4:
        {
            cerc = ricercaVeicolo(radice);
            break;
        }
        case 5:
        {
            calcolaStatisticheUscite();
            break;
        }
        case 6:
        {
            printf("Uscita dal programma. Salvataggio in corso...\n");
            // --- Aggiornamento CSV con ordine casuale ---
            Veicolo *veicoli[512]; // Array statico di puntatori a Veicolo
            int nVeicoli = 0;

            raccogliVeicoli(radice, veicoli, &nVeicoli);    // raccoglie tutti i veicoli dal BST
            mescolaVeicoli(veicoli, nVeicoli);              // shuffle casuale
            scriviCSV("parcheggio.csv", veicoli, nVeicoli); // salvataggio tramite file temporaneo
            break;
        }
        case 7:
        {
            printf("Le modifiche effettuate nella sessione non verranno salvate.\nUscita...\n");
            break;
        }
        case 8:
        {
            modificaVeicolo(radice);
            break;
        }
        default:
            printf("Scelta non valida. Inserire un numero tra 1 e 8.\n");
            break;
        }

    } while (choice != 6 && choice != 7);

    deallocaAlbero(radice);
    return 0;
}
