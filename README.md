### 📌 Numerazione dei posti auto

Nel gestionale parcheggi, ogni veicolo viene assegnato a un **posto numerato** in base al piano in cui si trova.
Il **posto** è rappresentato da una stringa alfanumerica nel formato:

```
<LetteraPiano><NumeroPosto>
```

#### 🅿️ Formato
- **Lettera del piano**:
  - `A` → Piano 0 (piano terra)
  - `B` → Piano 1
  - `C` → Piano 2
  - `D` → Piano 3
  - `E` → Piano 4
- **Numero del posto**: intero da `1` a `55`, rappresenta il posto specifico su quel piano

#### ✅ Esempi
| Piano | Posti disponibili         |
|-------|---------------------------|
| 0     | A1, A2, ..., A55          |
| 1     | B1, B2, ..., B55          |
| 2     | C1, C2, ..., C55          |
| 3     | D1, D2, ..., D55          |
| 4     | E1, E2, ..., E55          |

#### 👨‍💻 Dettagli tecnici
Nel codice C, il posto viene memorizzato come stringa:
```c
char posto[5];  // Esempio: "C27", "A3"
```
Questa codifica compatta e leggibile permette un accesso diretto e una gestione semplificata all'interno del programma, oltre a rendere i file CSV facilmente interpretabili.

---

### 💰 Calcolo delle Tariffe

Il sistema calcola la tariffa di sosta al momento dell'uscita del veicolo, in base al tipo e alla durata della sosta.  
La durata è determinata come differenza tra orario di ingresso e orario di uscita, arrotondata **per eccesso al quarto d’ora** (15 minuti).

#### 📊 Tariffe applicate per tipo veicolo:
| Tipo     | Tariffa oraria | Tariffa ogni 15 minuti |
|----------|----------------|------------------------|
| Auto     | €1.50          | €0.375                 |
| Moto     | €1.00          | €0.25                  |
| Furgone  | €2.00          | €0.50                  |
| Altro    | €1.50 (default)| €0.375                 |

#### 🧠 Esempio di calcolo
- Ingresso: `08:10`  
- Uscita: `09:00`  
- Durata effettiva: 50 minuti  
- Quarti d’ora: 4 →  
  - Auto: €1.50  
  - Moto: €1.00  
  - Furgone: €2.00

La logica è implementata in modo difensivo, con validazione dell’orario di uscita e protezione contro input incoerenti (es. uscita prima dell’ingresso).