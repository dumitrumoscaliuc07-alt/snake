# SnakeGame — Laboratorul 06

**Autor:** Dumitru Moscaliuc

**An:** 2026

## Descrierea proiectului

SnakeGame este o versiune de consolă a jocului Snake, scrisă în C++17. Proiectul separă poziția, tabla, mărul, șarpele, desenarea și motorul jocului în clase și module proprii. Clasele de date sunt construite în biblioteci statice, iar scorurile maxime sunt citite și scrise ca JSON folosind [nlohmann/json 3.12.0](https://github.com/nlohmann/json/releases/tag/v3.12.0). Makefile descarcă antetul oficial la prima construire; versiunea, suma de control și licența sunt documentate în `third_party/nlohmann_json`.

## Regulile jocului

- Șarpele se deplasează automat. Schimbă direcția apăsând `W`, `A`, `S` sau `D` fără Enter.
- Mănâncă mărul (`*`) pentru a obține un punct și a crește șarpele.
- Jocul se încheie dacă șarpele lovește marginea tablei sau propriul corp.
- Apasă `Q` pentru a ieși.
- Cele mai bune zece scoruri distincte sunt păstrate în `scores.json`.

## Dependențe

- Visual Studio Code, recomandat ca mediu de dezvoltare
- GNU C++17 (MinGW-w64 pe Windows)
- GNU Make
- utilitarul `ar`, inclus în distribuția MinGW-w64
- `curl`, pentru descărcarea antetului JSON la prima construire
- Doxygen, opțional, pentru generarea documentației HTML
- [nlohmann/json 3.12.0](https://github.com/nlohmann/json/releases/tag/v3.12.0), utilizată sub licența MIT

## Construirea și rularea

Din directorul proiectului, rulează:

```sh
make clean
make
./Snake.exe
```

În Windows, din terminalul MinGW, rulează `mingw32-make clean` și `mingw32-make`, apoi pornește `Snake.exe`. Dacă distribuția MinGW folosește numele `make`, poți rula comenzile `make clean` și `make`. Build-ul creează bibliotecile statice `libpoint.a`, `libapple.a`, `libboard.a`, `libsnake.a` și `libscore_storage.a` în `build/lib`, apoi le leagă în executabil. Comanda `clean` șterge fișierele generate.

Pentru a genera documentația API, rulează `doxygen Doxyfile`; rezultatul apare în `docs/html`.

