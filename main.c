#include <stdio.h>
#include <stdlib.h>
#include "StrutturaDati.h"
#include "testing.h"

int main()
{
    Nodo *radice=costruisciAlberoCSV("parcheggio.csv");
    printf("Benvenuto nel programma gestionale parcheggio multipiano.\n");
    printf("Albero di gestione costruito con successo.\n");
}
