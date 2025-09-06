/**
 * @file dominioVeicoli.c
 * @brief Funzioni di dominio/UI per l'acquisizione, la ricerca e la modifica dei veicoli.
 *
 * Questo modulo contiene la logica di alto livello legata al dominio applicativo,
 * ovvero le operazioni interattive su `Veicolo` che coinvolgono input da tastiera,
 * validazioni e navigazione della struttura dati (BST) senza mai accedere ai campi
 * interni dell'ADT `Veicolo` o dell'ADT `Nodo`.
 *
 * Funzionalità principali:
 * - Ricerca interattiva per targa con stampa del risultato;
 * - Modifica interattiva dei campi del veicolo (tipo, ora, posto, piano) con controlli e conferme;
 * - Parsing rigoroso da riga CSV in `Veicolo` con normalizzazioni;
 * - Acquisizione guidata da tastiera di un nuovo `Veicolo` con validazioni difensive.
 *
 * Tutti gli accessi ai dati dei veicoli passano dalle API pubbliche di `managementVeicoli.h`.
 * La navigazione dell'albero avviene esclusivamente tramite accessor di `StrutturaDati.h`.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 *
 * @see dominioVeicoli.h, managementVeicoli.h, StrutturaDati.h, utils.h
 */
#include "dominioVeicoli.h"
#include "StrutturaDati.h"
#include "managementVeicoli.h"
#include "utils.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

/**
 * @brief Ricerca interattiva di un veicolo tramite targa nel BST.
 *
 * Acquisisce da tastiera una targa, la normalizza in maiuscolo e naviga il BST
 * confrontando per targa (tramite `confrontaVeicoliPerTarga`). Se trova un match,
 * stampa i dettagli del veicolo e restituisce il puntatore al nodo contenente il veicolo.
 *
 * @param[in] radice Radice dell'albero BST dei veicoli (può essere NULL).
 * @return Puntatore al nodo che contiene il veicolo, oppure NULL se non trovato.
 *
 * @note Navigazione tramite accessor (`getSinistra`, `getDestra`, `getVeicolo`) per rispettare l'ADT.
 * @note Complessità attesa O(log n) su albero bilanciato, O(n) nel peggiore.
 */
Nodo *ricercaVeicolo(Nodo *radice)
{
    char targa[8];
    printf("Inserisci la targa da cercare: ");
    scanf("%7s", targa);
    flushLine();
    // Normalizzazione input: converti a maiuscolo per confronto case-insensitive a monte
    for (int i = 0; targa[i] != '\0'; ++i)
        targa[i] = (char)toupper((unsigned char)targa[i]);
    Nodo *corrente = radice;
    Veicolo *temp = costruisciVeicoloDaTarga(targa);
    while (corrente != NULL)
    {
        int cmp = confrontaVeicoliPerTarga(temp, getVeicolo(corrente));
        if (cmp == 0)
        {
            printf("Veicolo trovato:\n");
            stampaVeicolo(getVeicolo(corrente));
            if (temp) liberaVeicolo(temp);
            return corrente;
        }
        else if (cmp < 0)
        {
            corrente = getSinistra(corrente);
        }
        else
        {
            corrente = getDestra(corrente);
        }
    }

    printf("Nessun veicolo trovato con la targa \"%s\".\n", targa);
    if (temp) liberaVeicolo(temp);
    return NULL;
}

/**
 * @brief Modifica interattiva dei campi di un veicolo esistente.
 *
 * Richiede una targa da modificare, ricerca il veicolo nel BST e consente di aggiornare
 * tipo, ora di ingresso, posto e piano con validazioni difensive. Il cambio posto verifica
 * l'occupazione e richiede conferma quando il posto cambia.
 *
 * @param[in] radice Radice dell'albero di veicoli (non NULL per avere elementi da modificare).
 *
 * @note Usa accessor dell'ADT `Veicolo` e del `Nodo` per garantire incapsulamento.
 */
void modificaVeicolo(Nodo *radice)
{
    if (radice == NULL)
    {
        printf("Albero vuoto: nessun veicolo da modificare.\n");
        return;
    }

    Nodo *mod = ricercaVeicolo(radice);
    if (mod == NULL)
    {
        return; // Messaggio gia' stampato da ricercaVeicolo
    }

    Veicolo *v = getVeicolo(mod); // Accesso tramite getter esterno (ADT Nodo)
    if (v == NULL)
    {
        fprintf(stderr, "Errore interno: veicolo nullo nel nodo selezionato.\n");
        return;
    }

    int scelta = 0;
    do
    {
        const char *targa = getTarga(v);
        printf("\nModifica veicolo (targa: %s)\n", targa ? targa : "(sconosciuta)");
        printf("1. Modifica tipo (Auto/Moto/Furgone)\n");
        printf("2. Modifica ora ingresso (HH:MM)\n");
        printf("3. Modifica posto (es. A12)\n");
        printf("4. Modifica piano (0-4)\n");
        printf("5. Visualizza dati correnti\n");
        printf("0. Fine modifiche\n");
        printf("Scelta: ");

        if (scanf("%d", &scelta) != 1)
        {
            flushLine();
            printf("Input non valido. Riprova.\n");
            continue;
        }
        flushLine(); // pulizia buffer

        switch (scelta)
        {
        case 1:
        {
            char buffer[16];
            int valida = 0;
            do
            {
                printf("Nuovo tipo (Auto, Moto, Furgone): ");
                if (scanf("%15s", buffer) != 1)
                {
                    flushLine();
                    continue;
                }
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
            // ADT Veicolo: modifica tramite API del management
            setTipo(v, buffer);
            printf("Tipo aggiornato.\n");
            break;
        }
        case 2:
        {
            char buffer[8];
            int valida = 0;
            do
            {
                printf("Nuova ora ingresso (HH:MM): ");
                if (scanf("%7s", buffer) != 1)
                {
                    flushLine();
                    continue;
                }
                flushLine();
                if (strlen(buffer) == 5 && buffer[2] == ':')
                {
                    int hh = atoi(buffer);
                    int mm = atoi(buffer + 3);
                    if (hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59)
                    {
                        valida = 1;
                    }
                    else
                    {
                        printf("Valori ora non validi. Ore 0-23, minuti 0-59.\n");
                    }
                }
                else
                {
                    printf("Formato ora non corretto.\n");
                }
            } while (!valida);
            setEntry(v, buffer);
            printf("Ora ingresso aggiornata.\n");
            break;
        }
        case 3:
        {
            char buffer[8];
            int valida = 0;
            const char *vecchioPosto = estraiPosto(v);
            do
            {
                printf("Nuovo posto (es. A12): ");
                if (scanf("%7s", buffer) != 1)
                {
                    flushLine();
                    continue;
                }
                flushLine();

                size_t len = strlen(buffer);
                if (len < 2 || len > 4)
                {
                    printf("Formato posto non valido.\n");
                    continue;
                }
                if (!isalpha((unsigned char)buffer[0]))
                {
                    printf("Il primo carattere deve essere una lettera.\n");
                    continue;
                }
                int numero = atoi(buffer + 1);
                if (numero < 1 || numero > 55)
                {
                    printf("Numero posto fuori intervallo (1-55).\n");
                    continue;
                }

                buffer[0] = (char)toupper((unsigned char)buffer[0]);

                // Se il posto non cambia, accetta subito
                Veicolo* vTmp = costruisciVeicoloDaPosto(buffer);
                if (confrontaPosti(v, vTmp))
                {
                    if (vTmp) liberaVeicolo(vTmp);
                    valida = 1;
                }
                else
                {
                    if (vTmp) liberaVeicolo(vTmp);
                    if (postoOccupato(radice, buffer))
                    {
                        printf("Posto gia' occupato. Riprova.\n");
                    }
                    else
                    {
                        // Conferma modifica posto
                        char conf;
                        printf("Confermi modifica posto da %s a %s? (s/n): ", vecchioPosto ? vecchioPosto : "?", buffer);
                        if (scanf(" %c", &conf) != 1)
                        {
                            flushLine();
                            continue;
                        }
                        flushLine();
                        if (conf == 's' || conf == 'S')
                        {
                            valida = 1;
                        }
                        else
                        {
                            printf("Modifica posto annullata.\n");
                            continue;
                        }
                    }
                }
            } while (!valida);
            setPosto(v, buffer);
            printf("Posto aggiornato.\n");
            break;
        }
        case 4:
        {
            int nuovoPiano;
            int valida = 0;
            do
            {
                printf("Nuovo piano (0-4): ");
                if (scanf("%d", &nuovoPiano) != 1)
                {
                    flushLine();
                    printf("Input non valido. Inserisci un intero.\n");
                    continue;
                }
                flushLine();
                if (nuovoPiano < 0 || nuovoPiano > 4)
                {
                    printf("Valore fuori intervallo (0-4).\n");
                }
                else
                {
                    valida = 1;
                }
            } while (!valida);
            setPiano(v, nuovoPiano);
            printf("Piano aggiornato.\n");
            break;
        }
        case 5:
        {
            printf("Dati correnti del veicolo:\n");
            stampaVeicolo(v);
            break;
        }
        case 0:
            printf("Uscita dalla modifica.\n");
            break;
        default:
            printf("Scelta non valida.\n");
            break;
        }
    } while (scelta != 0);
}

/**
 * @brief Costruisce un `Veicolo` parsando e validando una riga CSV.
 *
 * Formato atteso: `targa,tipo,oraIngresso,posto,piano`.
 * Applica normalizzazioni (targa uppercase, tipo TitleCase, lettera del posto uppercase)
 * e valida tutti i campi. In caso di errore restituisce una struct vuota e `*esito=0`.
 *
 * @param[in]  rigaCSV Riga CSV da parsare.
 * @param[out] esito   1 se parsing e validazioni sono riusciti, 0 altrimenti.
 * @return `Veicolo` popolato se valido; struct vuota altrimenti (da liberare comunque con `liberaVeicolo`).
 *
 * @see veicoloVuoto, setTarga, setTipo, setEntry, setPosto, setPiano
 */
Veicolo* costruisciVeicoloDaRigaCSV(const char *rigaCSV, int *esito)
{
    Veicolo *v = veicoloVuoto();
    if (esito)
        *esito = 0;
    if (rigaCSV == NULL || esito == NULL)
        return v;

    char buffer[128];
    copiaStringaDifensiva(buffer, rigaCSV, sizeof(buffer));

    char *campi[5];
    int i = 0;
    char *token = strtok(buffer, ",");
    while (token && i < 5)
    {
        campi[i++] = token;
        token = strtok(NULL, ",");
    }
    if (i != 5)
        return v;

    // Targa
    if (strlen(campi[0]) != 7)
        return v;
    setTarga(v, campi[0]);

    // Tipo
    char tipoBuf[16];
    copiaStringaDifensiva(tipoBuf, campi[1], sizeof(tipoBuf));
    formattaStringa(tipoBuf);
    if (strcmp(tipoBuf, "Auto") != 0 && strcmp(tipoBuf, "Moto") != 0 && strcmp(tipoBuf, "Furgone") != 0)
        return v;
    setTipo(v, tipoBuf);

    // Ora ingresso HH:MM
    if (strlen(campi[2]) != 5 || campi[2][2] != ':')
        return v;
    {
        int hh = atoi(campi[2]);
        int mm = atoi(campi[2] + 3);
        if (hh < 0 || hh > 23 || mm < 0 || mm > 59)
            return v;
    }
    setEntry(v, campi[2]);

    // Posto A-E + 1..55, lunghezza 2..4
    size_t lenPosto = strlen(campi[3]);
    if (lenPosto < 2 || lenPosto > 4)
        return v;
    {
        char pbuf[8];
        copiaStringaDifensiva(pbuf, campi[3], sizeof(pbuf));
        char p0 = (char)toupper((unsigned char)pbuf[0]);
        if (p0 < 'A' || p0 > 'E')
            return v;
        int numPosto = atoi(pbuf + 1);
        if (numPosto < 1 || numPosto > 55)
            return v;
        pbuf[0] = p0;
        setPosto(v, pbuf);
    }

    // Piano 0..4
    int piano = atoi(campi[4]);
    if (piano < 0 || piano > 4)
        return v;
    setPiano(v, piano);

    *esito = 1;
    return v;
}

/**
 * @brief Acquisisce interattivamente un nuovo `Veicolo` da tastiera con validazioni forti.
 *
 * Guida l'utente nei campi obbligatori (targa, tipo, ora ingresso, posto, piano),
 * eseguendo cicli fino a input validi e applicando le normalizzazioni a monte.
 *
 * @return `Veicolo` popolato e valido. Il chiamante ne assume l'ownership e deve chiamare `liberaVeicolo`.
 */
Veicolo* acquisisciVeicoloDaTastiera(void)
{
    Veicolo *v = veicoloVuoto();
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
    // Normalizzazione e set tramite API ADT
    setTarga(v, buffer);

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
    setTipo(v, buffer);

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
    setEntry(v, buffer);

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
    setPosto(v, buffer);

    // PIANO: 0'4
    valida = 0;
    do
    {
        printf("Inserisci il piano (intero da 0 a 4): ");
        int pianoTmp;
        if (scanf("%d", &pianoTmp) != 1)
        {
            flushLine();
            printf("Input non valido. Inserisci un numero intero.\n");
        }
        else if (pianoTmp < 0 || pianoTmp > 4)
        {
            printf("Valore piano fuori intervallo (0'4).\n");
        }
        else
        {
            valida = 1;
            setPiano(v, pianoTmp);
        }
    } while (!valida);
    flushLine();

    return v;
}
