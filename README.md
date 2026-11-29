# SnakeGame — Laboratorul 05

Proiectul dezvoltă jocul Snake în C++ prin clase separate pentru poziție, tablă, măr, șarpe, desenare și motorul jocului. Această etapă construiește biblioteci statice pentru clasele de date și folosește biblioteca externă [nlohmann/json 3.12.0](https://github.com/nlohmann/json/releases/tag/v3.12.0) pentru păstrarea scorurilor în `scores.json`. Makefile descarcă antetul oficial la prima construire; versiunea, suma de control și licența sunt documentate în `third_party/nlohmann_json`.

## Reguli și comenzi

- Controlează șarpele cu `W`, `A`, `S`, `D`, apoi apasă Enter.
- Mănâncă mărul (`*`) pentru a crește scorul și lungimea șarpelui.
- Jocul se termină când șarpele lovește marginea sau propriul corp.
- Apasă `Q` pentru a ieși.

## Construire și rulare

Necesită GNU Make, GNU C++17 (MinGW-w64 pe Windows), utilitarul `ar` din aceeași distribuție și `curl` pentru descărcarea dependenței JSON la prima construire.

```sh
make clean
make
./Snake.exe
```

Pe Windows, execută `Snake.exe` din PowerShell sau Command Prompt.

`make` compilează bibliotecile statice `libpoint.a`, `libapple.a`, `libboard.a`, `libsnake.a` și `libscore_storage.a` în `build/lib`, apoi le leagă în aplicație. `make clean` elimină fișierele generate.
