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
 * @brief Implementazione dell'ADT `Veicolo` e delle relative operazioni.
 *
 * Implementa l'unica rappresentazione autorizzata della struct `Veicolo` e fornisce
 * le API per manipolarla nel rispetto del paradigma ADT. In particolare:
 * - costruttori e distruttori (oggetti vuoti, da targa, da posto);
 * - setter con normalizzazioni (targa uppercase, tipo TitleCase, posto con lettera uppercase);
 * - accessor sicuri (getTarga, getTipo, getEntry, estraiPosto, getPiano);
 * - predicati e confronti (isAuto/isMoto/isFurgone, confrontaVeicoliPerTarga, confrontaPosti);
 * - serializzazione su CSV (`salvaVeicoloCSV`).
 *
 * Parsing CSV e acquisizione interattiva sono demandati al modulo di dominio (`dominioVeicoli.c`).
 * Statistiche e logiche di uscita sono nel modulo `analisiUscite.c`.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 *
 * @see managementVeicoli.h, dominioVeicoli.c, StrutturaDati.c, IOfun.c, utils.c
 */

/* Funzione spostata in dominioVeicoli.c: costruisciVeicoloDaRigaCSV() */

/**
 * @struct Veicolo
 * @brief Rappresentazione interna dell'ADT veicolo (privata al modulo).
 *
 * Struttura opaca all'esterno: i moduli client devono usare le API pubbliche.
 *
 * @var Veicolo::targa
 * Targa normalizzata in uppercase (buffer 7+1, terminata da '\0').
 * @var Veicolo::tipo
 * Tipo del veicolo in TitleCase: "Auto", "Moto" o "Furgone" (buffer 10).
 * @var Veicolo::oraIngresso
 * Orario di ingresso nel formato "HH:MM" (buffer 5+1).
 * @var Veicolo::posto
 * Posto assegnato: lettera A–E (uppercase) + numero [1..55] (buffer 4+1).
 * @var Veicolo::piano
 * Piano del parcheggio [0..4].
 */
struct Veicolo {
    char targa[8];
    char tipo[10];
    char oraIngresso[6];
    char posto[5];
    int  piano;
};

/**
 * @brief Confronta due veicoli in base alla loro targa.
 *
 * La funzione effettua un confronto lessicografico tra le targhe
 * dei due veicoli. Restituisce:
 * - un valore < 0 se v1 < v2
 * - 0 se le targhe sono uguali o se uno dei veicoli è NULL
 * - un valore > 0 se v1 > v2
 *
 * @param v1 Puntatore al primo veicolo.
 * @param v2 Puntatore al secondo veicolo.
 * @return int Valore della comparazione della targa.
 */
int confrontaVeicoliPerTarga(const Veicolo *v1, const Veicolo *v2)
{
    if (!v1 || !v2)
        return 0; // fallback difensivo
    return strcmp(v1->targa, v2->targa);
}

/* Funzione di dominio spostata in dominioVeicoli.c: acquisisciVeicoloDaTastiera() */

Veicolo* veicoloVuoto(void)
{
    Veicolo* v = (Veicolo*)malloc(sizeof(Veicolo));
    if (!v) return NULL;
    memset(v, 0, sizeof(Veicolo));
    return v;
}

void liberaVeicolo(Veicolo* v)
{
    if (v) free(v);
}

void setTarga(Veicolo *v, const char *targa)
{
    if (!v || !targa)
        return;
    strncpy(v->targa, targa, sizeof(v->targa) - 1);
    v->targa[sizeof(v->targa) - 1] = '\0';
    for (int i = 0; v->targa[i] != '\0'; ++i)
        v->targa[i] = (char)toupper((unsigned char)v->targa[i]);
}

void setTipo(Veicolo *v, const char *tipo)
{
    if (!v || !tipo)
        return;
    char buf[16];
    strncpy(buf, tipo, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    formattaStringa(buf);
    strncpy(v->tipo, buf, sizeof(v->tipo) - 1);
    v->tipo[sizeof(v->tipo) - 1] = '\0';
}

void setEntry(Veicolo *v, const char *hhmm)
{
    if (!v || !hhmm)
        return;
    strncpy(v->oraIngresso, hhmm, sizeof(v->oraIngresso) - 1);
    v->oraIngresso[sizeof(v->oraIngresso) - 1] = '\0';
}

void setPosto(Veicolo *v, const char *posto)
{
    if (!v || !posto)
        return;
    strncpy(v->posto, posto, sizeof(v->posto) - 1);
    v->posto[sizeof(v->posto) - 1] = '\0';
    if (v->posto[0] != '\0')
        v->posto[0] = (char)toupper((unsigned char)v->posto[0]);
}

void setPiano(Veicolo *v, int piano)
{
    if (!v)
        return;
    v->piano = piano;
}

/**
 * @brief Stampa su standard output i dettagli di un veicolo.
 *
 * La funzione visualizza tutti i campi di una struttura Veicolo:
 * - Targa
 * - Tipo (Auto, Moto, Furgone)
 * - Ora di ingresso
 * - Posto assegnato
 * - Piano
 *
 * I dati vengono stampati in formato leggibile, con etichette
 * per ciascun campo.
 *
 * @param v Puntatore al Veicolo da stampare. Deve essere non NULL.
 */
void stampaVeicolo(Veicolo *v)
{
    if (!v) return;
    printf("Targa:           %s\n", v->targa);
    printf("Tipo:            %s\n", v->tipo);
    printf("Ora ingresso:    %s\n", v->oraIngresso);
    printf("Posto assegnato: %s\n", v->posto);
    printf("Piano:           %d\n", v->piano);
}

/**
 * @brief Costruisce un veicolo con solo la targa nota.
 *
 * Questa funzione inizializza una struttura Veicolo azzerando tutti i campi,
 * copia la targa fornita e la normalizza in maiuscolo. Gli altri campi
 * restano vuoti o a zero.
 *
 * @param targa Puntatore a una stringa contenente la targa del veicolo.
 * @return Veicolo La struttura Veicolo con la targa impostata e tutti gli altri
 *                 campi azzerati.
 */
Veicolo* costruisciVeicoloDaTarga(const char *targa)
{
    Veicolo* v = veicoloVuoto();
    if (!v) return NULL;
    if (targa) {
        strncpy(v->targa, targa, sizeof(v->targa) - 1);
        v->targa[sizeof(v->targa) - 1] = '\0';
        for (int i = 0; v->targa[i] != '\0'; ++i)
            v->targa[i] = (char)toupper((unsigned char)v->targa[i]);
    }
    return v;
}

/**
 * @brief Confronta due veicoli in base al posto assegnato.
 *
 * Effettua un confronto case-insensitive dei posti dei due veicoli.
 * Restituisce true se i posti coincidono, false altrimenti.
 *
 * @param v1 Puntatore al primo veicolo.
 * @param v2 Puntatore al secondo veicolo.
 * @return true se i posti sono equivalenti (ignorando maiuscole/minuscole), false altrimenti.
 */
bool confrontaPosti(const Veicolo *v1, const Veicolo *v2)
{
    if (!v1 || !v2)
        return false;
    return str_casecmp(v1->posto, v2->posto) == 0; // confronto case-insensitive portable
}

/**
 * @brief Costruisce un veicolo "fittizio" con solo il posto valorizzato.
 *
 * Questa funzione è utile per confronti basati esclusivamente sul posto,
 * senza la necessità di popolare gli altri campi del veicolo.
 * La lettera del posto viene normalizzata in maiuscolo.
 *
 * @param posto Stringa rappresentante il posto (es. "A12").
 * @return Veicolo con il campo posto impostato e gli altri campi azzerati.
 */
Veicolo* costruisciVeicoloDaPosto(const char *posto)
{
    Veicolo* v = veicoloVuoto();
    if (!v) return NULL;
    if (posto) {
        strncpy(v->posto, posto, sizeof(v->posto));
        v->posto[sizeof(v->posto) - 1] = '\0';
        if (v->posto[0] != '\0')
            v->posto[0] = (char)toupper((unsigned char)v->posto[0]);
    }
    return v;
}

/**
 * @brief Scrive i dati di un veicolo su un file CSV.
 *
 * La funzione stampa i campi del veicolo nel formato CSV:
 * Targa,Tipo,OraIngresso,Posto,Piano. Non aggiunge controlli sui valori
 * dei campi, quindi si assume che la struttura Veicolo sia già valida.
 *
 * @param fp Puntatore al FILE aperto in scrittura.
 * @param v Puntatore al veicolo da salvare.
 */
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

/**
 * @brief Restituisce il posto assegnato a un veicolo.
 *
 * Questa funzione fornisce un accesso sicuro al campo 'posto' della
 * struttura Veicolo. Se il puntatore passato è NULL, restituisce NULL.
 *
 * @param v Puntatore al veicolo da cui estrarre il posto.
 * @return Puntatore a stringa contenente il posto, oppure NULL se v è NULL.
 */
const char *estraiPosto(const Veicolo *v)
{
    if (!v)
        return NULL;
    return v->posto;
}

/**
 * @brief Verifica se un veicolo è di tipo "Auto".
 *
 * Controlla il campo 'tipo' della struttura Veicolo e restituisce true
 * se corrisponde esattamente alla stringa "Auto". La funzione gestisce
 * in modo sicuro anche puntatori NULL.
 *
 * @param v Puntatore al veicolo da verificare.
 * @return true se il veicolo è un'Auto, false altrimenti o se v è NULL.
 */
bool isAuto(const Veicolo *v)
{
    if (!v)
        return false;
    return strcmp(v->tipo, "Auto") == 0;
}

/**
 * @brief Verifica se un veicolo è di tipo "Moto".
 *
 * Controlla il campo 'tipo' della struttura Veicolo e restituisce true
 * se corrisponde esattamente alla stringa "Moto". La funzione gestisce
 * in modo sicuro anche puntatori NULL.
 *
 * @param v Puntatore al veicolo da verificare.
 * @return true se il veicolo è una Moto, false altrimenti o se v è NULL.
 */
bool isMoto(const Veicolo *v)
{
    if (!v)
        return false;
    return strcmp(v->tipo, "Moto") == 0;
}

/**
 * @brief Verifica se un veicolo è di tipo "Furgone".
 *
 * Controlla il campo 'tipo' della struttura Veicolo e restituisce true
 * se corrisponde esattamente alla stringa "Furgone". La funzione gestisce
 * in modo sicuro anche puntatori NULL.
 *
 * @param v Puntatore al veicolo da verificare.
 * @return true se il veicolo è un Furgone, false altrimenti o se v è NULL.
 */
bool isFurgone(const Veicolo *v)
{
    if (!v)
        return false;
    return strcmp(v->tipo, "Furgone") == 0;
}

/**
 * @brief Restituisce la targa di un veicolo.
 *
 * Funzione di accesso sicura al campo 'targa' della struttura Veicolo.
 * Se il puntatore passato è NULL, stampa un messaggio di errore e restituisce NULL.
 *
 * @param v Puntatore al veicolo da cui ottenere la targa.
 * @return Puntatore alla stringa della targa, oppure NULL se v è NULL.
 */
const char *getTarga(const Veicolo *v)
{
    if (v == NULL)
    {
        fprintf(stderr, "getTarga: Veicolo NULL passato all'accessor.\n");
        return NULL;
    }
    return v->targa;
}

/**
 * @brief Restituisce l'orario di ingresso di un veicolo.
 *
 * Funzione di accesso sicura al campo 'oraIngresso' della struttura Veicolo.
 * Se il puntatore passato è NULL, stampa un messaggio di errore e restituisce NULL.
 *
 * @param v Puntatore al veicolo da cui ottenere l'orario di ingresso.
 * @return Puntatore alla stringa contenente l'orario (HH:MM), oppure NULL se v è NULL.
 */
const char *getEntry(const Veicolo *v)
{
    if (v == NULL)
    {
        fprintf(stderr, "getEntry: Veicolo NULL passato all'accessor.\n");
        return NULL;
    }
    return v->oraIngresso;
}

/**
 * @brief Restituisce il tipo di veicolo.
 *
 * Funzione di accesso sicura al campo 'tipo' della struttura Veicolo.
 * Se il puntatore passato è NULL, stampa un messaggio di errore e restituisce NULL.
 *
 * @param v Puntatore al veicolo da cui ottenere il tipo.
 * @return Puntatore alla stringa contenente il tipo (es. "Auto", "Moto", "Furgone"), oppure NULL se v è NULL.
 */
const char *getTipo(const Veicolo *v)
{
    if (v == NULL)
    {
        fprintf(stderr, "getTipo: Veicolo NULL passato all'accessor.\n");
        return NULL;
    }
    return v->tipo;
}

/**
 * @brief Restituisce il piano del veicolo.
 *
 * Funzione di accesso sicura al campo 'piano' della struttura Veicolo.
 * Se il puntatore passato è NULL, stampa un messaggio di errore e restituisce -1.
 *
 * @param v Puntatore al veicolo da cui ottenere il piano.
 * @return Intero corrispondente al piano del veicolo, oppure -1 se v è NULL.
 */
int getPiano(const Veicolo *v)
{
    if (v == NULL)
    {
        fprintf(stderr, "getPiano: Veicolo NULL passato all'accessor.\n");
        return -1;
    }
    return v->piano;
}
