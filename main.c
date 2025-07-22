#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "StrutturaDati.h"
#include "testing.h"
#include "utils.h"
#include "IOfun.h"
#include "managementVeicoli.h"

/**
 * @brief Entry point del programma gestionale parcheggio.
 *
 * Costruisce l’albero iniziale a partire da un file CSV,
 * e presenta all’utente un menù di operazioni gestionali.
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
        printf("7. Crea JSON\n");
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
            char *logName = createLogFile();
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
