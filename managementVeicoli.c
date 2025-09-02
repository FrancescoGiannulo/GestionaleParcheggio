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
 * @brief Implementazione delle funzionalita' per la gestione del tipo di dato astratto Veicolo.
 *
 * Questo modulo contiene l'unica implementazione autorizzata a manipolare direttamente la struttura
 * interna della struct `Veicolo`, rispettando il paradigma dell'incapsulamento imposto dall'ADT.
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
 * Questo modulo espone tutte le funzionalita' che gli altri moduli devono usare per accedere o 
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
    // Normalizzazione a monte: targa in maiuscolo (risolve case-sensitive a valle)
    for (int k = 0; v.targa[k] != '\0'; ++k) v.targa[k] = (char)toupper((unsigned char)v.targa[k]);

    // ---------- Validazione campo 2: Tipo (normalizzazione Title Case) ----------
    {
        char tipoBuf[16];
        copiaStringaDifensiva(tipoBuf, campi[1], sizeof(tipoBuf));
        formattaStringa(tipoBuf);
        if (strcmp(tipoBuf, "Auto") != 0 && strcmp(tipoBuf, "Moto") != 0 && strcmp(tipoBuf, "Furgone") != 0)
            return v;
        copiaStringaDifensiva(v.tipo, tipoBuf, sizeof(v.tipo));
    }

    // ---------- Validazione campo 3: Ora ingresso (HH:MM) ----------
    if (strlen(campi[2]) != 5 || campi[2][2] != ':')
        return v;
    int hh = atoi(campi[2]);
    int mm = atoi(campi[2] + 3);
    if (hh < 0 || hh > 23 || mm < 0 || mm > 59)
        return v;
    copiaStringaDifensiva(v.oraIngresso, campi[2], sizeof(v.oraIngresso));

    // ---------- Validazione campo 4: Posto (formato A1-E55, normalizzazione lettera maiuscola) ----------
    size_t lenPosto = strlen(campi[3]);
    if (lenPosto < 2 || lenPosto > 4)
        return v;
    char p0 = (char)toupper((unsigned char)campi[3][0]);
    if (p0 < 'A' || p0 > 'E')
        return v;
    int numPosto = atoi(campi[3] + 1);
    if (numPosto < 1 || numPosto > 55)
        return v;
    v.posto[0] = p0;
    copiaStringaDifensiva(v.posto + 1, campi[3] + 1, sizeof(v.posto) - 1);

    // ---------- Validazione campo 5: Piano ----------
    int piano = atoi(campi[4]);
    if (piano < 0 || piano > 4)
        return v;
    v.piano = piano;

    // Se siamo arrivati fin qui, la struct ' valida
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
    // Normalizzazione targa: sempre maiuscolo
    for (int i = 0; buffer[i] != '\0'; ++i) buffer[i] = (char)toupper((unsigned char)buffer[i]);
    strcpy(v.targa, buffer);

    // TIPO: Auto, Moto, Furgone
    valida = 0;
    do
    {
        printf("Inserisci il tipo di veicolo (Auto, Moto, Furgone): ");
        scanf("%9s", buffer);
        flushLine();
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
        flushLine();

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
                printf("Valori ora non validi. Ore 0'23, minuti 0'59.\n");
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
        flushLine();

        if (strlen(buffer) >= 2 && strlen(buffer) <= 4 && isalpha(buffer[0]))
        {
            int numero = atoi(buffer + 1);
            if (numero >= 1 && numero <= 55)
            {
                valida = 1;
            }
            else
            {
                printf("Numero posto fuori intervallo (1-55).\n");
            }
        }
        else
        {
            printf("Formato posto non valido. Usa formato come A12.\n");
        }
    } while (!valida);
    buffer[0] = (char)toupper((unsigned char)buffer[0]);
    strcpy(v.posto, buffer);

    // PIANO: 0'4
    valida = 0;
    do
    {
        printf("Inserisci il piano (intero da 0 a 4): ");
        if (scanf("%d", &v.piano) != 1)
        {
            flushLine();
            printf("Input non valido. Inserisci un numero intero.\n");
        }
        else if (v.piano < 0 || v.piano > 4)
        {
            printf("Valore piano fuori intervallo (0'4).\n");
        }
        else
        {
            valida = 1;
        }
    } while (!valida);
    flushLine();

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
    // Copia e normalizza targa in maiuscolo
    strncpy(v.targa, targa, sizeof(v.targa) - 1);
    v.targa[sizeof(v.targa) - 1] = '\0'; // Null-terminate forzata
    for (int i = 0; v.targa[i] != '\0'; ++i) v.targa[i] = (char)toupper((unsigned char)v.targa[i]);
    return v;
}

bool confrontaPosti(const Veicolo *v1, const Veicolo *v2)
{
    if (!v1 || !v2)
        return false;
    return str_casecmp(v1->posto, v2->posto) == 0; // confronto case-insensitive portable
}

Veicolo costruisciVeicoloDaPosto(const char *posto)
{
    Veicolo v;
    memset(&v, 0, sizeof(Veicolo));
    if (posto)
    {
        strncpy(v.posto, posto, sizeof(v.posto));
        v.posto[sizeof(v.posto) - 1] = '\0';
        if (v.posto[0] != '\0') v.posto[0] = (char)toupper((unsigned char)v.posto[0]);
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

const char* getTarga(const Veicolo* v) {
    if (v == NULL) {
        fprintf(stderr, "getTarga: Veicolo NULL passato all'accessor.\n");
        return NULL;
    }
    return v->targa;
}

const char* getEntry(const Veicolo* v){
    if(v==NULL){
        fprintf(stderr, "getEntry: Veicolo NULL passato all'accessor.\n");
        return NULL;
    }
    return v->oraIngresso;
}

const char* getTipo(const Veicolo* v){
    if(v==NULL){
        fprintf(stderr, "getTipo: Veicolo NULL passato all'accessor.\n");
        return NULL;
    }
    return v->tipo;
}

int getPiano(const Veicolo* v){
    if(v==NULL){
        fprintf(stderr, "getPiano: Veicolo NULL passato all'accessor.\n");
        return -1;
    }
    return v->piano;
}
