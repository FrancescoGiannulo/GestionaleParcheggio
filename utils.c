#include <stdio.h>
#include <stdlib.h>
#include "IOfun.h"
#include "utils.h"
#include "string.h"
#include "ctype.h"
#include <stdbool.h>

void copiaStringaDifensiva(char* dest, const char* src, size_t maxLen) {
    strncpy(dest, src, maxLen);
    dest[maxLen - 1] = '\0';
}

void liberaRigheCSV(char** righe, int numRighe) {
    if (righe == NULL || numRighe <= 0) return;

    for (int i = 0; i < numRighe; i++) {
        free(righe[i]); // libera ciascuna riga
    }

    free(righe); // libera l’array di puntatori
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


