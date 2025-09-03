#include "managementVeicoli.h"
#include <stdio.h>
#include "analisiUscite.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "managementVeicoli.h"
#include "utils.h"

static LogUscita *registroUscite[512] = {NULL};
static int nUscite = 0;

/**
 * @brief Calcola e stampa statistiche sulle uscite dei veicoli.
 *
 * La funzione elabora le uscite registrate nel registro globale `registroUscite`
 * fino a un massimo di 100 elementi. Vengono calcolati e visualizzati:
 * - Numero totale di uscite considerate
 * - Guadagno totale
 * - Guadagno medio
 * - Guadagno massimo
 * - Guadagno minimo
 * - Mediana delle tariffe
 * - Moda delle tariffe (valore più frequente)
 *
 * La funzione gestisce il caso in cui non siano presenti uscite.
 *
 * @note Si assume che `registroUscite` sia un array di puntatori a strutture
 *       contenenti il campo `tariffa` di tipo float e che `nUscite` indichi
 *       il numero di elementi registrati.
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
 */
float calcolaTariffa(LogUscita log, const int tipo)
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
