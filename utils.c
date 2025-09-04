#include <stdio.h>
#include <stdlib.h>
#include "IOfun.h"
#include "utils.h"
#include "string.h"
#include "ctype.h"
#include <stdbool.h>
#include <time.h>
#ifndef _WIN32
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#endif
#include <limits.h>
#include <errno.h>
#include "managementVeicoli.h"

/**
 * @file utils.c
 * @brief Implementazione delle funzioni di utilita' generiche per il progetto Gestionale Parcheggio.
 *
 * Questo modulo contiene funzioni ausiliarie indipendenti dalla logica di dominio del parcheggio,
 * progettate per supportare le operazioni di I/O sicuro, manipolazione delle stringhe,
 * gestione della memoria dinamica, logging su file, verifica di formato e operazioni randomiche.
 *
 * Le funzionalita' includono:
 * - Copia difensiva di stringhe (`copiaStringaDifensiva`)
 * - Deallocazione sicura dell'array CSV (`liberaRigheCSV`)
 * - Normalizzazione delle stringhe (`formattaStringa`)
 * - Validazione del formato targa (`isTargaValida`)
 * - Directory logging (`checkLogDir`, `createLogFile`)
 * - Timestamp e messaggi strutturati (`getLocalTimeForLog`, `writeLogFile`)
 * - Scrittura compatibile con formato JSON (`createBodyLogJsonCompatible`)
 * - Mescolamento casuale di veicoli (`mescolaVeicoli`)
 *
 * Tutte le funzioni rispettano principi di programmazione difensiva e separazione dei moduli.
 * Nessuna funzione accede direttamente ai campi della struct `Veicolo`, garantendo l'aderenza al paradigma ADT.
 *
 * Compatibilita' garantita sia con sistemi UNIX-like che con Windows, tramite macro per `mkdir`.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco  - matricola 830947
 *
 * @date Luglio 2025
 *
 * @see utils.h, managementVeicoli.h, IOfun.c
 */

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

/**
 * @brief Svuota il buffer di input fino al carattere di newline o EOF.
 *
 * @details
 * Legge caratteri da stdin e li scarta fino a incontrare '\n' oppure EOF.
 * Utile per eliminare input indesiderati rimasti nel buffer dopo letture
 * parziali o errate, evitando che interferiscano con quelle successive.
 *
 * @note Non restituisce valori e non segnala eventuali errori:
 * serve esclusivamente a "pulire" il buffer di input standard.
 *
 * @warning L’uso su stream diversi da stdin potrebbe non produrre
 * l’effetto desiderato.
 */
void flushLine(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

/**
 * @brief Verifica se una targa automobilistica ha un formato valido.
 *
 * @details
 * Controlla che la stringa passata rispetti il formato di una targa italiana
 * standard di 7 caratteri:
 * - I primi 2 caratteri devono essere lettere maiuscole (A–Z).
 * - I caratteri dal 3° al 5° devono essere cifre decimali (0–9).
 * - Gli ultimi 2 caratteri devono essere lettere maiuscole (A–Z).
 *
 * La funzione ritorna `true` se la stringa rispetta il formato richiesto,
 * `false` in caso contrario (anche se il puntatore è nullo o la lunghezza è diversa da 7).
 *
 * @param[in] targa Puntatore alla stringa contenente la targa da verificare.
 *
 * @return `true` se la targa è valida, `false` altrimenti.
 *
 * @note La funzione non gestisce spazi, caratteri speciali o lettere minuscole:
 * eventuali caratteri non conformi fanno fallire il controllo.
 *
 * @warning Assicurarsi che la stringa sia terminata correttamente da `\0`
 * prima di passarla alla funzione, altrimenti il comportamento è indefinito.
 */
bool isTargaValida(const char *targa)
{
    if (!targa || strlen(targa) != 7)
        return false;

    for (int i = 0; i < 7; i++)
    {
        if ((i < 2 || i > 4) && !isupper(targa[i]))
            return false;
        if (i >= 2 && i <= 4 && !isdigit(targa[i]))
            return false;
    }

    return true;
}

/**
 * @brief Mescola casualmente un array di puntatori a veicoli.
 *
 * @details
 * Applica l'algoritmo di Fisher–Yates (anche noto come Knuth shuffle)
 * per rimescolare in modo uniforme gli elementi dell'array passato.
 * Se l'array è nullo o contiene meno di due elementi, la funzione termina
 * immediatamente senza eseguire alcuna operazione.
 *
 * L'inizializzazione del generatore di numeri casuali viene effettuata
 * tramite `srand(time(NULL))`, quindi due chiamate successive in tempi ravvicinati
 * possono produrre sequenze uguali.
 *
 * @param[in,out] array Puntatore all'array di puntatori a `Veicolo`
 *                      che verrà mescolato in loco.
 * @param[in] n Numero di elementi contenuti nell'array.
 *
 * @note L'array viene modificato direttamente: non viene restituita alcuna copia.
 *
 * @warning Non garantisce un ordine realmente imprevedibile se il seed di `srand`
 * è inizializzato più volte nello stesso secondo.
 *
 * @see srand(), rand(), time()
 */
void mescolaVeicoli(Veicolo **array, int n)
{
    if (!array || n <= 1)
        return;
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        Veicolo *temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

/**
 * @brief Copia una stringa in modo sicuro nel buffer di destinazione.
 *
 * @details
 * Copia al massimo `maxLen - 1` caratteri da `src` a `dest` e
 * garantisce sempre che la stringa di destinazione sia terminata
 * con il carattere nullo `'\0'`.
 * Questo approccio riduce il rischio di buffer overflow rispetto
 * a funzioni come `strcpy`, pur non essendo immune a troncamenti:
 * se `src` è più lunga di `maxLen - 1`, la stringa copiata
 * sarà tagliata.
 *
 * @param[out] dest Puntatore al buffer di destinazione, che deve avere
 *                  una dimensione di almeno `maxLen` caratteri.
 * @param[in] src Puntatore alla stringa sorgente da copiare.
 * @param[in] maxLen Dimensione massima del buffer `dest` (incluso il terminatore).
 *
 * @note È responsabilità del chiamante fornire un buffer sufficientemente
 * grande: se `maxLen` è 0, l’accesso a `dest[maxLen - 1]` è indefinito.
 *
 * @warning In caso di troncamento, la stringa copiata non conterrà
 * tutti i caratteri di `src`. Se è necessario sapere se è avvenuto
 * troncamento, conviene verificare la lunghezza di `src` con `strlen`.
 *
 * @see strncpy()
 */
void copiaStringaDifensiva(char *dest, const char *src, size_t maxLen)
{
    strncpy(dest, src, maxLen);
    dest[maxLen - 1] = '\0';
}

/**
 * @brief Libera la memoria allocata per un array di righe CSV.
 *
 * @details
 * La funzione riceve un array di puntatori a stringhe, dove ogni
 * elemento rappresenta una riga letta da un file CSV.
 * Viene eseguito un ciclo che libera ciascuna riga con `free()`,
 * dopodiché viene liberato anche l'array di puntatori stesso.
 *
 * Se il puntatore all’array è `NULL` o il numero di righe è minore
 * o uguale a zero, la funzione termina senza eseguire alcuna operazione.
 *
 * @param[in,out] righe Puntatore all'array di stringhe da liberare.
 * @param[in] numRighe Numero di righe contenute nell'array.
 *
 * @note Dopo l'esecuzione di questa funzione, il puntatore `righe`
 * non è più valido: se si vuole riutilizzarlo, conviene azzerarlo
 * a `NULL` nel chiamante.
 *
 * @warning L'uso su array non allocati dinamicamente o già liberati
 * porta a comportamento indefinito.
 *
 * @see free()
 */
void liberaRigheCSV(char **righe, int numRighe)
{
    if (righe == NULL || numRighe <= 0)
        return;

    for (int i = 0; i < numRighe; i++)
    {
        free(righe[i]); // libera ciascuna riga
    }

    free(righe); // libera l'array di puntatori
}

/**
 * @brief Formattta una stringa in “title case”.
 *
 * @details
 * Modifica la stringa passata in modo che ogni parola inizi con una lettera maiuscola
 * e tutte le altre lettere siano minuscole. Una parola è definita come una sequenza
 * di caratteri alfabetici separata da qualsiasi carattere non alfabetico.
 *
 * L’algoritmo scorre la stringa carattere per carattere, controllando
 * se ci si trova all’inizio di una parola. Se sì, converte il carattere
 * in maiuscolo, altrimenti in minuscolo.
 *
 * @param[in,out] str Puntatore alla stringa da formattare. La stringa viene
 *                    modificata direttamente in loco.
 *
 * @note La funzione agisce solo sui caratteri alfabetici (`A`–`Z`, `a`–`z`).
 * Tutti gli altri caratteri non vengono modificati.
 *
 * @warning La stringa deve essere terminata correttamente con `\0`. L’uso su
 * stringhe non inizializzate o costanti (es. stringhe letterali) provoca
 * comportamento indefinito.
 */
void formattaStringa(char *str)
{
    bool inizioParola = true;

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (isalpha(str[i]))
        {
            if (inizioParola)
            {
                str[i] = toupper(str[i]);
                inizioParola = false;
            }
            else
            {
                str[i] = tolower(str[i]);
            }
        }
        else
        {
            inizioParola = true;
        }
    }
}

/**
 * @brief Verifica l’esistenza della directory di log e la crea se necessario.
 *
 * @details
 * Controlla se la directory "./log" esiste. Se non esiste, tenta di crearla.
 * Il comportamento dipende dal sistema operativo:
 * - Su Windows utilizza `_mkdir` e gestisce `errno == EEXIST`.
 * - Su sistemi POSIX utilizza `stat` per controllare l’esistenza e `mkdir` per creare la directory.
 *
 * La funzione ritorna `true` se la directory esiste già o se la creazione
 * ha avuto successo; `false` altrimenti.
 *
 * @return `true` se la directory "./log" è disponibile, `false` in caso di errore.
 *
 * @note La funzione assume di avere i permessi necessari per creare la directory
 * nel percorso corrente.
 *
 * @warning L’uso su percorsi diversi da "./log" richiederebbe modifiche al codice.
 */
bool checkLogDir()
{
    const char *path = "./log";
#ifdef _WIN32
    // Prova a creare; se gia' esiste, va bene lo stesso
    if (_mkdir(path) == 0)
        return true;
    if (errno == EEXIST)
        return true;
    return false;
#else
    struct stat st;
    if (stat(path, &st) == 0 && S_ISDIR(st.st_mode))
        return true;
    if (mkdir(path, 0777) == 0)
        return true;
    return false;
#endif
}

/**
 * @brief Restituisce la data e l’ora locale formattata per i log.
 *
 * @details
 * Ottiene l’orario corrente del sistema e lo converte in una stringa formattata
 * secondo il pattern "YYYY_MM_DD_HH_MM_SS", adatto per essere utilizzato nei nomi
 * di file di log o nelle voci di log stesso.
 * La stringa viene memorizzata in un buffer statico, quindi il puntatore restituito
 * rimane valido fino alla successiva chiamata della funzione.
 *
 * @return Puntatore a una stringa statica contenente data e ora formattate.
 *
 * @note Poiché viene utilizzato un buffer statico, **ogni chiamata successiva
 * sovrascrive il contenuto precedente**. Se è necessario conservare più timestamp,
 * copiare la stringa in un buffer separato.
 *
 * @warning La funzione **non è thread-safe**: in contesti multithread, più chiamate
 * contemporanee possono sovrascrivere il buffer statico.
 *
 * @see time(), localtime(), strftime()
 */
char *getLocalTimeForLog()
{
    static char stringa_data[100]; // Statico cos' non viene deallocato al termine della funzione
    time_t ora_corrente;
    struct tm *tempo_formattato;
    time(&ora_corrente);                                                                 // Ottieni il tempo attuale
    tempo_formattato = localtime(&ora_corrente);                                         // Converti in struct tm
    strftime(stringa_data, sizeof(stringa_data), "%Y_%m_%d_%H_%M_%S", tempo_formattato); // Formatto
    return stringa_data;                                                                 // Restituisco la stringa
}

/**
 * @brief Crea un nuovo file di log con nome basato sulla data e ora corrente.
 *
 * @details
 * La funzione verifica prima l’esistenza della directory "./log" tramite `checkLogDir()`.
 * Se la directory esiste o viene creata correttamente, genera un nome file nel formato:
 * "./log/log_YYYY_MM_DD_HH_MM_SS.log" usando `getLocalTimeForLog()`.
 * Successivamente crea fisicamente il file con `fopen` in modalità scrittura e lo chiude subito.
 * La funzione restituisce un puntatore statico alla stringa contenente il percorso completo del file.
 *
 * Se la directory non esiste e non può essere creata, la funzione restituisce `NULL`.
 *
 * @return Puntatore a una stringa statica contenente il percorso del file di log appena creato,
 * oppure `NULL` se non è stato possibile creare la directory.
 *
 * @note Il buffer restituito è statico: ogni chiamata successiva sovrascrive il contenuto.
 * Pertanto, se si devono conservare più percorsi di log, copiare la stringa in un buffer separato.
 *
 * @warning La funzione termina il programma (`exit(EXIT_FAILURE)`) se non riesce ad aprire il file.
 * Non è thread-safe a causa dell’uso di buffer statici e di `getLocalTimeForLog()`.
 *
 * @see checkLogDir(), getLocalTimeForLog(), fopen(), snprintf()
 */
char *createLogFile()
{
    bool flag = checkLogDir();
    if (flag)
    {
        FILE *fptr;
        char *data_corrente = getLocalTimeForLog();
        static char risultato[200]; // Statico cosi non viene deallocato al termine della funzione
        snprintf(risultato, sizeof(risultato), "%s%s%s%s", "./log/", "log_", data_corrente, ".log");
        printf("Procedo alla creazione del file %s \n", risultato);
        fptr = fopen(risultato, "w");
        if (!fptr)
        {
            perror("Errore apertura file ");
            exit(EXIT_FAILURE);
        }
        fclose(fptr);
        return risultato;
    }
    else
    {
        printf("Impossibile creare il file .log ");
        return NULL;
    }
}

/**
 * @brief Crea una stringa JSON compatibile per una voce di log.
 *
 * @details
 * Genera dinamicamente una stringa JSON contenente i campi "severity",
 * "timestamp" e "message", adatta per essere scritta in un file di log
 * o inviata a un sistema di logging compatibile con JSON.
 * La memoria per la stringa viene allocata dinamicamente con `malloc` e
 * deve essere liberata dal chiamante usando `free` dopo l’uso.
 *
 * @param[in] severity Livello di gravità del log (es. "INFO", "ERROR").
 * @param[in] timestamp Stringa che rappresenta la data e l’ora della voce di log.
 * @param[in] message Messaggio del log.
 *
 * @return Puntatore a una stringa JSON allocata dinamicamente, oppure `NULL`
 * se la memoria non può essere allocata.
 *
 * @note La funzione assume che `severity`, `timestamp` e `message` siano
 * stringhe valide terminate da `\0`.
 *
 * @warning È responsabilità del chiamante liberare la memoria allocata
 * per evitare memory leak.
 *
 * @see malloc(), free(), snprintf()
 */
char *createBodyLogJsonCompatible(char *severity, char *timestamp, char *message)
{
    // Calcola la lunghezza massima della stringa JSON
    size_t size = strlen(severity) + strlen(timestamp) + strlen(message) + 100;
    // Alloca memoria
    char *json = (char *)malloc(size);
    if (!json)
    {
        return NULL;
    }
    // Costruisce la stringa JSON
    snprintf(json, size,
             "{ \"severity\": \"%s\", \"timestamp\": \"%s\", \"message\": \"%s\" }\n", severity, timestamp, message);
    return json;
}

/**
 * @brief Scrive una voce di log in formato JSON in un file esistente.
 *
 * @details
 * La funzione genera un timestamp corrente tramite `getLocalTimeForLog()` e
 * costruisce una stringa JSON compatibile usando `createBodyLogJsonCompatible()`,
 * contenente i campi "severity", "timestamp" e "message".
 * Apre il file specificato in modalità append (`"a"`), quindi aggiunge la voce
 * JSON senza sovrascrivere il contenuto esistente.
 * Dopo la scrittura, chiude il file e libera la memoria dinamica utilizzata
 * per il corpo JSON.
 *
 * @param[in] logName Percorso del file di log dove scrivere la voce.
 * @param[in] severity Livello di gravità del log (es. "INFO", "ERROR").
 * @param[in] message Messaggio del log.
 *
 * @note Se il file non esiste, viene creato automaticamente. La funzione
 * gestisce internamente la liberazione della memoria allocata per il JSON.
 *
 * @warning Se il file non può essere aperto, la funzione stampa un errore su stderr
 * e non scrive nulla. Non è thread-safe a causa dell’uso di `getLocalTimeForLog()`.
 *
 * @see getLocalTimeForLog(), createBodyLogJsonCompatible(), fopen(), fputs()
 */
void writeLogFile(const char *logName, char *severity, char *message)
{
    char *data_corrente = getLocalTimeForLog();
    char *jsonBody = createBodyLogJsonCompatible(severity, data_corrente, message);
    FILE *file = fopen(logName, "a"); // "a" per append, non sovrascrive
    if (file == NULL)
    {
        perror("Errore nell'apertura del file di log");
        if (jsonBody)
            free(jsonBody);
        return;
    }
    // Scrive il corpo JSON gia' terminato da newline
    fputs(jsonBody, file);
    fclose(file);
    if (jsonBody)
        free(jsonBody);
}

/**
 * @brief Richiede all’utente un orario di uscita valido successivo a quello di ingresso.
 *
 * @details
 * La funzione riceve come parametro `entryTime`, una stringa nel formato "HH:MM",
 * e richiede all’utente di inserire un orario di uscita tramite stdin.
 * Effettua controlli di validità sul formato e sui valori inseriti, assicurandosi
 * che l’orario di uscita sia successivo all’ingresso.
 * Il valore restituito è un puntatore a un buffer statico contenente l’orario
 * valido in formato "HH:MM".
 *
 * @param[in] entryTime Orario di ingresso valido nel formato "HH:MM".
 *
 * @return Puntatore a una stringa statica contenente l’orario di uscita valido,
 * oppure la stringa "error" se `entryTime` non è valida.
 *
 * @note La funzione utilizza un buffer statico; ogni nuova chiamata sovrascrive
 * il valore precedente. Non è thread-safe.
 *
 * @warning Se `entryTime` non rispetta il formato "HH:MM", viene restituita la stringa "error".
 * La funzione legge input da stdin e può bloccare l’esecuzione fino a un inserimento corretto.
 *
 * @see flushLine()
 */
char *ottieniExitTime(const char *entryTime)
{
    static char input[6]; // buffer statico per restituire l'orario valido

    // Validazione entryTime
    if (!entryTime || strlen(entryTime) != 5 || entryTime[2] != ':' ||
        !isdigit(entryTime[0]) || !isdigit(entryTime[1]) ||
        !isdigit(entryTime[3]) || !isdigit(entryTime[4]))
    {
        fprintf(stderr, "Errore: entryTime non valido.\n");
        return "error";
    }

    int entryHH = (entryTime[0] - '0') * 10 + (entryTime[1] - '0');
    int entryMM = (entryTime[3] - '0') * 10 + (entryTime[4] - '0');
    int entryTotal = entryHH * 60 + entryMM;

    while (1)
    {
        printf("Inserisci orario di uscita (formato HH:MM): ");
        if (scanf("%5s", input) != 1)
        {
            printf("Errore lettura input. Riprova.\n");
            flushLine(); // pulizia buffer
            continue;
        }
        flushLine(); // pulizia extra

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

        int exitTotal = hh * 60 + mm;
        if (exitTotal <= entryTotal)
        {
            printf("L'orario di uscita deve essere successivo all'ingresso.\n");
            continue;
        }

        // Tutto valido
        break;
    }

    return input;
}

/**
 * @brief Calcola la durata in minuti tra un orario di ingresso e uno di uscita.
 *
 * @details
 * La funzione riceve due stringhe nel formato "HH:MM": `oraIngresso` e `oraUscita`.
 * Controlla che entrambe le stringhe siano valide, che rispettino il formato corretto,
 * e che i valori di ore e minuti siano compresi nei range [0-23] e [0-59].
 * Restituisce la differenza in minuti tra l’ora di uscita e l’ora di ingresso.
 *
 * @param[in] oraIngresso Orario di ingresso valido nel formato "HH:MM".
 * @param[in] oraUscita Orario di uscita valido nel formato "HH:MM".
 *
 * @return Numero di minuti trascorsi tra ingresso e uscita, oppure -1
 * in caso di errore (puntatori NULL, formato non valido o oraUscita non successiva a oraIngresso).
 *
 * @note La funzione considera solo orari nello stesso giorno e non gestisce casi
 * di passaggio a giorno successivo.
 *
 * @warning Restituisce -1 in caso di input non valido; il chiamante deve gestire
 * questo valore per evitare comportamenti errati.
 */
int ottieniDurata(const char *oraIngresso, const char *oraUscita)
{
    if (!oraIngresso || !oraUscita)
    {
        fprintf(stderr, "ottieniDurata: parametri NULL\n");
        return -1;
    }

    // Validazione formato HH:MM
    if (strlen(oraIngresso) != 5 || oraIngresso[2] != ':' ||
        !isdigit(oraIngresso[0]) || !isdigit(oraIngresso[1]) ||
        !isdigit(oraIngresso[3]) || !isdigit(oraIngresso[4]))
    {
        fprintf(stderr, "ottieniDurata: formato oraIngresso non valido\n");
        return -1;
    }

    if (strlen(oraUscita) != 5 || oraUscita[2] != ':' ||
        !isdigit(oraUscita[0]) || !isdigit(oraUscita[1]) ||
        !isdigit(oraUscita[3]) || !isdigit(oraUscita[4]))
    {
        fprintf(stderr, "ottieniDurata: formato oraUscita non valido\n");
        return -1;
    }

    // Conversione in ore e minuti
    int inHH = (oraIngresso[0] - '0') * 10 + (oraIngresso[1] - '0');
    int inMM = (oraIngresso[3] - '0') * 10 + (oraIngresso[4] - '0');
    int outHH = (oraUscita[0] - '0') * 10 + (oraUscita[1] - '0');
    int outMM = (oraUscita[3] - '0') * 10 + (oraUscita[4] - '0');

    // Validazione range
    if (inHH < 0 || inHH > 23 || inMM < 0 || inMM > 59 ||
        outHH < 0 || outHH > 23 || outMM < 0 || outMM > 59)
    {
        fprintf(stderr, "ottieniDurata: valori orari fuori range\n");
        return -1;
    }

    // Conversione in minuti dall'inizio del giorno
    int ingressoTot = inHH * 60 + inMM;
    int uscitaTot = outHH * 60 + outMM;

    if (uscitaTot <= ingressoTot)
    {
        fprintf(stderr, "ottieniDurata: oraUscita non successiva a oraIngresso\n");
        return -1;
    }

    return uscitaTot - ingressoTot;
}

/**
 * @brief Confronta due stringhe ignorando la differenza tra maiuscole e minuscole.
 *
 * @details
 * Funzione simile a `strcasecmp` disponibile su POSIX, confronta carattere per
 * carattere due stringhe convertendo ogni carattere in minuscolo prima del confronto.
 * Restituisce zero se le stringhe sono equivalenti indipendentemente dal caso,
 * un valore negativo se la prima stringa è lessicograficamente minore,
 * o un valore positivo se è maggiore.
 *
 * @param[in] a Puntatore alla prima stringa da confrontare.
 * @param[in] b Puntatore alla seconda stringa da confrontare.
 *
 * @return 0 se le stringhe sono equivalenti ignorando il case, negativo se `a < b`,
 * positivo se `a > b`.
 *
 * @note La funzione gestisce anche puntatori NULL:
 * - Se entrambe sono NULL, ritorna 0.
 * - Se solo `a` è NULL, ritorna -1.
 * - Se solo `b` è NULL, ritorna 1.
 *
 * @warning Non thread-unsafe; la funzione non modifica le stringhe originali.
 */
int str_casecmp(const char *a, const char *b)
{
    if (a == b)
        return 0;
    if (!a)
        return b ? -1 : 0;
    if (!b)
        return 1;
    while (*a && *b)
    {
        unsigned char ca = (unsigned char)*a;
        unsigned char cb = (unsigned char)*b;
        int da = tolower(ca);
        int db = tolower(cb);
        if (da != db)
            return da - db;
        ++a;
        ++b;
    }
    return (unsigned char)*a - (unsigned char)*b;
}

void stampaIntestazioneTabellaVeicoli(void)
{
    printf("\n%-8s %-8s %-6s %-6s %-5s\n", "Targa", "Tipo", "Ora", "Posto", "Piano");
    printf("%-8s %-8s %-6s %-6s %-5s\n", "------", "----", "----", "-----", "-----");
}

void stampaRigaTabellaVeicolo(const Veicolo *v)
{
    if (!v)
        return;
    const char *targa = getTarga(v);
    const char *tipo = getTipo(v);
    const char *ora = getEntry(v);
    const char *posto = estraiPosto(v);
    int piano = getPiano(v);
    printf("%-8s %-8s %-6s %-6s %-5d\n",
           targa ? targa : "?",
           tipo ? tipo : "?",
           ora ? ora : "?",
           posto ? posto : "?",
           piano);
}
