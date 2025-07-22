#include <stdio.h>
#include <stdlib.h>
#include "ctype.h"
#include "string.h"
#include "IOfun.h"
#include "utils.h"
#include "StrutturaDati.h"
#include "managementVeicoli.h"

/**
 * @file managementVeicoli.c
 * @brief Implementazione delle funzionalità per la gestione del tipo di dato astratto Veicolo.
 *
 * Questo modulo contiene l’unica implementazione autorizzata a manipolare direttamente la struttura
 * interna della struct `Veicolo`, rispettando il paradigma dell’incapsulamento imposto dall’ADT.
 * 
 * Le funzioni qui definite si occupano di:
 * - Parsing da stringhe CSV verso oggetti `Veicolo`
 * - Acquisizione interattiva da tastiera con validazione rigorosa dei campi
 * - Confronti tra veicoli (per targa e per posto)
 * - Estrazione di informazioni (targa, posto, tipo)
 * - Costruzione di oggetti parziali (solo targa, solo posto)
 * - Serializzazione su file CSV
 * - Calcolo statistico sulle uscite veicolari (medie, moda, mediana, range)
 *
 * Questo modulo espone tutte le funzionalità che gli altri moduli devono usare per accedere o 
 * manipolare i dati dei veicoli. Non deve mai essere aggirato o sostituito da accessi diretti.
 * 
 * @authors
 * Francesco Giannulo - matricola 825071  
 * Filippo Colacicco  - matricola 830947
 * 
 * @date Luglio 2025
 *
 * @see managementVeicoli.h, IOfun.c, strutturaDati.c, utils.c
 */

Veicolo costruisciVeicoloDaRigaCSV(const char *rigaCSV, int *esito)
{
    Veicolo v = {0}; // Inizializza tutti i campi a 0
    *esito = 0;      // Di default fallimento

    if (rigaCSV == NULL)
        return v;

    // Copia difensiva della riga (evita modificare input originale)
    char buffer[128];
    copiaStringaDifensiva(buffer, rigaCSV, sizeof(buffer));

    // Tokenizzazione della riga CSV
    char *campi[5];
    int i = 0;
    char *token = strtok(buffer, ",");

    while (token != NULL && i < 5)
    {
        campi[i++] = token;
        token = strtok(NULL, ",");
    }

    if (i != 5)
    {
        // Errore: numero errato di campi
        return v;
    }

    // ---------- Validazione campo 1: Targa ----------
    if (strlen(campi[0]) != 7)
        return v;
    copiaStringaDifensiva(v.targa, campi[0], sizeof(v.targa));

    // ---------- Validazione campo 2: Tipo ----------
    if (strcmp(campi[1], "Auto") != 0 &&
        strcmp(campi[1], "Moto") != 0 &&
        strcmp(campi[1], "Furgone") != 0)
        return v;
    copiaStringaDifensiva(v.tipo, campi[1], sizeof(v.tipo));

    // ---------- Validazione campo 3: Ora ingresso (HH:MM) ----------
    if (strlen(campi[2]) != 5 || campi[2][2] != ':')
        return v;
    int hh = atoi(campi[2]);
    int mm = atoi(campi[2] + 3);
    if (hh < 0 || hh > 23 || mm < 0 || mm > 59)
        return v;
    copiaStringaDifensiva(v.oraIngresso, campi[2], sizeof(v.oraIngresso));

    // ---------- Validazione campo 4: Posto (formato A1�E55) ----------
    size_t lenPosto = strlen(campi[3]);
    if (lenPosto < 2 || lenPosto > 4)
        return v;
    if (campi[3][0] < 'A' || campi[3][0] > 'E')
        return v;
    int numPosto = atoi(campi[3] + 1);
    if (numPosto < 1 || numPosto > 55)
        return v;
    copiaStringaDifensiva(v.posto, campi[3], sizeof(v.posto));

    // ---------- Validazione campo 5: Piano ----------
    int piano = atoi(campi[4]);
    if (piano < 0 || piano > 4)
        return v;
    v.piano = piano;

    // Se siamo arrivati fin qui, la struct � valida
    *esito = 1;
    return v;
}

int confrontaVeicoliPerTarga(const Veicolo *v1, const Veicolo *v2)
{
    if (!v1 || !v2)
        return 0; // fallback difensivo
    return strcmp(v1->targa, v2->targa);
}

Veicolo acquisisciVeicoloDaTastiera(void)
{
    Veicolo v;
    char buffer[32];

    // TARGA: LLNNNLL
    int valida = 0;
    do
    {
        printf("Inserisci la targa (formato LLNNNLL, es. AB123CD): ");
        scanf("%7s", buffer);
        while (getchar() != '\n')
            ;

        if (strlen(buffer) == 7 &&
            isalpha(buffer[0]) && isalpha(buffer[1]) &&
            isdigit(buffer[2]) && isdigit(buffer[3]) && isdigit(buffer[4]) &&
            isalpha(buffer[5]) && isalpha(buffer[6]))
        {
            valida = 1;
        }
        else
        {
            printf("Formato targa non valido. Riprova.\n");
        }
    } while (!valida);
    strcpy(v.targa, buffer);

    // TIPO: Auto, Moto, Furgone
    valida = 0;
    do
    {
        printf("Inserisci il tipo di veicolo (Auto, Moto, Furgone): ");
        scanf("%9s", buffer);
        while (getchar() != '\n')
            ;
        formattaStringa(buffer);
        if (strcmp(buffer, "Auto") == 0 || strcmp(buffer, "Moto") == 0 || strcmp(buffer, "Furgone") == 0)
        {
            valida = 1;
        }
        else
        {
            printf("Tipo non valido. Ammessi: Auto, Moto, Furgone.\n");
        }
    } while (!valida);
    strcpy(v.tipo, buffer);

    // ORA INGRESSO: HH:MM
    valida = 0;
    do
    {
        printf("Inserisci l'orario di ingresso (formato HH:MM): ");
        scanf("%5s", buffer);
        while (getchar() != '\n')
            ;

        if (strlen(buffer) == 5 && buffer[2] == ':')
        {
            char hh[3], mm[3];
            strncpy(hh, buffer, 2);
            hh[2] = '\0';
            strncpy(mm, buffer + 3, 2);
            mm[2] = '\0';

            int h = atoi(hh);
            int m = atoi(mm);

            if (h >= 0 && h <= 23 && m >= 0 && m <= 59)
            {
                valida = 1;
            }
            else
            {
                printf("Valori ora non validi. Ore 0�23, minuti 0�59.\n");
            }
        }
        else
        {
            printf("Formato ora non corretto. Riprova.\n");
        }
    } while (!valida);
    strcpy(v.oraIngresso, buffer);

    // POSTO: es. A12 (lettera + 1-55)
    valida = 0;
    do
    {
        printf("Inserisci il numero del posto (es. A12): ");
        scanf("%4s", buffer);
        while (getchar() != '\n')
            ;

        if (strlen(buffer) >= 2 && strlen(buffer) <= 4 && isalpha(buffer[0]))
        {
            int numero = atoi(buffer + 1);
            if (numero >= 1 && numero <= 55)
            {
                valida = 1;
            }
            else
            {
                printf("Numero posto fuori intervallo (1–55).\n");
            }
        }
        else
        {
            printf("Formato posto non valido. Usa formato come A12.\n");
        }
    } while (!valida);
    strcpy(v.posto, buffer);

    // PIANO: 0�4
    valida = 0;
    do
    {
        printf("Inserisci il piano (intero da 0 a 4): ");
        if (scanf("%d", &v.piano) != 1)
        {
            while (getchar() != '\n')
                ;
            printf("Input non valido. Inserisci un numero intero.\n");
        }
        else if (v.piano < 0 || v.piano > 4)
        {
            printf("Valore piano fuori intervallo (0�4).\n");
        }
        else
        {
            valida = 1;
        }
    } while (!valida);
    while (getchar() != '\n')
        ;

    return v;
}

void stampaVeicolo(Veicolo *v)
{
    printf("Targa:           %s\n", v->targa);
    printf("Tipo:            %s\n", v->tipo);
    printf("Ora ingresso:    %s\n", v->oraIngresso);
    printf("Posto assegnato: %s\n", v->posto);
    printf("Piano:           %d\n", v->piano);
}

Veicolo costruisciVeicoloDaTarga(const char *targa)
{
    Veicolo v;
    memset(&v, 0, sizeof(Veicolo)); // Azzeramento completo per sicurezza
    strncpy(v.targa, targa, sizeof(v.targa) - 1);
    v.targa[sizeof(v.targa) - 1] = '\0'; // Null-terminate forzata
    return v;
}

RegistroUscita *registraUscita(Veicolo v)
{
    RegistroUscita *registro = malloc(sizeof(RegistroUscita));
    if (registro == NULL)
    {
        fprintf(stderr, "Errore di allocazione memoria per RegistroUscita.\n");
        return NULL;
    }

    strncpy(registro->targa, v.targa, sizeof(registro->targa));
    registro->targa[sizeof(registro->targa) - 1] = '\0';

    strncpy(registro->oraIngresso, v.oraIngresso, sizeof(registro->oraIngresso));
    registro->oraIngresso[sizeof(registro->oraIngresso) - 1] = '\0';

    // I campi oraUscita e tariffa verranno completati successivamente
    char input[6];
    bool orarioValido = false;

    while (!orarioValido)
    {
        printf("Inserisci orario di uscita (formato HH:MM): ");
        if (scanf("%5s", input) != 1)
        {
            printf("Errore lettura input. Riprova.\n");
            while (getchar() != '\n')
                ;
            continue;
        }
        while (getchar() != '\n')
            ;

        if (strlen(input) != 5 || input[2] != ':' ||
            !isdigit(input[0]) || !isdigit(input[1]) ||
            !isdigit(input[3]) || !isdigit(input[4]))
        {
            printf("Formato non valido. Usa HH:MM.\n");
            continue;
        }

        int hh = (input[0] - '0') * 10 + (input[1] - '0');
        int mm = (input[3] - '0') * 10 + (input[4] - '0');

        if (hh < 0 || hh > 23 || mm < 0 || mm > 59)
        {
            printf("Orario non valido. Ore [0-23], minuti [0-59].\n");
            continue;
        }

        orarioValido = true;
        strncpy(registro->oraUscita, input, sizeof(registro->oraUscita));
        registro->oraUscita[sizeof(registro->oraUscita) - 1] = '\0';
    }
    // Calcolo durata del parcheggio in minuti
    int h_in, m_in, h_out, m_out;
    sscanf(v.oraIngresso, "%2d:%2d", &h_in, &m_in);
    sscanf(registro->oraUscita, "%2d:%2d", &h_out, &m_out);

    int minutiIngresso = h_in * 60 + m_in;
    int minutiUscita = h_out * 60 + m_out;
    int durataMinuti = minutiUscita - minutiIngresso;

    while (durataMinuti < 0)
    {
        printf("Errore: orario di uscita precedente all'ingresso.\n");
        printf("Reinserisci orario di uscita (formato HH:MM): ");
        if (scanf("%5s", input) != 1)
        {
            printf("Errore lettura input. Riprova.\n");
            while (getchar() != '\n')
                ;
            continue;
        }
        while (getchar() != '\n')
            ;

        if (strlen(input) != 5 || input[2] != ':' ||
            !isdigit(input[0]) || !isdigit(input[1]) ||
            !isdigit(input[3]) || !isdigit(input[4]))
        {
            printf("Formato non valido. Usa HH:MM.\n");
            continue;
        }

        int hh = (input[0] - '0') * 10 + (input[1] - '0');
        int mm = (input[3] - '0') * 10 + (input[4] - '0');

        if (hh < 0 || hh > 23 || mm < 0 || mm > 59)
        {
            printf("Orario non valido. Ore [0-23], minuti [0-59].\n");
            continue;
        }

        strncpy(registro->oraUscita, input, sizeof(registro->oraUscita));
        registro->oraUscita[sizeof(registro->oraUscita) - 1] = '\0';

        sscanf(registro->oraUscita, "%2d:%2d", &h_out, &m_out);
        minutiUscita = h_out * 60 + m_out;
        durataMinuti = minutiUscita - minutiIngresso;
    }

    int quartiOra = (durataMinuti + 14) / 15;

    float tariffaPerQuarto = 0.0f;

    if (strcmp(v.tipo, "Auto") == 0)
        tariffaPerQuarto = 0.375f;
    else if (strcmp(v.tipo, "Moto") == 0)
        tariffaPerQuarto = 0.25f;
    else if (strcmp(v.tipo, "Furgone") == 0)
        tariffaPerQuarto = 0.50f;
    else
    {
        printf("Tipo veicolo sconosciuto. Tariffa base applicata: 0.375 € per 15min.\n");
        tariffaPerQuarto = 0.375f;
    }

    registro->tariffa = quartiOra * tariffaPerQuarto;

    // Stampa riepilogo
    printf("\n--- Riepilogo Uscita Veicolo ---\n");
    printf("Targa:          %s\n", registro->targa);
    printf("Tipo veicolo:   %s\n", v.tipo);
    printf("Ingresso:       %s\n", registro->oraIngresso);
    printf("Uscita:         %s\n", registro->oraUscita);
    printf("Durata:         %d minuti (%d quarti d’ora)\n", durataMinuti, quartiOra);
    printf("Tariffa:        €%.2f\n", registro->tariffa);
    printf("-------------------------------\n");

    return registro;
}

bool confrontaPosti(const Veicolo *v1, const Veicolo *v2)
{
    if (!v1 || !v2)
        return false;
    return strcasecmp(v1->posto, v2->posto) == 0; // confronto case-insensitive
}

Veicolo costruisciVeicoloDaPosto(const char *posto)
{
    Veicolo v;
    memset(&v, 0, sizeof(Veicolo));
    if (posto)
    {
        strncpy(v.posto, posto, sizeof(v.posto));
        v.posto[sizeof(v.posto) - 1] = '\0';
    }
    return v;
}

void salvaVeicoloCSV(FILE *fp, const Veicolo *v)
{
    if (!fp || !v)
        return;
    fprintf(fp, "%s,%s,%s,%s,%d\n",
            v->targa,
            v->tipo,
            v->oraIngresso,
            v->posto,
            v->piano);
}

const char *estraiPosto(const Veicolo *v)
{
    if (!v)
        return NULL;
    return v->posto;
}

bool isAuto(const Veicolo *v)
{
    if (!v)
        return false;
    return strcmp(v->tipo, "Auto") == 0;
}

bool isMoto(const Veicolo *v)
{
    if (!v)
        return false;
    return strcmp(v->tipo, "Moto") == 0;
}

bool isFurgone(const Veicolo *v)
{
    if (!v)
        return false;
    return strcmp(v->tipo, "Furgone") == 0;
}

void calcolaStatisticheUscite(RegistroUscita *registro[])
{
    float somme = 0;
    float max = -1;
    float min = __FLT_MAX__;
    float valori[100];
    int n = 0;

    // Estrai valori validi e calcola somma, max, min
    for (int i = 0; i < 100 && registro[i] != NULL; i++)
    {
        float t = registro[i]->tariffa;
        valori[n] = t;
        somme += t;
        if (t > max)
            max = t;
        if (t < min)
            min = t;
        n++;
    }

    if (n == 0)
    {
        printf("Nessuna uscita registrata.\n");
        return;
    }

    // Calcolo moda
    int modaIndice = 0, modaFrequenza = 0;
    for (int i = 0; i < n; i++)
    {
        int conta = 1;
        for (int j = i + 1; j < n; j++)
        {
            if (valori[i] == valori[j])
                conta++;
        }
        if (conta > modaFrequenza)
        {
            modaFrequenza = conta;
            modaIndice = i;
        }
    }

    // Calcolo mediana
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (valori[i] > valori[j])
            {
                float tmp = valori[i];
                valori[i] = valori[j];
                valori[j] = tmp;
            }
        }
    }

    float mediana;
    if (n % 2 == 1)
    {
        mediana = valori[n / 2];
    }
    else
    {
        mediana = (valori[n / 2 - 1] + valori[n / 2]) / 2.0f;
    }

    // Output
    printf("\nStatistiche Uscite:\n");
    printf("Numero uscite: %d\n", n);
    printf("Guadagno totale: %.2f\n", somme);
    printf("Guadagno medio: %.2f\n", somme / n);
    printf("Guadagno massimo: %.2f\n", max);
    printf("Guadagno minimo: %.2f\n", min);
    printf("Mediana tariffe: %.2f\n", mediana);
    printf("Moda tariffe: %.2f (frequenza %d)\n", valori[modaIndice], modaFrequenza);
}