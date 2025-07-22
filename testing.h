#ifndef TESTING_H_INCLUDED
#define TESTING_H_INCLUDED

void funcChecking(int condizione, const char *LOGNAME, char *nomeFunzione);
char** leggiRigheCSV_testing(const char* nomeFileCSV, int* numRighe, const char *LOGNAME);
void scriviCSV_testing(const char* nomeFile, Veicolo** array, int n, const char *LOGNAME);
Veicolo costruisciVeicoloDaRigaCSV_testing(const char* rigaCSV, int* esito, const char *LOGNAME);
void avviaTest();


#endif // TESTING_H_INCLUDED
