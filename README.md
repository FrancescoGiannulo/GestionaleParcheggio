#  Gestionale Parcheggio Multipiano

Sistema gestionale modulare in linguaggio C per la gestione automatizzata di un parcheggio multipiano.  
Progetto sviluppato per l'esame di Laboratorio di Informatica presso l'Universita' degli Studi di Bari Aldo Moro.


## Architettura del progetto

Il progetto e' suddiviso in moduli indipendenti secondo il paradigma ADT (Abstract Data Type) e segue buone pratiche di modularizzazione, testing e programmazione difensiva.

```text
GestionaleParcheggio/
|-- main.c                      -> Entry point del programma (UI testuale)
|-- managementVeicoli.c/.h     -> ADT per la struct Veicolo
|-- StrutturaDati.c/.h         -> Albero binario di ricerca (BST) per Veicolo
|-- IOfun.c/.h                 -> I/O su file CSV (lettura/scrittura)
|-- utils.c/.h                 -> Utility (logging, stringhe, validazioni, tempo)
|-- testing.c/.h               -> Suite di test automatizzati con log JSON
|-- parcheggio.csv             -> File CSV dei veicoli in ingresso
|-- dominioVeicoli.c/.h        -> Funzioni di dominio per la struct Veicolo
|-- analisiUscite.c/.h         -> Registrazione uscite e statistiche (struct interna privata)
`-- log/                       -> Directory per i file di log
```


## Requisiti e build

- Compilatore C con supporto C11.
- Sistema POSIX o compatibile. (Note Windows: vedere sezione Portabilita').
- Build:
  - Compilazione: `make`
  - Esecuzione: `./gestionale`
  - Pulizia: `make clean`


## Flusso principale e funzioni chiave

- Import CSV -> costruzione BST quasi bilanciato:
  - Lettura righe con rilevazione automatica dell'header (riga di intestazione saltata solo se presente).
  - Parsing robusto della riga in `Veicolo` con normalizzazioni a monte:
    - Targa: sempre uppercase
    - Tipo: TitleCase (Auto, Moto, Furgone)
    - Posto: lettera uppercase, numero [1..55]
  - Ordinamento per targa, deduplica e inserimento median-first per ottenere un albero vicino al bilanciamento.
- Operazioni disponibili da menu:
  - Stampa BST (in-order, pre-order, post-order) con modalità Dettaglio o Tabellare
  - Ricerca filtrata (tipo, piano, posto, fascia oraria) con stampa tabellare
  - Aggiunta nuovo veicolo (con validazione completa)
  - Ricerca per targa
  - Registrazione uscita veicolo con conferma e calcolo tariffa
  - Modifica veicolo con conferma sul cambio posto
  - Statistiche delle uscite (totale, medio, minimo, massimo, mediana, moda)
  - Salvataggio su CSV a fine sessione (senza header, ordine casuale tramite shuffle)

### Novità UI/UX
- Conferme: prompt per eliminazioni (uscite) e per cambio posto durante la modifica
- Stampa tabellare: colonne allineate per visite e ricerche


## Modello dati (ADT Veicolo)

- Invarianti garantiti dal modulo `managementVeicoli`:
  - `targa`: 7 caratteri alfanumerici, sempre uppercase
  - `tipo`: una tra {Auto, Moto, Furgone} (TitleCase)
  - `oraIngresso`: formato HH:MM
  - `posto`: lettera A-E (uppercase) + numero 1..55
  - `piano`: intero compreso tra 0..4
- Accesso ai campi esclusivamente tramite funzioni pubbliche (getTarga, getEntry, estraiPosto, isAuto/isMoto/isFurgone, salvaVeicoloCSV, ...).  
  Nessun modulo esterno deve accedere ai campi della struct direttamente.


## CSV di input

- Riga dati accettata (senza header):
  ```csv
  AB123CD,Auto,08:15,A13,1
  ```
- Se il file contiene un header (es. `targa,tipo,oraIngresso,posto,piano`), viene rilevato e ignorato automaticamente.
- Righe malformate sono ignorate e segnalate su stderr; targhe duplicate sono deduplicate prima dell'inserimento nel BST.


## Registrazione uscite e tariffe

- Alla registrazione di un'uscita, il sistema richiede un orario di uscita valido (successivo all'ingresso), calcola la durata e applica la tariffa a quarti d'ora:
  - Auto: 0.50 EUR per quarto d'ora
  - Moto: 0.25 EUR per quarto d'ora
  - Furgone: 0.375 EUR per quarto d'ora
- Riepilogo a schermo e memorizzazione su registro interno per statistiche.


## Salvataggio su CSV

- Il salvataggio a fine sessione avviene su file `parcheggio.csv` senza intestazione.
- Strategia sicura: scrittura su file temporaneo e rinomina finale; ordine delle righe casuale tramite shuffle.


## Logging

- I test e alcune operazioni scrivono log JSON-compatibili in `./log/log_YYYY_MM_DD_HH_MM_SS.log`.
- Esempio di riga di log:
  ```json
  { "severity": "INFO", "timestamp": "2025_09_01_11_08_51", "message": "TEST N 3 Completato con successo per funzione contaVeicoli_testing()" }
  ```


## Testing

- Esecuzione automatica (consigliato):
  - `make test`
    - Compila con macro `RUN_TESTS_AT_START` e avvia i test all'esecuzione.
    - I test sono silenziosi: l'output su stdout/stderr è temporaneamente disabilitato, resta il path del log.
- Esecuzione al run-time (senza ricompilare):
  - `RUN_TESTS=1 ./gestionale`
- Esecuzione di default (senza test):
  - `./gestionale`

Copertura test principale:
- Lettura/scrittura CSV con gestione header e righe vuote
- Costruzione BST (ordinamento, deduplica, inserimento median-first)
- Inserimenti, ricerche (per targa), visite e conteggi per tipologia
- Verifica posto occupato (case-insensitive)
- Validazioni dominio e normalizzazioni (targa, tipo, orari, posto, piano)
- Eliminazione nodi (0/1/2 figli) con successore in-order
- Raccolta veicoli e salvataggio CSV di test
- Utility: shuffle, durata ingresso→uscita, confronti case-insensitive

I test scrivono log JSON-compatibili in `./log/log_YYYY_MM_DD_HH_MM_SS.log` e possono creare/rimuovere
file temporanei (`test_output.csv`, `tmp_out.csv`, `tmp_io_test.csv`, `tmp_dedup.csv`).

## Note di design

- Separazione dei moduli rigorosa (ADT): nessun accesso diretto ai campi di `Veicolo` fuori da `managementVeicoli`.
- Normalizzazioni e validazioni a monte, per garantire confronti coerenti e deduplica affidabile.
- Costruzione BST con strategia median-first per minimizzare l'altezza iniziale; inserimenti successivi non sono bilanciati (possibile evoluzione: AVL/RB-tree).
- CSV robusto: header opzionale rilevato, righe vuote ignorate, newline rimossi.


## TODO

- [ ] API non interattive per ricerca/eliminazione per targa (es. cercaPerTarga, eliminaPerTarga)
- [ ] Scrittura CSV atomica cross-platform (gestione differenze Windows)
- [ ] Estendere test con casi limite su parsing e tariffe
- [ ] Documentazione Doxygen: esempi d'uso per le API principali

## Documentazione (Doxygen)

Genera la documentazione HTML e LaTeX a partire dai commenti Doxygen presenti nel codice:

```bash
doxygen Doxyfile
```

Punti salienti documentati:
- ADT `Veicolo` e accessor/setter in `managementVeicoli.h`
- Struttura `Nodo` e operazioni BST in `StrutturaDati.h/.c` (con nuovi accessor `getSinistra`/`getDestra`)
- Funzioni I/O su CSV (`IOfun.h/.c`)
- Suite di test (`testing.c/.h`) con helper macro riutilizzabili per asserzioni
- Esecuzione condizionata dei test (`RUN_TESTS_AT_START` o env `RUN_TESTS=1`)


## Esempi di utilizzo (CLI)

## Ricerca filtrata (esempio rapido)

Esegue una visita filtrata scegliendo i criteri desiderati; stampa i risultati in forma tabellare.

```text
===== Menu =====
1. Visualizza veicoli presenti
...
Scelta: 1
Seleziona modalita' di visita:
1. Visita in-order
2. Visita pre-order
3. Visita post-order
4. Ricerca filtrata
Scelta: 4

=== Ricerca filtrata ===
Vuoi filtrare per tipo (s/n)? s
Inserisci tipo (Auto/Moto/Furgone): Auto
Vuoi filtrare per piano (s/n)? s
Inserisci piano (0-4): 1
Vuoi filtrare per posto (s/n)? n
Vuoi filtrare per intervallo orario ingresso (s/n)? n

Targa    Tipo     Ora    Posto  Piano
------   ----     ----   -----  -----
AB123CD  Auto     08:15  A13    1
CD456EF  Auto     09:40  A02    1
Totale: 2
```

### Screenshot testuale del menu

```text
===== Menu =====
1. Visualizza veicoli presenti
2. Registra nuovo veicolo
3. Registra uscita veicolo
4. Cerca veicolo
5. Visualizza statistiche sessione
6. Esci (salva le modifiche)
7. Effettua test (Consigliato)
8. Esci senza salvare
9. Modifica veicolo gia' presente
Scelta: _
```

### Sessione di esempio (ricerca, inserimento, salvataggio)

```text
$ ./gestionale
Benvenuto nel programma gestionale parcheggio multipiano.
Albero di gestione costruito con successo.

===== Menu =====
1. Visualizza veicoli presenti
2. Registra nuovo veicolo
3. Registra uscita veicolo
4. Cerca veicolo
5. Visualizza statistiche sessione
6. Esci (salva le modifiche)
7. Effettua test (Consigliato)
8. Esci senza salvare
9. Modifica veicolo gia' presente
Scelta: 4
Inserisci la targa da cercare: AB123CD
Nessun veicolo trovato con la targa "AB123CD".

===== Menu =====
Scelta: 2
Inserisci la targa (formato LLNNNLL, es. AB123CD): AB123CD
Inserisci il tipo di veicolo (Auto, Moto, Furgone): Auto
Inserisci l'orario di ingresso (formato HH:MM): 08:15
Inserisci il numero del posto (es. A12): A13
Inserisci il piano (intero da 0 a 4): 1
Veicolo inserito correttamente:
Targa:           AB123CD
Tipo:            Auto
Ora ingresso:    08:15
Posto assegnato: A13
Piano:           1

===== Menu =====
Scelta: 4
Inserisci la targa da cercare: AB123CD
Veicolo trovato:
Targa:           AB123CD
Tipo:            Auto
Ora ingresso:    08:15
Posto assegnato: A13
Piano:           1

===== Menu =====
Scelta: 6
Uscita dal programma. Salvataggio in corso...
```

### Sessione di esempio (uscita veicolo e statistiche)

```text
===== Menu =====
Scelta: 3
Inserisci la targa da cercare: AB123CD
--- Riepilogo Uscita Veicolo ---
Targa:          AB123CD
Tipo veicolo:   Auto
Ingresso:       08:15
Uscita:         10:05
Durata: 110 minuti (8 quarti d'ora)
Tariffa:        EUR4.00
-------------------------------

===== Menu =====
Scelta: 5
Statistiche Uscite:
Numero uscite: 1
Guadagno totale: 4.00
Guadagno medio: 4.00
Guadagno massimo: 4.00
Guadagno minimo: 4.00
Mediana tariffe: 4.00
Moda tariffe: 4.00 (frequenza 1)
```
