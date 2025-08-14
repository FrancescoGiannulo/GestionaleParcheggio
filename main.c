#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "StrutturaDati.h"
#include "testing.h"
#include "utils.h"
#include "IOfun.h"
#include "managementVeicoli.h"
#include "dominioVeicoli.h"
#include "analisiUscite.h"

/**
 * @file main.c
 * @brief Entry point del progetto Gestionale Parcheggio.
 *
 * Questo modulo rappresenta il punto di ingresso del programma gestionale per un parcheggio multipiano.
 * Il programma carica i dati iniziali da un file CSV utilizzando un albero binario di ricerca (BST) come struttura dati principale,
 * ed espone un’interfaccia testuale che consente all’utente di eseguire diverse operazioni gestionali.
 *
 * Le operazioni disponibili includono:
 * - Visualizzazione dei veicoli presenti nel parcheggio con diverse modalità di visita dell'albero (in-order, pre-order, post-order)
 * - Registrazione di nuovi veicoli, con verifica difensiva di disponibilità del posto
 * - Registrazione delle uscite dei veicoli, con aggiornamento del registro uscite
 * - Ricerca di un veicolo tramite targa
 * - Modifica delle informazioni relative a un veicolo già registrato
 * - Generazione di un file JSON di log
 * - Visualizzazione delle statistiche della sessione corrente (sia per veicoli presenti che per uscite)
 * - Salvataggio su file CSV al termine della sessione, con mescolamento casuale dell'ordine
 * - Uscita senza salvataggio
 *
 * Il modulo non accede mai direttamente alla struttura interna del tipo Veicolo, rispettando il paradigma ADT.
 * Tutti gli accessi e modifiche ai membri della struttura sono effettuati tramite le funzioni esposte nel modulo `managementVeicoli.c`.
 * La funzione `main()` è robusta e gestisce input errati con tecniche di programmazione difensiva.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco - matricola 830947
 *
 * @date Luglio 2025
 *
 * @note Compilato e testato con Code::Blocks
 *
 * @see StrutturaDati.h
 * @see managementVeicoli.h
 * @see IOfun.h
 * @see utils.h
 * @see testing.h
 */
int main()
{
    Nodo *radice = costruisciAlberoCSV("parcheggio.csv");
    RegistroUscita *registroUscite[100]; // Array statico di puntatori a uscite
    int numUscite = 0;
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
        printf("7. Effettua test (Consigliato)\n");
        printf("8. Esci senza salvare\n");
        printf("9. Modifica veicolo già presente\n");
        printf("Scelta: ");

        if (scanf("%d", &choice) != 1)
        {
            // Input non numerico → errore
            printf("Input non valido. Inserire un numero compreso tra 1 e 6.\n");
            while (getchar() != '\n')
                ; // pulizia buffer
            continue;
        }

        while (getchar() != '\n')
            ; // pulizia eventuale extra caratteri

        switch (choice)
        {
        case 1:
        {
            int visitaChoice;
            printf("Seleziona modalità di visita:\n");
            printf("1. Visita in-order\n");
            printf("2. Visita pre-order\n");
            printf("3. Visita post-order\n");
            printf("Scelta: ");

            if (scanf("%d", &visitaChoice) != 1)
            {
                printf("Input non valido. Inserire un numero tra 1 e 3.\n");
                while (getchar() != '\n')
                    ;
                break;
            }
            while (getchar() != '\n')
                ; // Pulizia buffer

            switch (visitaChoice)
            {
            case 1:
                printf("Avvio visita in-order:\n");
                visitaInOrdine(radice);
                break;
            case 2:
                printf("Avvio visita pre-order:\n");
                visitaPreOrdine(radice);
                break;
            case 3:
                printf("Avvio visita post-order:\n");
                visitaPostOrdine(radice);
                break;
            default:
                printf("Scelta non valida. Inserire un numero compreso tra 1 e 3.\n");
                break;
            }

            break;
        }
        case 2:
        {
            Veicolo agg;
            char posto[5];
            do
            {
                agg = acquisisciVeicoloDaTastiera();
                strcpy(posto, estraiPosto(&agg));
                if (postoOccupato(radice, posto))
                {
                    printf("Posto già occupato. Riprova con un altro posto.\n");
                }
            } while (postoOccupato(radice, posto));

            radice = aggiungiVeicolo(radice, agg);
            break;
        }
        case 3:
        {
            char targa[8];
            bool targaValida = false;

            while (!targaValida)
            {
                printf("Inserisci targa del veicolo in uscita (formato LLNNNLL):\n");

                if (scanf("%7s", targa) != 1)
                {
                    printf("Errore nella lettura della targa.\n");
                    while (getchar() != '\n')
                        ;
                    continue;
                }

                while (getchar() != '\n')
                    ;

                if (!isTargaValida(targa))
                {
                    printf("Formato targa non valido. Deve essere nel formato LLNNNLL (es. AB123CD).\n");
                    continue;
                }

                targaValida = true;
            }

            printf("Targa valida. Proseguo con la registrazione dell’uscita...\n");
            registroUscite[numUscite] = eliminaVeicolo(&radice, targa);
            numUscite++;
            break;
        }
        case 4:
        {
            cerc = ricercaVeicolo(radice);
            break;
        }
        case 5:
        {
            printf("Creazione statistiche per la sessione...\n");
            int numAuto, numMoto, numFurgoni;
            int totale = contaVeicoli(radice, &numAuto, &numMoto, &numFurgoni);

            printf("\nStatistiche attuali:\n");
            printf("Totale veicoli: %d\n", totale);
            printf(" - Auto: %d\n", numAuto);
            printf(" - Moto: %d\n", numMoto);
            printf(" - Furgoni: %d\n", numFurgoni);
            if (numUscite == 0)
            {
                printf("Nessuna uscita registrata nella sessione attiva.\n");
            }
            else
            {
                calcolaStatisticheUscite(registroUscite);
            }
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
            avviaTest();
            break;
        }
        case 8:
        {
            printf("Le modifiche effettuate nella sessione non verranno salvate.\nUscita...\n");
        }
        case 9:
        {
            cerc = ricercaVeicolo(radice);
            modificaVeicolo(radice, cerc);
        }
        default:
            printf("Scelta non valida. Inserire un numero tra 1 e 7.\n");
            break;
        }

    } while (choice != 6 && choice != 8);

    deallocaAlbero(radice);
    return 0;
}
