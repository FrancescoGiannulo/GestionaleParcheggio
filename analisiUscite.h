#ifndef ANALISIUSCITE_H_INCLUDED
#define ANALISIUSCITE_H_INCLUDED
#include "managementVeicoli.h"

/**
 * @struct RegistroUscita
 * @brief Struttura dati che rappresenta le informazioni relative all'uscita di un veicolo dal parcheggio.
 *
 * Questa struttura contiene i dati necessari per registrare un'uscita avvenuta,
 * utile per generare ricevute, statistiche, e per esportazioni in file CSV o simili.
 * Ogni campo ' rappresentato come una stringa o un valore numerico compatibile con la stampa e il confronto.
 *
 * - `targa` rappresenta la targa del veicolo, usata come identificatore univoco.
 * - `oraIngresso` ' una stringa nel formato HH:MM che indica l'orario di entrata.
 * - `oraUscita` ' una stringa nel formato HH:MM che indica l'orario di uscita.
 * - `tariffa` rappresenta il costo totale calcolato in base alla permanenza e alla tariffa oraria.
 */
typedef struct
{
    char targa[8];
    char oraIngresso[6];
    char oraUscita[6];
    float tariffa;
} LogUscita;

/**
 * @brief Calcola statistiche sulle uscite registrate (guadagno totale, medio, massimo, minimo, moda e mediana).
 *
 * Utilizza il registro interno mantenuto in analisiUscite.c.
 */
void calcolaStatisticheUscite(void);

/**
 * @brief Memorizza l'orario di uscita di un veicolo.
 *
 * Questa funzione registra l'orario corrente come ora di uscita
 * del veicolo passato come parametro. Può essere usata per aggiornare
 * lo stato di parcheggio, generare report o salvare su file.
 *
 * @param v Puntatore al veicolo di cui memorizzare l'uscita.
 *
 * @note La funzione non controlla se il puntatore `v` sia NULL.
 *       È responsabilità del chiamante garantire un puntatore valido.
 */
void memorizzaUscita(Veicolo *v);

// L'intero tipo segue la logica 0=Auto, 1=Moto, 2=Furgone
/**
 * @brief Calcola la tariffa dovuta per la sosta di un veicolo.
 *
 * La funzione determina il costo in base alla durata della sosta registrata
 * nel `LogUscita` e al tipo di veicolo (Auto, Moto, Furgone).
 *
 * @param log Struttura `LogUscita` contenente informazioni su ingresso e uscita.
 * @param tipoVeicolo Intero che identifica il tipo di veicolo:
 *                    - 0: Auto
 *                    - 1: Moto
 *                    - 2: Furgone
 *
 * @return Tariffa calcolata come numero in virgola mobile.
 *
 * @note La funzione assume che gli orari di ingresso e uscita siano validi
 *       e che `tipoVeicolo` sia uno dei valori ammessi.
 */
float calcolaTariffa(LogUscita log, const int tipoVeicolo);

#endif // ANALISIUSCITE_H_INCLUDED
