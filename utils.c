#include <stdio.h>
#include <stdlib.h>
#include "IOfun.h"
#include "utils.h"
#include "string.h"
#include "ctype.h"

static void copiaStringaDifensiva(char* dest, const char* src, size_t maxLen) {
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
