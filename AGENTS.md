# AGENTS.md — Regole Condivise SmartFarm

Questo file definisce i vincoli obbligatori per tutti gli strumenti e agenti AI (Antigravity, Gemini, ChatGPT) utilizzati nello sviluppo del progetto SmartFarm.

## 1. Regola Fondamentale: Zero Commenti nel Codice
- NON inserire alcun commento (`//`, `/* */`, `#`) nel codice C++, negli header o nei file di configurazione/build generati.
- Rendi il codice leggibile tramite nomi chiari ed espliciti di classi, metodi e variabili.
- I commenti finali verranno scritti esclusivamente a mano dagli studenti in fase di revisione.

## 2. Stack Tecnico e Vincoli Rigidi
- Linguaggio: **C++20** standard senza estensioni proprietarie. Il codice deve compilare senza warning con `-Wall -Wextra -Wpedantic` (GCC/Clang) o `/W4` (MSVC).
- Librerie consentite esclusivamente:
  - `SFML 2.6` (VIETATO usare API introdotte in SFML 3.x)
  - `<nlohmann/json.hpp>`
  - `<picosha2/picosha2.h>`
  - `<catch2/catch.hpp>` (Catch2 v2, VIETATO usare sintassi Catch2 v3)
- Non aggiungere nuove librerie esterne senza approvazione esplicita.
- Concorrenza: applicazione strettamente **single-thread** (non introdurre `std::thread`, `std::async`, `std::mutex`).
- Gestione memoria: usa esclusivamente RAII e smart pointer (`std::unique_ptr`, `std::shared_ptr`). Vietato `new` / `delete` manuali.

## 3. Architettura, Confini dei Moduli e Ruolo di `main.cpp`
- Struttura moduli in `src/`:
  - `model`: entità di dominio, interfacce pure, pattern (`Observer`, `Strategy`, `Factory`).
  - `engine`: loop di simulazione a tick, valutazione regole, eventi/avvisi, simulazione guasti, cache di sistema per estrazione informazioni e visualizzazione su terminale.
  - `persistence`: serializzazione/deserializzazione JSON e autenticazione con hashing SHA-256 + salt.
  - `ui`: viewport 2D, pannelli di stato, login e gestione input con SFML 2.6.
  - `app`: `main.cpp`, wiring dei moduli e test end-to-end.
- `src/app/main.cpp` deve contenere solo l'inizializzazione, il wiring dei moduli e l'avvio dell'applicazione: nessuna classe o logica di dominio va scritta dentro `main.cpp`; ogni classe deve stare nella propria cartella di modulo.
- `src/model/` deve restare puro C++: VIETATO includere `<SFML/...>`, `<nlohmann/json.hpp>` o `<picosha2/picosha2.h>` nei file di `model`.
- Nessuna dipendenza circolare: `engine`, `persistence` e `ui` dipendono solo da `model`; solo `app` collega tutti i moduli.

## 4. Divisione del Lavoro e File Protetti
- Fabrizio: `src/engine/`, `src/persistence/`, `src/app/`, `tests/engine/`, `tests/persistence/`, `tests/app/`.
- Francesco: `src/model/`, `src/ui/`, `tests/model/`, `tests/ui/`.
- Modifica solo i file appartenenti al modulo richiesto nella sessione corrente.
- NON modificare `CMakeLists.txt` né le firme pubbliche degli header contratto in `src/model/` senza prima proporre la modifica e ricevere conferma esplicita.

## 5. Convenzioni di Stile e Naming
- Header guard: usa sempre `#pragma once` come prima riga di ogni file `.hpp`.
- Namespace principale: usa sempre `namespace smartfarm` (mai `sf`, per evitare collisioni con SFML; non usare mai `using namespace sf;`).
- Naming:
  - Classi, struct, enum: `PascalCase` (es. `SoilSensor`, `SectorStatus`).
  - Interfacce astratte pure: prefisso `I` (es. `ISensor`, `IActuator`, `IRule`, `IEventObserver`) con `virtual ~Nome() = default;`.
  - Metodi e variabili locali: `camelCase` (es. `evaluateRules`, `tickCount`).
  - Attributi privati di classe: underscore finale (es. `id_`, `status_`, `sectors_`).
  - Costanti ed enumeratori: `PascalCase` dentro `enum class` (es. `SectorStatus::Warning`).
- Metti le dichiarazioni in `.hpp` e le implementazioni non-template in `.cpp`.

## 6. Regole per Build e Test (`Catch2 v2`)
- `tests/main.cpp` è l'unico file che contiene `#define CATCH_CONFIG_MAIN`.
- VIETATO scrivere `#define CATCH_CONFIG_MAIN` nei file dentro `tests/<modulo>/`.
- Ogni `TEST_CASE` deve includere il tag del modulo (es. `[model]`, `[engine]`, `[persistence]`, `[ui]`, `[app]`).
- Per testare un modulo senza dipendere dall'implementazione di altri moduli, usa stub/mock basati sulle interfacce di `model`.

## 7. Report Esaustivo e Test di Regressione Obbligatori
- Esegui modifiche mirate e incrementali; non fare refactoring estetici su file non coinvolti dal task.
- **Test di regressione autonomi:** ogni volta che modifichi o crei un file, se l'ambiente consente l'esecuzione da terminale (es. Antigravity), devi compilare ed eseguire autonomamente i test di regressione dello scope interessato:
  - Modifica a un singolo modulo: compila ed esegui il target dedicato (es. `cmake --build build --target test_engine` e `./build/test_engine`).
  - Modifica a file condivisi o contratti in `src/model/`: compila ed esegui l'intera suite (`cmake --build build --target SmartFarmTests` e `./build/SmartFarmTests`).
  - Se l'ambiente non ha accesso al terminale (es. ChatGPT via web), dichiaralo esplicitamente e fornisci i comandi esatti da eseguire a mano.
- **Output finale esaustivo:** al termine di ogni intervento, fornisci sempre un report completo strutturato così:
  1. **File creati/modificati:** elenco completo dei percorsi toccati.
  2. **Dettaglio delle modifiche:** spiegazione completa di cosa è stato implementato o cambiato e delle scelte tecniche adottate.
  3. **Impatti e casi limite:** eventuali effetti sugli altri moduli, dipendenze o edge case da verificare manualmente.
  4. **Esito test di regressione:** comandi eseguiti, numero di test passati/falliti ed eventuali errori o warning riscontrati.

## 8. Regole Operative Git e Preparazione all'Upload
- L'agente non deve eseguire `git commit` né `git push` in autonomia, salvo richiesta esplicita dell'utente.
- Alla fine di ogni intervento (e per ogni eventuale operazione Git richiesta), l'agente deve sempre fornire in italiano una descrizione sintetica, chiara e comprensibile di ciò che è pronto per l'upload (es. proposta di messaggio commit con titolo e breve elenco puntato).
