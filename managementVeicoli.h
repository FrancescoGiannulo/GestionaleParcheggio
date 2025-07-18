#ifndef MANAGEMENTVEICOLI_H_INCLUDED
#define MANAGEMENTVEICOLI_H_INCLUDED

typedef struct {
    char targa[8];          // es: "AB123CD" – chiave primaria
    char tipo[10];          // es: "Auto", "Moto", "Furgone"
    char oraIngresso[6];    // formato: "HH:MM"
    char posto[5];              // numero del posto assegnato
    int piano;
} Veicolo;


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

#endif // MANAGEMENTVEICOLI_H_INCLUDED
