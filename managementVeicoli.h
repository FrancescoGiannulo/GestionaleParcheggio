#ifndef MANAGEMENTVEICOLI_H_INCLUDED
#define MANAGEMENTVEICOLI_H_INCLUDED

/**
 * @struct Veicolo
 * @brief Struttura dati che rappresenta un veicolo attualmente presente nel parcheggio.
 *
 * Questa struttura contiene tutte le informazioni rilevanti relative a un veicolo che ha effettuato
 * l’ingresso nel parcheggio. È utilizzata come nodo informativo nell’architettura ad albero binario (BST),
 * dove la chiave primaria per il confronto tra nodi è la targa.
 *
 * I dati memorizzati sono sufficienti per tracciare posizione, tipo e orario d'ingresso del veicolo.
 *
 * - `targa` è l’identificatore univoco del veicolo, usato come chiave primaria nel BST.
 * - `tipo` rappresenta la tipologia del veicolo (es. “Auto”, “Moto”, “Furgone”).
 * - `oraIngresso` indica l’orario in cui il veicolo è entrato, nel formato "HH:MM".
 * - `posto` è il numero del posto assegnato al veicolo all’interno del parcheggio.
 * - `piano` rappresenta il piano su cui si trova il veicolo.
 */
typedef struct {
    char targa[8];          // es: "AB123CD" – chiave primaria
    char tipo[10];          // es: "Auto", "Moto", "Furgone"
    char oraIngresso[6];    // formato: "HH:MM"
    char posto[5];              // numero del posto assegnato
    int piano;
} Veicolo;

/**
 * @struct RegistroUscita
 * @brief Struttura dati che rappresenta le informazioni relative all’uscita di un veicolo dal parcheggio.
 *
 * Questa struttura contiene i dati necessari per registrare un'uscita avvenuta,
 * utile per generare ricevute, statistiche, e per esportazioni in file CSV o simili.
 * Ogni campo è rappresentato come una stringa o un valore numerico compatibile con la stampa e il confronto.
 *
 * - `targa` rappresenta la targa del veicolo, usata come identificatore univoco.
 * - `oraIngresso` è una stringa nel formato HH:MM che indica l’orario di entrata.
 * - `oraUscita` è una stringa nel formato HH:MM che indica l’orario di uscita.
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
 * Questa funzione è l’unico punto del programma autorizzato a conoscere la struttura interna del tipo
 * astratto `Veicolo`. Riceve una riga CSV in formato testuale e si occupa di:
 * - eseguire il parsing dei singoli campi
 * - validare rigorosamente i dati secondo il dominio dell’applicazione
 * - popolare in sicurezza la struttura `Veicolo` (programmazione difensiva)
 *
 * Il formato atteso per la riga CSV è:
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
 * @param[out] esito   Puntatore a intero che sarà posto a 1 se la costruzione ha successo, 0 altrimenti.
 *
 * @return Struct `Veicolo` correttamente popolata in caso di parsing riuscito, oppure una struct vuota
 *         (tutti campi a zero) se la riga è malformata o invalida.
 *
 * @warning Questa funzione assume che la riga sia ben formattata nel numero di campi. In caso di più
 *          di 5 campi (es. CSV corrotto), i campi in eccesso verranno ignorati, mentre in caso di meno
 *          di 5 campi il parsing fallirà.
 *
 * @note Questa funzione è pensata per essere utilizzata nei moduli I/O o nei moduli di costruzione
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
 * @brief Acquisisce in modo difensivo un veicolo da tastiera, con validazioni inline.
 *
 * La funzione guida l'utente nell'inserimento dei campi e verifica:
 * - Targa: esattamente 7 caratteri nel formato LLNNNLL
 * - Tipo: solo "Auto", "Moto", "Furgone"
 * - Ora: nel formato HH:MM con valori validi
 * - Posto: una lettera seguita da numero tra 1 e 55 (max 4 caratteri)
 * - Piano: intero tra 0 e 4
 *
 * @return Oggetto Veicolo costruito correttamente.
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
 * Questa funzione è stata progettata appositamente per **rispettare il paradigma ADT** (Abstract Data Type)
 * imposto dal progetto. Infatti, poiché la struttura interna di `Veicolo` è opaca per i moduli esterni,
 * non è consentito accedere direttamente ai suoi membri (come `v.targa`) al di fuori del modulo
 * `managementVeicoli.c`.
 *
 * L’uso principale di questa funzione è quello di costruire un oggetto `Veicolo` "fittizio" che contenga
 * solo la targa, da utilizzare in operazioni di confronto tramite la funzione
 * `confrontaVeicoliPerTarga()`. Questo approccio permette ad altri moduli (es. `utils.c`, `strutturaDati.c`)
 * di eseguire ricerche o confronti senza violare l’incapsulamento dei dati.
 *
 * @param targa Puntatore a stringa null-terminata contenente la targa da copiare (massimo 7 caratteri).
 * @return Oggetto `Veicolo` con la sola targa inizializzata. Gli altri campi sono azzerati.
 */
 Veicolo costruisciVeicoloDaTarga(const char* targa);
#endif // MANAGEMENTVEICOLI_H_INCLUDED
