#include <stdio.h>
#include <stdlib.h>
#include "IOfun.h"
#include "utils.h"
#include "string.h"
#include "ctype.h"
#include <stdbool.h>
#include <time.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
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
    #define mkdir(path, mode) _mkdir(path)
#else
    #include <sys/stat.h>
    #include <sys/types.h>
#endif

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

void mescolaVeicoli(Veicolo** array, int n) {
    if (!array || n <= 1) return;
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Veicolo* temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void copiaStringaDifensiva(char *dest, const char *src, size_t maxLen)
{
    strncpy(dest, src, maxLen);
    dest[maxLen - 1] = '\0';
}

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

bool checkLogDir()
{
    /* controlliamo che la directory log
    nella quale andremo ad inserire i file .log
    */
    DIR *dir = opendir("./log/");
    if (dir)
    {
        // directory esistente restituisco una flag
        closedir(dir);
        return true;
    }
    else if (ENOENT == errno)
    {
        #ifdef _WIN32
            mkdir("./log", 0777);
        #else
            mkdir("./log", 0777);
        #endif
        // directory inesistente percio la creo
        // il valore numerico in argomento e la modalita di creazione della cartella
        // https://linux.die.net/man/2/mkdir
        return true;
    }
    else
    {
        /*
        In caso di eccezioni non gestite
        o di eventuali problemi ad accedere alla
        dir, la funzione annulla la creazione e
        restituisce la flag
        */
        return false;
    }
}


// Funzione che restituisce la data corrente come stringa formattata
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
        if (!fptr){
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

char *createBodyLogJsonCompatible(char *severity, char *timestamp, char *message){
    // Calcola la lunghezza massima della stringa JSON
    size_t size = strlen(severity) + strlen(timestamp) + strlen(message) + 100;
    // Alloca memoria
    char* json = (char*)malloc(size);
    if (!json){
        return NULL;
    }
    // Costruisce la stringa JSON
    snprintf(json, size,
    "{ \"severity\": \"%s\", \"timestamp\": \"%s\", \"message\": \"%s\" }\n", severity, timestamp, message);
    return json;
}

void writeLogFile(const char *logName,char *severity, char *message)
{
    char *data_corrente = getLocalTimeForLog();
    char* jsonBody = createBodyLogJsonCompatible(severity, data_corrente, message);
    FILE *file = fopen(logName, "a"); // "a" per append, non sovrascrive
    if (file == NULL)
    {
        perror("Errore nell'apertura del file di log");
        if (jsonBody) free(jsonBody);
        return;
    }
    // Scrive il corpo JSON gia' terminato da newline
    fputs(jsonBody, file);
    fclose(file);
    if (jsonBody) free(jsonBody);
}

char *ottieniExitTime(const char *entryTime){
    static char input[6]; // buffer statico per restituire l'orario valido

    // Validazione entryTime
    if (!entryTime || strlen(entryTime) != 5 || entryTime[2] != ':' ||
        !isdigit(entryTime[0]) || !isdigit(entryTime[1]) ||
        !isdigit(entryTime[3]) || !isdigit(entryTime[4])) {
        fprintf(stderr, "Errore: entryTime non valido.\n");
        return "error";
    }

    int entryHH = (entryTime[0] - '0') * 10 + (entryTime[1] - '0');
    int entryMM = (entryTime[3] - '0') * 10 + (entryTime[4] - '0');
    int entryTotal = entryHH * 60 + entryMM;

    while (1) {
        printf("Inserisci orario di uscita (formato HH:MM): ");
        if (scanf("%5s", input) != 1) {
            printf("Errore lettura input. Riprova.\n");
            while (getchar() != '\n'); // pulizia buffer
            continue;
        }
        while (getchar() != '\n'); // pulizia extra

        if (strlen(input) != 5 || input[2] != ':' ||
            !isdigit(input[0]) || !isdigit(input[1]) ||
            !isdigit(input[3]) || !isdigit(input[4])) {
            printf("Formato non valido. Usa HH:MM.\n");
            continue;
        }

        int hh = (input[0] - '0') * 10 + (input[1] - '0');
        int mm = (input[3] - '0') * 10 + (input[4] - '0');
        if (hh < 0 || hh > 23 || mm < 0 || mm > 59) {
            printf("Orario non valido. Ore [0-23], minuti [0-59].\n");
            continue;
        }

        int exitTotal = hh * 60 + mm;
        if (exitTotal <= entryTotal) {
            printf("L'orario di uscita deve essere successivo all'ingresso.\n");
            continue;
        }

        // Tutto valido
        break;
    }

    return input;
}

int ottieniDurata(const char *oraIngresso, const char *oraUscita){
    if (!oraIngresso || !oraUscita) {
        fprintf(stderr, "ottieniDurata: parametri NULL\n");
        return -1;
    }

    // Validazione formato HH:MM
    if (strlen(oraIngresso) != 5 || oraIngresso[2] != ':' ||
        !isdigit(oraIngresso[0]) || !isdigit(oraIngresso[1]) ||
        !isdigit(oraIngresso[3]) || !isdigit(oraIngresso[4])) {
        fprintf(stderr, "ottieniDurata: formato oraIngresso non valido\n");
        return -1;
    }

    if (strlen(oraUscita) != 5 || oraUscita[2] != ':' ||
        !isdigit(oraUscita[0]) || !isdigit(oraUscita[1]) ||
        !isdigit(oraUscita[3]) || !isdigit(oraUscita[4])) {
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
        outHH < 0 || outHH > 23 || outMM < 0 || outMM > 59) {
        fprintf(stderr, "ottieniDurata: valori orari fuori range\n");
        return -1;
    }

    // Conversione in minuti dall'inizio del giorno
    int ingressoTot = inHH * 60 + inMM;
    int uscitaTot   = outHH * 60 + outMM;

    if (uscitaTot <= ingressoTot) {
        fprintf(stderr, "ottieniDurata: oraUscita non successiva a oraIngresso\n");
        return -1;
    }

    return uscitaTot - ingressoTot;
}
