#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "IOfun.h"
#include "managementVeicoli.h"

#define MAX_RIGA   128      // Lunghezza massima di una riga CSV (incluso '\0')
#define MAX_RIGHE  1000     // Numero massimo di righe gestibili (escludendo intestazione)
/**
 * @file IOfun.c
 * @brief Implementazione delle funzionalità di I/O per il progetto Gestionale Parcheggio.
 *
 * Questo modulo contiene l'implementazione delle operazioni di input/output su file,
 * necessarie per il caricamento e il salvataggio dei dati del parcheggio multipiano.
 *
 * Le funzioni implementate gestiscono:
 * - La lettura da file CSV di righe contenenti dati veicolari (senza conoscere l’implementazione del tipo Veicolo)
 * - La scrittura sicura su file CSV, tramite utilizzo di un file temporaneo per evitare corruzione in caso di errore
 *
 * Il modulo è progettato in modo difensivo e indipendente, e interagisce con `managementVeicoli` solo attraverso funzioni pubbliche.
 * Non effettua mai accessi diretti ai membri interni della struct Veicolo, rispettando l'astrazione dei dati.
 *
 * @author 
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco - matricola 830947
 *
 * @date Luglio 2025
 *
 * @see IOfun.h
 * @see managementVeicoli.h
 */

char** leggiRigheCSV(const char* nomeFileCSV, int* numRighe) {
    FILE* fp = NULL;
    char buffer[MAX_RIGA];
    char** righe = NULL;

    *numRighe = 0; // Inizializza a 0 in caso di errore

    // Validazione parametro di input
    if (nomeFileCSV == NULL) {
        fprintf(stderr, "Errore: nome file CSV nullo passato a leggiRigheCSV.\n");
        return NULL;
    }

    // Apertura file in modalit� lettura
    fp = fopen(nomeFileCSV, "r");
    if (!fp) {
        perror("Errore apertura file di gestione in leggiRigheCSV");
        return NULL;
    }

    // Allocazione array di puntatori alle righe
    righe = malloc(sizeof(char*) * MAX_RIGHE);
    if (!righe) {
        fprintf(stderr, "Errore di allocazione memoria per array righe in leggiRigheCSV.\n");
        fclose(fp);
        return NULL;
    }

    // Salta l�intestazione
    if (!fgets(buffer, sizeof(buffer), fp)) {
        // File vuoto o errore
        fclose(fp);
        free(righe);
        return NULL;
    }

    int count = 0;

    // Lettura riga per riga fino a fine file o limite massimo
    while (fgets(buffer, sizeof(buffer), fp) && count < MAX_RIGHE) {
        // Rimozione newline (\n o \r\n)
        buffer[strcspn(buffer, "\r\n")] = '\0';

        // Salta righe completamente vuote
        if (strlen(buffer) == 0) continue;

        // Alloca spazio per la riga
        righe[count] = malloc(strlen(buffer) + 1);
        if (!righe[count]) {
            fprintf(stderr, "Errore di allocazione per la riga %d.\n", count);
            break;
        }

        // Copia contenuto in memoria
        strcpy(righe[count], buffer);
        count++;
    }

    fclose(fp);

    *numRighe = count;
    return righe;
}

void scriviCSV(const char* nomeFile, Veicolo** array, int n) {
    const char* tempFile = "temp.csv";

    FILE* fp = fopen(tempFile, "w");
    if (!fp) {
        fprintf(stderr, "Errore apertura file temporaneo %s per scrittura.\n", tempFile);
        return;
    }

    for (int i = 0; i < n; i++) {
        salvaVeicoloCSV(fp, array[i]);
    }

    fclose(fp);

    if (remove(nomeFile) != 0) {
        fprintf(stderr, "Errore eliminazione del vecchio file %s.\n", nomeFile);
        return;
    }

    if (rename(tempFile, nomeFile) != 0) {
        fprintf(stderr, "Errore rinomina file %s in %s.\n", tempFile, nomeFile);
        return;
    }
}

