#ifndef MANAGEMENTVEICOLI_H_INCLUDED
#define MANAGEMENTVEICOLI_H_INCLUDED
#include <stdbool.h>

/**
 * @file managementVeicoli.h
 * @brief Interfaccia per la gestione del tipo di dato astratto Veicolo e del RegistroUscita.
 *
 * Questo modulo rappresenta l’unico punto dell’intero progetto autorizzato a conoscere e manipolare
 * la struttura interna del tipo `Veicolo`. Espone un insieme di funzioni per costruire, confrontare, 
 * stampare, modificare e serializzare oggetti `Veicolo`, nel rispetto del paradigma di astrazione 
 * dei dati (ADT).
 *
 * Include anche la definizione e la gestione del tipo `RegistroUscita`, utilizzato per tracciare 
 * e analizzare le informazioni relative all’uscita dei veicoli dal parcheggio.
 *
 * Le funzionalità principali includono:
 * - Parsing da riga CSV per costruzione sicura del Veicolo
 * - Acquisizione interattiva da tastiera
 * - Confronti tra veicoli per targa o posto
 * - Serializzazione verso file CSV
 * - Funzioni ausiliarie per identificare il tipo di veicolo
 * - Statistiche avanzate sulle uscite
 *
 * Tutti i moduli esterni (inclusi StrutturaDati, IOfun, utils) devono utilizzare esclusivamente 
 * le funzioni di questa interfaccia pubblica e non accedere mai direttamente ai campi delle struct.
 *
 * @authors
 * Francesco Giannulo - matricola 825071
 * Filippo Colacicco - matricola 830947
 *
 * @date Luglio 2025
 *
 * @see Veicolo, RegistroUscita, strutturaDati.h, IOfun.h
 */
/**
 * @struct Veicolo
 * @brief Struttura dati che rappresenta un veicolo attualmente presente nel parcheggio.
 *
 * Questa struttura contiene tutte le informazioni rilevanti relative a un veicolo che ha effettuato
 * l�ingresso nel parcheggio. � utilizzata come nodo informativo nell�architettura ad albero binario (BST),
 * dove la chiave primaria per il confronto tra nodi � la targa.
 *
 * I dati memorizzati sono sufficienti per tracciare posizione, tipo e orario d'ingresso del veicolo.
 *
 * - `targa` � l�identificatore univoco del veicolo, usato come chiave primaria nel BST.
 * - `tipo` rappresenta la tipologia del veicolo (es. �Auto�, �Moto�, �Furgone�).
 * - `oraIngresso` indica l�orario in cui il veicolo � entrato, nel formato "HH:MM".
 * - `posto` � il numero del posto assegnato al veicolo all�interno del parcheggio.
 * - `piano` rappresenta il piano su cui si trova il veicolo.
 */
typedef struct {
    char targa[8];          // es: "AB123CD" � chiave primaria
    char tipo[10];          // es: "Auto", "Moto", "Furgone"
    char oraIngresso[6];    // formato: "HH:MM"
    char posto[5];              // numero del posto assegnato
    int piano;
} Veicolo;

/**
 * @struct RegistroUscita
 * @brief Struttura dati che rappresenta le informazioni relative all�uscita di un veicolo dal parcheggio.
 *
 * Questa struttura contiene i dati necessari per registrare un'uscita avvenuta,
 * utile per generare ricevute, statistiche, e per esportazioni in file CSV o simili.
 * Ogni campo � rappresentato come una stringa o un valore numerico compatibile con la stampa e il confronto.
 *
 * - `targa` rappresenta la targa del veicolo, usata come identificatore univoco.
 * - `oraIngresso` � una stringa nel formato HH:MM che indica l�orario di entrata.
 * - `oraUscita` � una stringa nel formato HH:MM che indica l�orario di uscita.
 * - `tariffa` rappresenta il costo totale calcolato in base alla permanenza e alla tariffa oraria.
 */
typedef struct {
    char targa[8];
    char oraIngresso[6];
    char oraUscita[6];
    float tariffa;
} RegistroUscita;

/**
 * @brief Costruisce e restituisce una struttura Veicolo a partire da una riga CSV.
 *
 * Questa funzione � l�unico punto del programma autorizzato a conoscere la struttura interna del tipo
 * astratto `Veicolo`. Riceve una riga CSV in formato testuale e si occupa di:
 * - eseguire il parsing dei singoli campi
 * - validare rigorosamente i dati secondo il dominio dell�applicazione
 * - popolare in sicurezza la struttura `Veicolo` (programmazione difensiva)
 *
 * Il formato atteso per la riga CSV �:
 *
 * ```
 * targa,tipo,oraIngresso,posto,piano
 * ```
 *
 * Dove:
 * - **targa**: stringa di 7 caratteri alfanumerici (es: `"AB123CD"`)
 * - **tipo**: uno tra `"Auto"`, `"Moto"`, `"Furgone"`
 * - **oraIngresso**: stringa nel formato orario `"HH:MM"` (es: `"08:45"`)
 * - **posto**: codice alfanumerico da 2 a 4 caratteri che rappresenta il posto (es: `"B13"`)
 * - **piano**: numero intero compreso tra 0 e 4 (in stringa)
 *
 * In caso di errore in uno qualsiasi dei campi, la funzione restituisce una struct vuota e imposta `*esito = 0`.
 *
 * @param[in]  rigaCSV Puntatore a una stringa contenente una riga CSV da parsare.
 * @param[out] esito   Puntatore a intero che sar� posto a 1 se la costruzione ha successo, 0 altrimenti.
 *
 * @return Struct `Veicolo` correttamente popolata in caso di parsing riuscito, oppure una struct vuota
 *         (tutti campi a zero) se la riga � malformata o invalida.
 *
 * @warning Questa funzione assume che la riga sia ben formattata nel numero di campi. In caso di pi�
 *          di 5 campi (es. CSV corrotto), i campi in eccesso verranno ignorati, mentre in caso di meno
 *          di 5 campi il parsing fallir�.
 *
 * @note Questa funzione � pensata per essere utilizzata nei moduli I/O o nei moduli di costruzione
 *       dell'albero, i quali non devono conoscere l'implementazione interna di `Veicolo`.
 *
 * @see Veicolo, gestione file CSV, programmazione difensiva, parsing robusto.
 */

Veicolo costruisciVeicoloDaRigaCSV(const char* rigaCSV, int* esito);
/**
 * @brief Confronta due veicoli in base alla loro targa.
 *
 * @param v1 Puntatore al primo veicolo.
 * @param v2 Puntatore al secondo veicolo.
 * @return Un intero negativo se v1 < v2, positivo se v1 > v2, 0 se le targhe sono uguali.
 */
int confrontaVeicoliPerTarga(const Veicolo* v1, const Veicolo* v2);

/**
 * @brief Acquisisce da tastiera le informazioni necessarie per creare un nuovo veicolo.
 *
 * La funzione guida l'utente attraverso una serie di input interattivi per costruire
 * una struttura `Veicolo` valida. Ogni campo è soggetto a validazione rigorosa per
 * garantire la coerenza dei dati:
 *
 * - **Targa:** esattamente 7 caratteri nel formato LLNNNLL (lettere e numeri).
 * - **Tipo:** deve essere una delle stringhe: "Auto", "Moto", "Furgone".
 * - **Ora di ingresso:** formato `HH:MM`, con controllo dei valori numerici.
 * - **Posto:** deve essere nel formato A1–E55. La funzione verifica che non sia già
 *   occupato usando `postoOccupato`, in base all'albero dei veicoli esistente.
 * - **Piano:** intero compreso tra 0 e 4.
 *
 * @param[in] radice Puntatore alla radice dell'albero dei veicoli esistenti.
 *                   Serve per verificare che il posto assegnato sia libero.
 *
 * @return Una struttura `Veicolo` popolata con i valori acquisiti e validati.
 *
 * @note La funzione è interattiva e blocca l’esecuzione finché non vengono forniti
 *       dati validi per ciascun campo. Il controllo sul posto è effettuato tramite
 *       la funzione `postoOccupato`, che percorre l'albero.
 *
 * @see Veicolo, postoOccupato, formattaStringa
 */
 Veicolo acquisisciVeicoloDaTastiera(void);

/**
 * @brief Stampa i dati di un veicolo in formato leggibile.
 *
 * I dati stampati includono:
 * - Targa
 * - Tipo
 * - Orario di ingresso
 * - Posto assegnato
 * - Piano
 *
 * @param v Oggetto di tipo Veicolo da stampare.
 */
 void stampaVeicolo(Veicolo *v);

 /**
 * @brief Costruisce un oggetto `Veicolo` contenente esclusivamente il campo targa.
 *
 * Questa funzione � stata progettata appositamente per **rispettare il paradigma ADT** (Abstract Data Type)
 * imposto dal progetto. Infatti, poich� la struttura interna di `Veicolo` � opaca per i moduli esterni,
 * non � consentito accedere direttamente ai suoi membri (come `v.targa`) al di fuori del modulo
 * `managementVeicoli.c`.
 *
 * L�uso principale di questa funzione � quello di costruire un oggetto `Veicolo` "fittizio" che contenga
 * solo la targa, da utilizzare in operazioni di confronto tramite la funzione
 * `confrontaVeicoliPerTarga()`. Questo approccio permette ad altri moduli (es. `utils.c`, `strutturaDati.c`)
 * di eseguire ricerche o confronti senza violare l�incapsulamento dei dati.
 *
 * @param targa Puntatore a stringa null-terminata contenente la targa da copiare (massimo 7 caratteri).
 * @return Oggetto `Veicolo` con la sola targa inizializzata. Gli altri campi sono azzerati.
 */
 Veicolo costruisciVeicoloDaTarga(const char* targa);

 /**
 * @brief Registra l'uscita di un veicolo dal parcheggio e calcola la tariffa dovuta.
 *
 * Questa funzione si occupa di:
 * - Allocare dinamicamente una struttura `RegistroUscita`
 * - Copiare al suo interno i dati di ingresso (targa e oraIngresso) dal veicolo passato in input
 * - Richiedere all'utente l'orario di uscita in formato "HH:MM" con validazione rigorosa
 * - Calcolare la durata della sosta in minuti e convertirla in numero di "quarti d’ora"
 * - Applicare una tariffazione differenziata in base al tipo di veicolo
 * - Stampare un riepilogo completo dell’operazione
 *
 * Le tariffe applicate sono:
 * - Auto: €0.375 per ogni 15 minuti (equivalente a €1.50/h)
 * - Moto: €0.25 per ogni 15 minuti (equivalente a €1.00/h)
 * - Furgone: €0.50 per ogni 15 minuti (equivalente a €2.00/h)
 * - Altri tipi: default €0.375 per 15 minuti
 *
 * Il calcolo della durata è effettuato in minuti, e viene effettuato un arrotondamento per eccesso
 * al quarto d’ora più vicino. Esempio: 17 minuti → 2 quarti d’ora.
 *
 * @warning Se l'orario di uscita è precedente all'ingresso, la durata viene considerata invalida
 *          e la tariffa è posta a 0.0.
 *
 * @param[in] v Oggetto di tipo `Veicolo` contenente almeno i campi `targa`, `oraIngresso` e `tipo`.
 *
 * @return Puntatore a una struttura `RegistroUscita` allocata dinamicamente e popolata, oppure
 *         `NULL` in caso di errore di allocazione.
 *
 * @note L’orario di uscita viene richiesto interattivamente via `scanf` e validato sul formato e sui valori.
 * @note La funzione stampa a schermo il riepilogo dettagliato, ma non effettua operazioni su file.
 *       Il chiamante può usare il dato ritornato per persistenziare l’informazione (es. CSV, log, ecc.).
 *
 * @see Veicolo, RegistroUscita, gestione tariffe, parsing orari, programmazione difensiva.
 */
 RegistroUscita *registraUscita(Veicolo v);

/**
 * @brief Confronta i campi "posto" di due veicoli.
 *
 * @param v1 Primo veicolo.
 * @param v2 Secondo veicolo.
 * @return true se i posti coincidono (case insensitive), false altrimenti.
 */
bool confrontaPosti(const Veicolo* v1, const Veicolo* v2);

/**
 * @brief Costruisce un veicolo fittizio con solo il campo "posto" inizializzato.
 *
 * @param posto Stringa identificativa del posto (es: "a12").
 * @return Veicolo con solo il campo "posto" impostato.
 */
Veicolo costruisciVeicoloDaPosto(const char* posto);

/**
 * @brief Scrive un veicolo su file CSV.
 *
 * @param fp Puntatore al file aperto in scrittura.
 * @param v Puntatore al veicolo da scrivere.
 */
void salvaVeicoloCSV(FILE* fp, const Veicolo* v);

/**
 * @brief Restituisce il posto del veicolo come stringa.
 *
 * Funzione utile per accedere al campo targa rispettando il principio di incapsulamento.
 *
 * @param v Oggetto di tipo Veicolo.
 * @return Puntatore a stringa contenente il posto del veicolo.
 */
const char* estraiPosto(const Veicolo* v);

/**
 * @brief Determina se il veicolo specificato è un'automobile.
 *
 * @param v Puntatore al veicolo da esaminare.
 * @return true se il veicolo è un'auto, false altrimenti.
 */
bool isAuto(const Veicolo* v);

/**
 * @brief Determina se il veicolo specificato è una moto.
 *
 * @param v Puntatore al veicolo da esaminare.
 * @return true se il veicolo è una moto, false altrimenti.
 */
bool isMoto(const Veicolo* v);

/**
 * @brief Determina se il veicolo specificato è un furgone.
 *
 * @param v Puntatore al veicolo da esaminare.
 * @return true se il veicolo è un furgone, false altrimenti.
 */
bool isFurgone(const Veicolo* v);

/**
 * @brief Calcola statistiche sulle uscite registrate (guadagno totale, medio, massimo, minimo, moda e mediana).
 *
 * La funzione assume che l'array di puntatori a RegistroUscita contenga elementi validi consecutivi
 * fino a quando non si incontra un puntatore NULL.
 *
 * @param registro Array di puntatori a RegistroUscita.
 */
void calcolaStatisticheUscite(RegistroUscita* registro[]);

#endif // MANAGEMENTVEICOLI_H_INCLUDED
