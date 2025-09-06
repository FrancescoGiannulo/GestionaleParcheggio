/**
 * @file analisiUscite.c
 * @brief Implementazione delle funzionalità di registrazione uscite e statistiche.
 *
 * Questo modulo gestisce un registro in memoria delle uscite dei veicoli durante la
 * sessione corrente e fornisce funzioni per:
 * - memorizzare un'uscita acquisendo in modo interattivo l'orario di uscita,
 *   calcolando la durata e la tariffa in base alla tipologia del veicolo;
 * - calcolare e stampare statistiche descrittive sulle tariffe registrate
 *   (totale, media, massimo, minimo, moda, mediana).
 *
 * Il tipo `LogUscita` e il registro interno sono privati del modulo e non vengono
 * esposti nell'header, nel rispetto dell'incapsulamento.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 *
 * @see analisiUscite.h, managementVeicoli.h, utils.h
 */
#include "managementVeicoli.h"
#include <stdio.h>
#include "analisiUscite.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "managementVeicoli.h"
#include "utils.h"

/**
 * @struct LogUscita
 * @brief Record di log per le uscite dei veicoli nella sessione corrente.
 *
 * Raccoglie le informazioni essenziali di un'uscita: targa del veicolo,
 * orari di ingresso e uscita, e la tariffa calcolata sulla base della durata
 * e della tipologia del veicolo.
 *
 * @internal Tipo privato del modulo (non esposto nell'header).
 *
 * @var LogUscita::targa
 * Buffer (7+1) con la targa del veicolo in uppercase.
 *
 * @var LogUscita::oraIngresso
 * Orario di ingresso nel formato stringa "HH:MM" (5+1).
 *
 * @var LogUscita::oraUscita
 * Orario di uscita nel formato stringa "HH:MM" (5+1).
 *
 * @var LogUscita::tariffa
 * Tariffa calcolata (in EUR) per la sosta relativa a questa uscita.
 */
typedef struct
{
    char targa[8];
    char oraIngresso[6];
    char oraUscita[6];
    float tariffa;
} LogUscita;

// Forward declaration della funzione interna
static float calcolaTariffa(LogUscita log, const int tipo);

/** @internal Registro interno delle uscite nella sessione. */
static LogUscita *registroUscite[512] = {NULL};
/** @internal Numero di uscite attualmente registrate. */
static int nUscite = 0;

/**
 * @brief Calcola e stampa le statistiche sulle tariffe delle uscite registrate.
 *
 * Scorre il registro interno delle uscite e calcola:
 * - guadagno totale, medio, massimo e minimo;
 * - moda (valore più frequente) e relativa frequenza;
 * - mediana (dopo ordinamento dei valori).
 *
 * Stampa un report riepilogativo su standard output. Se non sono presenti uscite,
 * stampa un messaggio informativo e termina.
 */
void calcolaStatisticheUscite(void)
{
    float somme = 0;
    float max = -1;
    float min = __FLT_MAX__;
    float valori[100];
    int n = 0;

    // Estrai valori validi e calcola somma, max, min
    int limite = (nUscite < 100) ? nUscite : 100;
    for (int i = 0; i < limite && registroUscite[i] != NULL; i++)
    {
        float t = registroUscite[i]->tariffa;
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

/**
 * @brief Registra l'uscita di un veicolo nel registro globale delle uscite.
 *
 * La funzione raccoglie tutte le informazioni necessarie del veicolo passato
 * (targa, tipo, ora ingresso, ora uscita) e calcola la tariffa tramite la funzione
 * `calcolaTariffa`. Mostra a video un riepilogo dettagliato dell'uscita, inclusi:
 * - Targa
 * - Tipo veicolo
 * - Orario di ingresso
 * - Orario di uscita
 * - Durata in minuti e quarti d'ora
 * - Tariffa calcolata
 *
 * La registrazione avviene allocando dinamicamente una struttura `LogUscita` e
 * inserendola nel registro globale `registroUscite`, incrementando il contatore
 * `nUscite`.
 *
 * La funzione effettua controlli difensivi su:
 * - Puntatore veicolo nullo
 * - Registro pieno (limite 512 uscite)
 * - Tipo veicolo non valido
 * - Fallimento allocazione memoria
 *
 * @param v Puntatore al veicolo che sta uscendo. Non deve essere NULL.
 */
void memorizzaUscita(Veicolo *v)
{
    if (v == NULL)
    {
        fprintf(stderr, "memorizzaUscita: veicolo nullo\n");
        return;
    }
    if (nUscite >= 512)
    {
        fprintf(stderr, "memorizzaUscita: registro pieno\n");
        return;
    }
    // Memorizza tutti i dati necessari
    LogUscita log;
    snprintf(log.targa, sizeof(log.targa), "%s", getTarga(v));
    snprintf(log.oraIngresso, sizeof(log.oraIngresso), "%s", getEntry(v));
    snprintf(log.oraUscita, sizeof(log.oraUscita), "%s", ottieniExitTime(log.oraIngresso));
    int tipo;
    if (isAuto(v))
    {
        tipo = 0;
    }
    else if (isMoto(v))
    {
        tipo = 1;
    }
    else if (isFurgone(v))
    {
        tipo = 2;
    }
    else
    {
        fprintf(stderr, "memorizzaUscita: tipo del veicolo passato non valido\n");
        return; // meglio uscire per evitare log incoerente
    }
    log.tariffa = calcolaTariffa(log, tipo);

    // Stampa riepilogo
    printf("\n--- Riepilogo Uscita Veicolo ---\n");
    printf("Targa:          %s\n", log.targa);
    const char *tipoStr;
    switch (tipo)
    {
    case 0:
        tipoStr = "Auto";
        break;
    case 1:
        tipoStr = "Moto";
        break;
    case 2:
        tipoStr = "Furgone";
        break;
    default:
        tipoStr = "Sconosciuto";
        break; // difensivo
    }
    printf("Tipo veicolo:   %s\n", tipoStr);
    printf("Ingresso:       %s\n", log.oraIngresso);
    printf("Uscita:         %s\n", log.oraUscita);
    int durata = ottieniDurata(log.oraIngresso, log.oraUscita);
    if (durata < 0)
    {
        printf("Errore: durata non calcolabile.\n");
    }
    else
    {
        int quarti = (durata + 14) / 15; // arrotonda per eccesso
        printf("Durata: %d minuti (%d quarti d'ora)\n", durata, quarti);
    }
    printf("Tariffa:        EUR%.2f\n", log.tariffa);
    printf("-------------------------------\n");

    // Alloca in heap e copia i dati per evitare dangling pointer
    LogUscita *rec = (LogUscita *)malloc(sizeof(LogUscita));
    if (rec == NULL)
    {
        fprintf(stderr, "memorizzaUscita: allocazione fallita\n");
        return;
    }
    *rec = log; // copia per valore

    registroUscite[nUscite] = rec;
    nUscite++;
    return;
}

/**
 * @brief Calcola la tariffa di uscita di un veicolo in base alla durata e al tipo.
 *
 * La funzione calcola la differenza tra l'orario di ingresso e di uscita
 * della struttura `LogUscita`, arrotonda la durata ai quarti d'ora superiori
 * e moltiplica per la tariffa specifica del tipo di veicolo:
 * - Auto: 0.50 EUR per quarto d'ora
 * - Moto: 0.25 EUR per quarto d'ora
 * - Furgone: 0.375 EUR per quarto d'ora
 *
 * In caso di tipo non valido viene stampato un messaggio di errore e restituito
 * -1.0f.
 *
 * @param log Struttura `LogUscita` contenente orari di ingresso e uscita.
 * @param tipo Intero indicante il tipo di veicolo: 0=Auto, 1=Moto, 2=Furgone.
 * @return La tariffa calcolata in EUR. Ritorna -1.0f se il tipo non è valido.
 *
 * @internal Funzione interna al modulo (static); non esposta nell'header.
 */
static float calcolaTariffa(LogUscita log, const int tipo)
{
    int durataMinuti = ottieniDurata(log.oraIngresso, log.oraUscita);
    int quartiOra = (durataMinuti + 14) / 15;
    float tariffaPerQuarto = 0.0f;
    // Mappatura coerente con memorizzaUscita(): 0=Auto, 1=Moto, 2=Furgone
    switch (tipo)
    {
    case 0: // Auto
        tariffaPerQuarto = 0.50f;
        break;
    case 1: // Moto
        tariffaPerQuarto = 0.25f;
        break;
    case 2: // Furgone
        tariffaPerQuarto = 0.375f;
        break;
    default:
        fprintf(stderr, "calcolaTariffa: tipo veicolo non valido (%d)\n", tipo);
        return -1.0f;
    }
    return quartiOra * tariffaPerQuarto;
}
