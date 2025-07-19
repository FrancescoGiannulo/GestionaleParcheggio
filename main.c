#include <stdio.h>
#include <stdlib.h>
#include "StrutturaDati.h"
#include "testing.h"

/**
 * @brief Entry point del programma gestionale parcheggio.
 *
 * Costruisce l’albero iniziale a partire da un file CSV,
 * e presenta all’utente un menù di operazioni gestionali.
 */
int main()
{
    Nodo *radice=costruisciAlberoCSV("parcheggio.csv");
    printf("Benvenuto nel programma gestionale parcheggio multipiano.\n");
    printf("Albero di gestione costruito con successo.\n");
    int choice;
    do {
        printf("\n===== Menu =====\n");
        printf("1. Visualizza veicoli presenti\n");
        printf("2. Registra nuovo veicolo\n");
        printf("3. Registra uscita veicolo\n");
        printf("4. Cerca veicolo\n");
        printf("5. Visualizza statistiche sessione\n");
        printf("6. Esci (salva le modifiche)\n");
        printf("Scelta: ");

        if (scanf("%d", &choice) != 1) {
            // Input non numerico → errore
            printf("Input non valido. Inserire un numero compreso tra 1 e 6.\n");
            while (getchar() != '\n'); // pulizia buffer
            continue;
        }

        while (getchar() != '\n'); // pulizia eventuale extra caratteri

        switch (choice) {
            case 1:
                    {
                        int visitaChoice;
                        printf("Seleziona modalità di visita:\n");
                        printf("1. Visita in-order\n");
                        printf("2. Visita pre-order\n");
                        printf("3. Visita post-order\n");
                        printf("Scelta: ");

                        if (scanf("%d", &visitaChoice) != 1) {
                            printf("Input non valido. Inserire un numero tra 1 e 3.\n");
                            while (getchar() != '\n');
                            break;
                        }
                        while (getchar() != '\n');  // Pulizia buffer

                        switch (visitaChoice) {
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
                // TODO: Registra nuovo veicolo (aggiungiVeicolo)
                break;
            case 3:
                // TODO: Registra uscita veicolo (eliminaVeicolo e salva su file)
                break;
            case 4:
                // TODO: Cerca veicolo
                break;
            case 5:
                // TODO: Visualizza statistiche sessione
                break;
            case 6:
                printf("Uscita dal programma. Salvataggio in corso...\n");
                // TODO: Salva CSV aggiornato se necessario
                break;
            default:
                printf("Scelta non valida. Inserire un numero tra 1 e 6.\n");
                break;
        }

    } while (choice != 6);

    // TODO: Dealloca l’albero prima di uscire
    return 0;
}

