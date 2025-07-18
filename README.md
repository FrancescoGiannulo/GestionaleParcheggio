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
