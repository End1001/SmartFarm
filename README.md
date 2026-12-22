# SmartFarm

Applicazione C++20 single-thread per la simulazione e il monitoraggio di un'azienda agricola intelligente.

## Architettura

Il codice sorgente in `src/` è suddiviso in 5 moduli senza dipendenze circolari:

- `model`: entità di dominio, interfacce pure e pattern architetturali (nessuna dipendenza da librerie esterne).
- `engine`: ciclo di simulazione a tick, valutazione delle regole, gestione eventi/avvisi e diagnostica.
- `persistence`: serializzazione/deserializzazione JSON e autenticazione tramite SHA-256 con salt.
- `ui`: interfaccia grafica 2D, pannelli di stato e gestione input con SFML 2.6.
- `app`: punto di ingresso (`src/app/main.cpp`) e collegamenti tra i moduli.

I test unitari sono organizzati in `tests/` con Catch2 v2 (`tests/main.cpp` contiene `CATCH_CONFIG_MAIN`).

## Prerequisiti

- Compilatore C++20 (`g++` da MSYS2 UCRT64, `clang++` o MSVC)
- CMake >= 3.16
- Ninja
- SFML 2.6 (se non presente localmente, `CMakeLists.txt` scarica automaticamente SFML 2.6.2 via `FetchContent`)

Librerie header-only già incluse nel repository (`include/`):

- `nlohmann/json` (`include/nlohmann/json.hpp`)
- `picosha2` (`include/picosha2/picosha2.h`)
- `Catch2 v2` (`include/catch2/catch.hpp`)

## Build, Esecuzione e Test

Configurazione con Ninja e GCC (con CMake 4.x aggiungere `-DCMAKE_POLICY_VERSION_MINIMUM=3.5` se richiesto da `FetchContent` su SFML 2.6.2):

```powershell
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=g++
```

Compilazione dell'applicazione e dei test:

```powershell
cmake --build build --target SmartFarm test_persistence SmartFarmTests
```

Esecuzione:

```powershell
.\build\SmartFarm.exe
.\build\test_persistence.exe
.\build\SmartFarmTests.exe
ctest --test-dir build --output-on-failure
```
