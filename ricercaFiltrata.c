/**
 * @file ricercaFiltrata.c
 * @brief Implementazione della ricerca filtrata dei veicoli con UI testuale.
 *
 * Fornisce la logica interattiva per acquisire criteri di filtro e per visitare
 * l'albero BST stampando solo i veicoli che soddisfano i criteri selezionati.
 * Tutti gli accessi ai dati dei veicoli e dell'albero rispettano i vincoli ADT
 * (uso di accessor pubblici; nessun accesso diretto ai campi interni).
 *
 * Strutture di supporto e funzioni helper sono mantenute private al modulo.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 *
 * @see ricercaFiltrata.h, StrutturaDati.h, managementVeicoli.h, utils.h
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ricercaFiltrata.h"
#include "managementVeicoli.h"
#include "utils.h"
#include "StrutturaDati.h"

/**
 * @struct FiltroVeicoli
 * @brief Criteri selezionabili per la ricerca di veicoli.
 *
 * Struttura privata al modulo che rappresenta i filtri opzionali applicabili
 * alla ricerca: tipo, piano, posto e intervallo orario.
 *
 * @internal Tipo privato del modulo; non esposto nell'header.
 *
 * @var FiltroVeicoli::usaTipo
 * Flag booleano: 1 se filtrare per tipo; 0 altrimenti.
 * @var FiltroVeicoli::tipo
 * Tipo del veicolo (TitleCase: "Auto" | "Moto" | "Furgone").
 * @var FiltroVeicoli::usaPiano
 * Flag booleano: 1 se filtrare per piano; 0 altrimenti.
 * @var FiltroVeicoli::piano
 * Piano del parcheggio [0..4].
 * @var FiltroVeicoli::usaPosto
 * Flag booleano: 1 se filtrare per posto; 0 altrimenti.
 * @var FiltroVeicoli::posto
 * Codice posto (lettera A–E uppercase + numero 1..55).
 * @var FiltroVeicoli::usaOrario
 * Flag booleano: 1 se filtrare per intervallo orario; 0 altrimenti.
 * @var FiltroVeicoli::da
 * Orario di inizio intervallo inclusivo ("HH:MM").
 * @var FiltroVeicoli::a
 * Orario di fine intervallo inclusivo ("HH:MM").
 */
typedef struct {
    int  usaTipo;
    char tipo[10];
    int  usaPiano;
    int  piano;
    int  usaPosto;
    char posto[5];
    int  usaOrario;
    char da[6];
    char a[6];
} FiltroVeicoli;
/**
 * @brief Acquisisce dall'utente un set di filtri per la ricerca di veicoli.
 *
 * Questa funzione interattiva guida l'utente attraverso la selezione dei filtri
 * disponibili, compilando una struttura FiltroVeicoli con i criteri scelti.
 * I filtri includono:
 *   - Tipo di veicolo (Auto, Moto, Furgone)
 *   - Piano del parcheggio (0-4)
 *   - Posto specifico (es. A12, con validazione su lettera iniziale e numero)
 *   - Intervallo orario di ingresso (da HH:MM a HH:MM)
 *
 * Per ciascun filtro, l'utente può scegliere se applicarlo o meno. I valori
 * inseriti vengono validati per formato e intervallo. In caso di input non valido,
 * l'utente viene richiesto di reinserire il valore fino ad ottenere un input corretto.
 *
 * @return FiltroVeicoli Struttura contenente i filtri selezionati dall'utente.
 *                        I campi booleani usaTipo, usaPiano, usaPosto e usaOrario
 *                        indicano quali filtri sono stati effettivamente impostati.
 *
 * @note Tutti i filtri sono opzionali. Se nessun filtro viene selezionato, la
 *       struttura restituita conterrà tutti i flag a 0, rappresentando una ricerca
 *       senza restrizioni.
 *
 * @internal Funzione di supporto interna al modulo; non esposta nell'header.
 */
static FiltroVeicoli acquisisciFiltroRicerca(void)
{
    FiltroVeicoli f;
    memset(&f, 0, sizeof(f));

    printf("\n=== Ricerca filtrata ===\n");

    // Filtro per tipo
    printf("Vuoi filtrare per tipo (s/n)? ");
    char c = 'n';
    if (scanf(" %c", &c) != 1)
    {
        flushLine();
        c = 'n';
    }
    flushLine();
    if (c == 's' || c == 'S')
    {
        char buffer[16];
        int valida = 0;
        do
        {
            printf("Inserisci tipo (Auto/Moto/Furgone): ");
            if (scanf("%15s", buffer) != 1)
            {
                flushLine();
                continue;
            }
            flushLine();
            // Normalizza a TitleCase
            if (buffer[0])
            {
                buffer[0] = (char)toupper((unsigned char)buffer[0]);
                for (int i = 1; buffer[i]; ++i)
                    buffer[i] = (char)tolower((unsigned char)buffer[i]);
            }
            if (strcmp(buffer, "Auto") == 0 || strcmp(buffer, "Moto") == 0 || strcmp(buffer, "Furgone") == 0)
            {
                strncpy(f.tipo, buffer, sizeof(f.tipo) - 1);
                f.tipo[sizeof(f.tipo) - 1] = '\0';
                f.usaTipo = 1;
                valida = 1;
            }
            else
            {
                printf("Valore non valido.\n");
            }
        } while (!valida);
    }

    // Filtro per piano
    printf("Vuoi filtrare per piano (s/n)? ");
    c = 'n';
    if (scanf(" %c", &c) != 1)
    {
        flushLine();
        c = 'n';
    }
    flushLine();
    if (c == 's' || c == 'S')
    {
        int p;
        int ok = 0;
        do
        {
            printf("Inserisci piano (0-4): ");
            if (scanf("%d", &p) != 1)
            {
                flushLine();
                continue;
            }
            flushLine();
            if (p >= 0 && p <= 4)
            {
                f.piano = p;
                f.usaPiano = 1;
                ok = 1;
            }
            else
            {
                printf("Valore fuori intervallo.\n");
            }
        } while (!ok);
    }

    // Filtro per posto
    printf("Vuoi filtrare per posto (s/n)? ");
    c = 'n';
    if (scanf(" %c", &c) != 1)
    {
        flushLine();
        c = 'n';
    }
    flushLine();
    if (c == 's' || c == 'S')
    {
        char buffer[8];
        int ok = 0;
        do
        {
            printf("Inserisci posto (es. A12): ");
            if (scanf("%7s", buffer) != 1)
            {
                flushLine();
                continue;
            }
            flushLine();
            size_t len = strlen(buffer);
            if (len < 2 || len > 4 || !isalpha((unsigned char)buffer[0]))
            {
                printf("Formato non valido.\n");
                continue;
            }
            int n = atoi(buffer + 1);
            if (n < 1 || n > 55)
            {
                printf("Numero posto fuori intervallo (1-55).\n");
                continue;
            }
            buffer[0] = (char)toupper((unsigned char)buffer[0]);
            strncpy(f.posto, buffer, sizeof(f.posto) - 1);
            f.posto[sizeof(f.posto) - 1] = '\0';
            f.usaPosto = 1;
            ok = 1;
        } while (!ok);
    }

    // Filtro per intervallo orario
    printf("Vuoi filtrare per intervallo orario ingresso (s/n)? ");
    c = 'n';
    if (scanf(" %c", &c) != 1)
    {
        flushLine();
        c = 'n';
    }
    flushLine();
    if (c == 's' || c == 'S')
    {
        char da[8], a[8];
        int ok = 0;
        do
        {
            printf("Da (HH:MM): ");
            if (scanf("%7s", da) != 1)
            {
                flushLine();
                continue;
            }
            flushLine();
            printf("A  (HH:MM): ");
            if (scanf("%7s", a) != 1)
            {
                flushLine();
                continue;
            }
            flushLine();
            if (strlen(da) == 5 && da[2] == ':' && strlen(a) == 5 && a[2] == ':')
            {
                int dh = atoi(da), dm = atoi(da + 3);
                int ah = atoi(a), am = atoi(a + 3);
                if (dh >= 0 && dh <= 23 && dm >= 0 && dm <= 59 && ah >= 0 && ah <= 23 && am >= 0 && am <= 59)
                {
                    strncpy(f.da, da, sizeof(f.da) - 1);
                    f.da[sizeof(f.da) - 1] = '\0';
                    strncpy(f.a, a, sizeof(f.a) - 1);
                    f.a[sizeof(f.a) - 1] = '\0';
                    f.usaOrario = 1;
                    ok = 1;
                }
                else
                {
                    printf("Valori ora non validi.\n");
                }
            }
            else
            {
                printf("Formato ora non corretto.\n");
            }
        } while (!ok);
    }

    return f;
}

/**
 * @brief Stampa l'intestazione della tabella dei risultati dei veicoli.
 *
 * Questa funzione visualizza su stdout le intestazioni delle colonne utilizzate
 * per elencare i veicoli filtrati o presenti nell'albero. Le colonne includono:
 *   - Targa: codice identificativo del veicolo
 *   - Tipo: categoria del veicolo (Auto, Moto, Furgone)
 *   - Ora: orario di ingresso
 *   - Posto: posizione assegnata nel parcheggio
 *   - Piano: piano del parcheggio
 *
 * Viene stampata anche una riga di separatori per migliorare la leggibilità.
 *
 * @note Non restituisce alcun valore.
 * @internal Funzione di supporto interna al modulo.
 */
static void stampaIntestazioneRisultati(void)
{
    printf("\n%-8s %-8s %-6s %-6s %-5s\n", "Targa", "Tipo", "Ora", "Posto", "Piano");
    printf("%-8s %-8s %-6s %-6s %-5s\n", "------", "----", "----", "-----", "-----");
}

/**
 * @brief Stampa i dettagli di un singolo veicolo in formato tabellare.
 *
 * Questa funzione stampa su stdout le informazioni di un veicolo in una riga
 * coerente con l'intestazione dei risultati, inclusi:
 *   - Targa: codice identificativo del veicolo
 *   - Tipo: categoria del veicolo (Auto, Moto, Furgone)
 *   - Ora: orario di ingresso
 *   - Posto: posizione assegnata nel parcheggio
 *   - Piano: piano del parcheggio
 *
 * In caso di valori mancanti o puntatori NULL, viene stampato il simbolo '?'.
 *
 * @param v Puntatore al veicolo da stampare. Se NULL, la funzione non fa nulla.
 * @internal Funzione di supporto interna al modulo.
 */
static void stampaRigaVeicolo(const Veicolo *v)
{
    if (!v)
        return;
    const char *targa = getTarga(v);
    const char *ora = getEntry(v);
    const char *posto = estraiPosto(v);
    const char *tipo = getTipo(v);
    int piano = getPiano(v);
    printf("%-8s %-8s %-6s %-6s %-5d\n",
           targa ? targa : "?",
           tipo ? tipo : "?",
           ora ? ora : "?",
           posto ? posto : "?",
           piano);
}

/**
 * @brief Confronta due orari in formato "HH:MM".
 *
 * La funzione interpreta le stringhe passate come orari a 24 ore, calcola il
 * numero totale di minuti dall'inizio della giornata e restituisce la differenza.
 *
 * @param a Puntatore a una stringa contenente l'orario "HH:MM". Se NULL, viene considerato uguale a b.
 * @param b Puntatore a una stringa contenente l'orario "HH:MM". Se NULL, viene considerato uguale a a.
 * @return Intero negativo se a < b, positivo se a > b, zero se a == b o se uno dei puntatori è NULL.
 * @internal Funzione di supporto interna al modulo.
 */
static int cmpOrarioHHMM(const char *a, const char *b)
{
    if (!a || !b)
        return 0;
    int ah = atoi(a), am = atoi(a + 3);
    int bh = atoi(b), bm = atoi(b + 3);
    return (ah * 60 + am) - (bh * 60 + bm);
}

/**
 * @brief Verifica se un veicolo soddisfa tutti i criteri di un filtro.
 *
 * La funzione controlla, in ordine, se il veicolo corrisponde al tipo, al piano,
 * al posto e all'intervallo orario definiti nel filtro. Ogni criterio viene
 * considerato solo se il flag corrispondente nel filtro è attivo.
 *
 * @param v Puntatore al Veicolo da controllare. Se NULL, ritorna false.
 * @param f Puntatore al filtro FiltroVeicoli. Se NULL, ritorna false.
 * @return true se il veicolo soddisfa tutti i criteri attivi del filtro,
 *         false altrimenti.
 * @internal Funzione di supporto interna al modulo.
 */
static bool matchVeicoloFiltro(const Veicolo *v, const FiltroVeicoli *f)
{
    if (!v || !f)
        return false;

    if (f->usaTipo)
    {
        const char *tipo = getTipo(v);
        if (!tipo || strcmp(tipo, f->tipo) != 0)
            return false;
    }
    if (f->usaPiano)
    {
        int piano = getPiano(v);
        if (piano != f->piano)
            return false;
    }
    if (f->usaPosto)
    {
        Veicolo* tmp = costruisciVeicoloDaPosto(f->posto);
        bool ok = confrontaPosti(v, tmp);
        if (tmp) liberaVeicolo(tmp);
        if (!ok)
            return false;
    }
    if (f->usaOrario)
    {
        const char *ora = getEntry(v);
        if (!ora)
            return false;
        if (cmpOrarioHHMM(ora, f->da) < 0)
            return false;
        if (cmpOrarioHHMM(ora, f->a) > 0)
            return false;
    }
    return true;
}

/**
 * @brief Visita in-ordine un albero BST e stampa solo i veicoli che soddisfano un filtro.
 *
 * Effettua una visita ricorsiva in-ordine del sottoalbero radicato in `nodo`.
 * Per ogni nodo, controlla se il veicolo corrisponde al filtro `f` tramite
 * `matchVeicoloFiltro()`. Se il veicolo corrisponde, viene stampata la riga
 * corrispondente e, opzionalmente, incrementato il contatore di veicoli filtrati.
 *
 * @param nodo Puntatore alla radice del sottoalbero da visitare. Se NULL, la funzione ritorna subito.
 * @param f Puntatore al filtro FiltroVeicoli da applicare. Se NULL, nessun veicolo viene considerato valido.
 * @param count Puntatore a un intero che accumula il numero di veicoli stampati. Può essere NULL se il conteggio non interessa.
 * @internal Funzione di supporto interna al modulo.
 */
static void visitaFiltrataInOrdine(Nodo *nodo, const FiltroVeicoli *f, int *count)
{
    if (!nodo)
        return;
    visitaFiltrataInOrdine(getSinistra(nodo), f, count);
    Veicolo *v = getVeicolo(nodo); // Accesso ADT al veicolo del nodo
    if (matchVeicoloFiltro(v, f))
    {
        stampaRigaVeicolo(v);
        if (count)
            (*count)++;
    }
    visitaFiltrataInOrdine(getDestra(nodo), f, count);
}

/**
 * @brief Esegue una ricerca filtrata dei veicoli presenti nell'albero BST.
 *
 * La funzione guida l'utente nell'acquisizione di criteri di filtro tramite
 * `acquisisciFiltroRicerca()`, quindi effettua una visita in-ordine dell'albero
 * `radice` stampando solo i veicoli che soddisfano il filtro. Alla fine viene
 * mostrato il numero totale di veicoli trovati che rispettano i criteri specificati.
 *
 * La ricerca gestisce anche il caso di albero vuoto e indica all'utente se
 * non sono stati trovati risultati.
 *
 * @param radice Puntatore alla radice dell'albero BST dei veicoli. Se NULL, stampa un messaggio e termina.
 */
void ricercaFiltrata(Nodo *radice)
{
    if (!radice)
    {
        printf("Albero vuoto.\n");
        return;
    }
    FiltroVeicoli f = acquisisciFiltroRicerca();
    stampaIntestazioneRisultati();
    int count = 0;
    visitaFiltrataInOrdine(radice, &f, &count);
    if (count == 0)
    {
        printf("(Nessun risultato)\n");
    }
    else
    {
        printf("Totale: %d\n", count);
    }
}
