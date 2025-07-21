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
//#include <ftw.h>
#include <errno.h>


#ifdef _WIN32
    #include <direct.h>
    #define mkdir(path, mode) _mkdir(path)
#else
    #include <sys/stat.h>
    #include <sys/types.h>
#endif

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

    free(righe); // libera l�array di puntatori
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
            mkdir("./log");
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

bool isDirectoryEmpty(const char *path)
{
    bool flag = checkLogDir();
    if (flag)
    {
        struct dirent *entry;
        DIR *dir = opendir(path);
        if (dir == NULL)
        {
            perror("Impossibile aprire la directory");
            return false;
        }

        // ritorna 0 anche se la directory e vuota
        while ((entry = readdir(dir)) != NULL)
        {
            // Ignora "." e ".."
            if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0)
            {
                closedir(dir);
                return false; // C'� almeno un file o una sottodirectory
            }
            else
            {
                return true;
            }
        }
        closedir(dir);
    }
}

// Funzione che restituisce la data corrente come stringa formattata
char *getLocalTimeForLog()
{
    static char stringa_data[100]; // Statico cos� non viene deallocato al termine della funzione
    time_t ora_corrente;
    struct tm *tempo_formattato;
    time(&ora_corrente);                                                                 // Ottieni il tempo attuale
    tempo_formattato = localtime(&ora_corrente);                                         // Converti in struct tm
    strftime(stringa_data, sizeof(stringa_data), "%Y-%m-%d_%H:%M:%S", tempo_formattato); // Formatto
    return stringa_data;                                                                 // Restituisco la stringa
}

char *createLogFile()
{
    const char *logDir = "./log/";
    bool flag = checkLogDir();
    bool isEmpty = isDirectoryEmpty(logDir);
    if (flag)
    {
        char *data_corrente = getLocalTimeForLog;
        static char risultato[200]; // Statico cos� non viene deallocato al termine della funzione
        snprintf(risultato, sizeof(risultato), "%s%s%s%s", "./log/", "log_", data_corrente, ".log");
        if (isEmpty)
        {
            printf("Procedo alla creazione del file %s", risultato);
            FILE *fptr = NULL;
            fptr = fopen(risultato, "w");
            fclose(fptr);
            return risultato;
        }
        else
        {
            printf("File .log gia esistente, verra utilizzato il file %s", risultato);
            return risultato;
        }
    }
    else
    {
        printf("Impossibile creare il file .log ");
    }
}

void writeLogFile(const char *severity, const char *logName, const char *message)
{
    FILE *file = fopen(logName, "a"); // "a" per append, non sovrascrive
    char *data_corrente = getLocalTimeForLog();
    if (file == NULL)
    {
        perror("Errore nell'apertura del file di log");
        return;
    }
    fprintf(file, " { SEVERITY : %s, TIMESTAMP : %s, MESSAGE : %s } \n", severity, data_corrente, message);
    fclose(file);
}
