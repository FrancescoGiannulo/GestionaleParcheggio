#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "IOfun.h"
#include "managementVeicoli.h"

/**
 * @def MAX_RIGA
 * Lunghezza massima di una riga CSV (incluso il terminatore di stringa).
 */
#define MAX_RIGA 128
/**
 * @def MAX_RIGHE
 * Numero massimo di righe dati gestibili in lettura (esclude l'eventuale intestazione).
 */
#define MAX_RIGHE 1000
/**
 * @file IOfun.c
 * @brief Implementazione delle funzionalita' di I/O per il progetto Gestionale Parcheggio.
 *
 * Questo modulo contiene l'implementazione delle operazioni di input/output su file,
 * necessarie per il caricamento e il salvataggio dei dati del parcheggio multipiano.
 *
 * Le funzioni implementate gestiscono:
 * - La lettura da file CSV di righe contenenti dati veicolari (senza conoscere l'implementazione del tipo Veicolo)
 * - La scrittura sicura su file CSV, tramite utilizzo di un file temporaneo per evitare corruzione in caso di errore
 *
 * Il modulo e' progettato in modo difensivo e indipendente, e interagisce con `managementVeicoli` solo attraverso funzioni pubbliche.
 * Non effettua mai accessi diretti ai membri interni della struct Veicolo, rispettando l'astrazione dei dati.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 *
 * @see IOfun.h
 * @see managementVeicoli.h
 */
/**
 * @brief Legge tutte le righe di un file CSV in memoria.
 *
 * Questa funzione apre il file CSV specificato, legge riga per riga e le memorizza
 * in un array dinamico di stringhe. Gestisce eventuali intestazioni (header) e
 * ignora righe vuote. Alloca memoria separata per ciascuna riga.
 *
 * @param nomeFileCSV Nome del file CSV da leggere. Deve essere una stringa non nulla.
 * @param numRighe Puntatore a intero in cui verrà memorizzato il numero di righe lette.
 * @return Array dinamico di puntatori a stringhe (ogni stringa è una riga CSV),
 *         oppure NULL in caso di errore. La memoria deve essere liberata con liberaRigheCSV().
 *
 * @note La funzione limita il numero massimo di righe a MAX_RIGHE e la lunghezza massima
 *       di ciascuna riga a MAX_RIGA. Viene effettuata validazione dei parametri e gestione
 *       dei possibili errori di apertura file o allocazione memoria.
 */
char **leggiRigheCSV(const char *nomeFileCSV, int *numRighe)
{
    FILE *fp = NULL;
    char buffer[MAX_RIGA];
    char **righe = NULL;

    *numRighe = 0; // Inizializza a 0 in caso di errore

    // Validazione parametro di input
    if (nomeFileCSV == NULL)
    {
        fprintf(stderr, "Errore: nome file CSV nullo passato a leggiRigheCSV.\n");
        return NULL;
    }

    // Apertura file in modalit' lettura
    fp = fopen(nomeFileCSV, "r");
    if (!fp)
    {
        perror("Errore apertura file di gestione in leggiRigheCSV");
        return NULL;
    }

    // Allocazione array di puntatori alle righe
    righe = malloc(sizeof(char *) * MAX_RIGHE);
    if (!righe)
    {
        fprintf(stderr, "Errore di allocazione memoria per array righe in leggiRigheCSV.\n");
        fclose(fp);
        return NULL;
    }

    // Leggi potenziale intestazione o prima riga dati
    if (!fgets(buffer, sizeof(buffer), fp))
    {
        // File vuoto o errore
        fclose(fp);
        free(righe);
        return NULL;
    }
    int count = 0;
    // Rimuove newline
    buffer[strcspn(buffer, "\r\n")] = '\0';

    // Rilevazione header (case-insensitive): contiene i nomi dei campi?
    char lower[MAX_RIGA];
    size_t blen = strlen(buffer);
    for (size_t i = 0; i < blen && i < sizeof(lower) - 1; ++i)
    {
        lower[i] = (char)tolower((unsigned char)buffer[i]);
    }
    lower[blen < sizeof(lower) ? blen : sizeof(lower) - 1] = '\0';
    bool isHeader = strstr(lower, "targa") && strstr(lower, "tipo") && strstr(lower, "ora") && strstr(lower, "posto") && strstr(lower, "piano");
    if (!isHeader)
    {
        // Considera questa come prima riga dati valida se non vuota
        if (strlen(buffer) > 0)
        {
            righe[count] = malloc(strlen(buffer) + 1);
            if (!righe[count])
            {
                fprintf(stderr, "Errore di allocazione per la riga %d.\n", count);
                fclose(fp);
                // libera quanto allocato finora
                for (int k = 0; k < count; ++k)
                    free(righe[k]);
                free(righe);
                return NULL;
            }
            strcpy(righe[count], buffer);
            count++;
        }
    }

    // Lettura riga per riga fino a fine file o limite massimo
    while (fgets(buffer, sizeof(buffer), fp) && count < MAX_RIGHE)
    {
        // Rimozione newline (\n o \r\n)
        buffer[strcspn(buffer, "\r\n")] = '\0';

        // Salta righe completamente vuote
        if (strlen(buffer) == 0)
            continue;

        // Alloca spazio per la riga
        righe[count] = malloc(strlen(buffer) + 1);
        if (!righe[count])
        {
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

/**
 * @brief Scrive un array di veicoli su file CSV in modo sicuro usando un file temporaneo.
 *
 * La funzione salva tutti i veicoli presenti nell'array passato in memoria su un file CSV.
 * Per garantire integrità dei dati, viene prima scritto un file temporaneo e solo successivamente
 * il file originale viene sostituito dal file temporaneo. In caso di errore durante scrittura,
 * rimozione o rinomina, viene stampato un messaggio su stderr.
 *
 * @param nomeFile Nome del file CSV di destinazione.
 * @param array Array di puntatori a Veicolo da salvare.
 * @param n Numero di veicoli presenti nell'array.
 *
 * @note La funzione utilizza il file temporaneo "temp.csv". Il file originale viene cancellato
 *       solo se il file temporaneo è stato scritto correttamente.
 */
void scriviCSV(const char *nomeFile, Veicolo **array, int n)
{
    const char *tempFile = "temp.csv";

    FILE *fp = fopen(tempFile, "w");
    if (!fp)
    {
        fprintf(stderr, "Errore apertura file temporaneo %s per scrittura.\n", tempFile);
        return;
    }

    for (int i = 0; i < n; i++)
    {
        salvaVeicoloCSV(fp, array[i]);
    }

    fclose(fp);

    if (remove(nomeFile) != 0)
    {
        fprintf(stderr, "Errore eliminazione del vecchio file %s.\n", nomeFile);
        return;
    }

    if (rename(tempFile, nomeFile) != 0)
    {
        fprintf(stderr, "Errore rinomina file %s in %s.\n", tempFile, nomeFile);
        return;
    }
}
