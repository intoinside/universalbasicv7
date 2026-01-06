# Progetto: Interprete BASIC 7.0 Cross-Platform (Retro-Oriented)

## 1. Obiettivo del progetto

Realizzare un interprete BASIC 7.0 ispirato al **Commodore BASIC 7.0**, progettato per essere:

- Cross-platform
- Portabile su sistemi moderni e retro
- Architetturalmente modulare
- Estendibile nel tempo

Nella prima fase il progetto **non include** funzionalità strettamente legate all’hardware  
(es. `PEEK`, `POKE`, `SYS`).

---

## 2. Filosofia generale

Il progetto adotta una **architettura ibrida a layer**, in cui:

- Il core del linguaggio BASIC è indipendente dalla piattaforma
- Le interazioni con l’ambiente sono demandate a un livello di astrazione
- Ogni piattaforma implementa il proprio backend
- Il core non contiene codice dipendente dall’hardware o dall’OS

Questo approccio consente portabilità, manutenibilità ed estensione graduale.

---

## 3. Architettura generale

+----------------------------------+
| BASIC Core |
+----------------------------------+
| Platform Abstraction Layer (PAL) |
+----------------------------------+
| Platform-specific Backend |
+----------------------------------+

---

## 4. BASIC Core (livello comune)

### 4.1 Responsabilità

Il BASIC Core deve:

- Implementare il linguaggio BASIC 7.0 (subset iniziale)
- Gestire programmi a linee numerate
- Interpretare ed eseguire le istruzioni
- Gestire variabili, stack e flusso di controllo
- Comunicare **esclusivamente** tramite la PAL

Il BASIC Core **non deve conoscere**:
- hardware
- indirizzi di memoria
- sistema operativo
- dispositivi di I/O reali

---

### 4.2 Funzionalità supportate (fase iniziale)

#### Gestione programma
- Inserimento, modifica e cancellazione di linee
- `LIST`
- `RUN`
- `NEW`
- `RENUMBER` (Tipico del 7.0)

#### Istruzioni BASIC
- Strutture base: `LET`, `PRINT`, `INPUT`, `GOTO`, `GOSUB`, `RETURN`, `END`, `STOP`, `REM`
- Dati: `DATA`, `READ`, `RESTORE`
- Controllo avanzato (BASIC 7.0):
  - `IF ... THEN ... ELSE`
  - `FOR ... NEXT`
  - `DO ... LOOP` / `WHILE` / `UNTIL` / `EXIT`
  - `ON ... GOTO / GOSUB`

#### Operatori
- **Matematici**: `+`, `-`, `*`, `/`, `^` (potenza)
- **Relazionali**: `=`, `<>`, `<`, `>`, `<=`, `>=`
- **Logici**: `AND`, `OR`, `NOT`

#### Funzioni Integrate
- **Matematiche**: `ABS`, `INT`, `RND`, `SQR`, `SIN`, `COS`, `TAN`, `ATN`, `LOG`, `EXP`
- **Stringa**: `LEN`, `STR$`, `VAL`, `ASC`, `CHR$`, `LEFT$`, `MID$`, `RIGHT$`
- **Varie**: `FRE`, `POS`, `TAB`, `SPC`

#### Tipi di dato
- Numeri: `double` (IEEE 754) per garantire precisione e range.
- Stringhe: Lunghezza variabile (massimo 255 caratteri per compatibilità retro, o dinamiche nel core).
- Variabili di sistema: `TI`, `TI$` (Time), `ST` (Status).

---

### 4.3 Componenti interni del BASIC Core

- **Tokenizer / Lexer**:
  - Trasforma il comando testuale in token (codici numerici) per velocizzare l'esecuzione.
  - Case-insensitive (converte tutto in uppercase tranne le stringhe tra virgolette).
- **Parser / Executor**:
  - Esecuzione immediata o differita (linee numerate).
  - Gestione stack strutturato per `FOR`, `GOSUB` e `DO/LOOP`.
- **Runtime**:
  - **Symbol Table**: Gestione efficiente di variabili semplici e array.
  - **String Pool**: Gestione dinamica della memoria per le stringhe.
  - **Error Handler**: Meccanismo interno per intercettare e segnalare errori di sintassi o runtime.

---

## 5. Platform Abstraction Layer (PAL)

### 5.1 Ruolo

La PAL è l’unico punto di contatto tra il BASIC Core e l’ambiente esterno.

Il BASIC Core:
- chiama funzioni della PAL
- non implementa direttamente I/O o servizi di sistema

---

### 5.2 Interfaccia concettuale della PAL (C)

```c
typedef struct {
    // I/O Testuale
    void (*print)(const char *s);
    void (*newline)(void);
    int  (*get_char)(void);
    char *(*input_line)(void);
    void (*clear_screen)(void);

    // Sistema & Tempo
    long (*get_ticks)(void);      // Per TI e TI$
    void (*delay)(long ms);
    
    // Gestione Memoria (opzionale se non si usa heap standard)
    void *(*malloc)(size_t size);
    void (*free)(void *ptr);

    // Gestione Errori di Piattaforma
    void (*fatal_error)(const char *msg);
} basic_pal_t;
```

### 5.3 Servizi forniti (fase iniziale)

- Output testuale standard e pulizia schermo.
- Input interattivo con editing base della riga.
- Supporto al cronometraggio (Timer).
- Astrazione dell'allocazione per facilitare il porting su sistemi senza OS.

---

## 6. Gestione Errori

Il BASIC Core deve gestire i seguenti tipi di errore, riportando la linea in cui si sono verificati:

- **Syntax Error**: Keyword malscritta o parametri errati.
- **Type Mismatch**: Operazione non consentita tra numeri e stringhe.
- **Out of Data**: `READ` eseguita senza più `DATA` disponibili.
- **Division by Zero**: Autocomprensivo.
- **Illegal Quantity**: Parametro fuori range per una funzione.
- **Redim'd Array**: Tentativo di ridimensionare un array già esistente.
- **Out of Memory**: Mancanza di spazio per variabili, stringhe o stack.

## 7. Platform-specific Backend

### 7.1 Scopo

Ogni backend:

- Implementa la PAL
- Gestisce l’I/O reale
- Adatta il comportamento all’ambiente
- Non contiene logica BASIC

### 7.2 Esempi di piattaforme target

- Linux / macOS (stdio)
- Windows (console)
- MS-DOS
- AmigaOS
- Atari ST
- CP/M
- Sistemi bare metal con I/O minimale

## 8. Evoluzione futura (fuori scope iniziale)

- PEEK, POKE
- Memoria virtuale 64 KB
- SYS
- LOAD, SAVE
- Floating point Commodore a 5 byte
- Grafica e suono
- Compatibilità binaria token C64

## 9. Linguaggio di implementazione

- C (C89 / C99)

### 9.1 Motivazioni:

- Massima portabilità
- Supporto su architetture retro
- Controllo diretto della memoria
- Nessuna dipendenza pesante

## 10. Principi di progettazione

- Separazione netta delle responsabilità
- Nessuna dipendenza circolare
- Estendibilità incrementale
- Compatibilità prima della completezza
- Chiarezza prima delle prestazioni

## 11. Stato del progetto

Fase: Design iniziale

Obiettivo: Interprete BASIC funzionante su console testuale

Focus: architettura e core linguistico

## 12. Nota finale
Questo progetto non è un emulatore C128, ma un interprete BASIC
retro-compatibile ispirato al BASIC 7.0, progettato per vivere su
piattaforme diverse mantenendo lo spirito originale del linguaggio.
