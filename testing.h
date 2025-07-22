#ifndef TESTING_H_INCLUDED
#define TESTING_H_INCLUDED

void avviaTest();
void funcChecking(int condizione, const char *LOGNAME, char *nomeFunzione);
char** leggiRigheCSV_testing(const char* nomeFileCSV, int* numRighe, const char *LOGNAME);
Veicolo costruisciVeicoloDaRigaCSV_testing(const char* rigaCSV, int* esito, const char *LOGNAME);
void stampaVeicolo_testing(Veicolo *v, const char *LOGNAME);
Veicolo costruisciVeicoloDaTarga_testing(const char* targa, const char *LOGNAME);
RegistroUscita *registraUscita_testing(Veicolo v, const char *LOGNAME);
bool confrontaPosti_testing(const Veicolo* v1, const Veicolo* v2, const char *LOGNAME);
Veicolo costruisciVeicoloDaPosto_testing(const char* posto, const char *LOGNAME);
Nodo* costruisciAlberoCSV_testing(const char* nomeFileCSV, const char *LOGNAME);
Nodo* inserisciNodo_testing(Nodo* radice, Veicolo veicolo, const char *LOGNAME);
Nodo* ricercaVeicolo_testing(Nodo* radice, const char *LOGNAME);
RegistroUscita* eliminaVeicolo_testing(Nodo** radice, const char *targa, const char *LOGNAME);
void visitaInOrdine_testing(Nodo* radice, const char *LOGNAME);
void visitaPreOrdine_testing(Nodo* radice, const char *LOGNAME);
void visitaPostOrdine_testing(Nodo* radice, const char *LOGNAME);
bool postoOccupato_testing(Nodo* radice, const char* postoRicercato, const char *LOGNAME);
void raccogliVeicoli_testing(Nodo* radice, Veicolo** array, int* indice, const char *LOGNAME);
bool isTargaValida_testing(const char *targa,const char *LOGNAME);
void mescolaVeicoli_testing(Veicolo** array, int n, const char *LOGNAME);
void liberaRigheCSV_testing(char **righe, int numRighe, const char *LOGNAME);

#endif // TESTING_H_INCLUDED
