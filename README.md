# 🚗 Gestionale Parcheggio Multipiano

Sistema gestionale modulare in linguaggio C per la gestione automatizzata di un parcheggio multipiano.  
Progetto sviluppato per l’esame di **Laboratorio di Informatica** presso l’Università degli Studi di Bari Aldo Moro.

---

## 🧱 Architettura del progetto

Il progetto è suddiviso in **moduli indipendenti** secondo il paradigma **ADT (Abstract Data Type)** e segue le buone pratiche di **modularizzazione, testing e programmazione difensiva**.

```plaintext
📦 GestionaleParcheggio/
├── main.c                      → Entry point del programma
├── managementVeicoli.c/.h     → ADT per la struct Veicolo e RegistroUscita
├── StrutturaDati.c/.h         → Implementazione del BST
├── IOfun.c/.h                 → Gestione I/O su file (lettura/scrittura CSV)
├── utils.c/.h                 → Funzioni ausiliarie generiche (logging, stringhe, validazioni)
├── testing.c/.h               → Suite di test automatizzati con log JSON
├── parcheggio.csv             → File CSV dei veicoli in ingresso
└── log/                       → Directory dei file di log generati
```
---

## **⚙️ Funzionalità implementate**

- ✅ Costruzione dell’albero BST a partire da file CSV
- ✅ Inserimento nuovo veicolo con validazione completa
- ✅ Registrazione uscita veicolo con calcolo tariffa
- ✅ Verifica posti occupati
- ✅ Ricerca veicolo tramite targa
- ✅ Visite dell’albero (in-order, pre-order, post-order)
- ✅ Calcolo statistiche sessione (totale, tipo, guadagni
- ✅ Salvataggio su CSV a fine sessione
- ✅ Logging automatico in formato JSON
- ✅ Suite di testing per ogni modulo

---

## **🧪 Modalità testing**

La funzione avviaTest() avvia una suite di test completi.

Ogni test:

- è numerato progressivamente (TEST N 0, TEST N 1, …)
- scrive il risultato su un file .log nella directory log/
- attiva un assert se fallisce, interrompendo l’esecuzione

> ⚠️ I file .csv devono essere presenti nella directory radice del progetto.

---
## **🧠 Progettazione e ADT**

Il progetto è realizzato secondo i principi della **separazione dei moduli**:

| **Modulo**        | **Responsabilità**                                           | **Conosce la struct** Veicolo**?** |
| ----------------- | ------------------------------------------------------------ | ---------------------------------- |
| managementVeicoli | ✅ Costruzione, confronto, stampa e modifica del tipo Veicolo | ✅ Sì (è il solo autorizzato)       |
| StrutturaDati     | ✅ Inserimento, rimozione, visita BST                         | ❌ No (usa solo funzioni pubbliche) |
| IOfun             | ✅ Lettura e scrittura su file CSV                            | ❌ No                               |
| utils             | ✅ Funzioni generiche (log, stringhe, sicurezza)              | ❌ No                               |
| main              | ✅ UI testuale, ciclo operativo, orchestrazione               | ❌ No                               |
| testing           | ✅ Suite di test con log automatico e assert                  | ✅ (indirettamente via management)  |

---
## **🧾 Esempio di riga CSV accettata**

```csv
AB123CD,Auto,08:15,A13,1
```

Formato:

- Targa: esattamente 7 caratteri alfanumerici (LLNNNLL)
- Tipo: “Auto”, “Moto”, “Furgone”
- Ora ingresso: formato “HH:MM”
- Posto: da A1 a E55
- Piano: intero 0-4

---
## TODO List

- [x] Implementare i cambiamenti del primo punto richiesti dal docente
- [ ] Completare le richieste del secondo punto
- [ ] Aggiornare la logica della funzione di calcolo statistiche e ampliarla
- [ ] Riscrivere completamente le funzioni di testing affinché siano più coerenti, complete e prive di qualsiasi warning
