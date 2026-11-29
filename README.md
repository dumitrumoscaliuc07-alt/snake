# SnakeGame — Laboratorul 04

Proiectul dezvoltă jocul Snake în C++ prin clase separate pentru poziție, tablă, măr, șarpe, desenare și motorul jocului. Această etapă folosește containere STL, fluxuri, `std::string`, `std::unique_ptr` și algoritmi STL. Scorurile sunt păstrate în `scores.txt`.

## Reguli și comenzi

- Controlează șarpele cu `W`, `A`, `S`, `D`, apoi apasă Enter.
- Mănâncă mărul (`*`) pentru a crește scorul și lungimea șarpelui.
- Jocul se termină când șarpele lovește marginea sau propriul corp.
- Apasă `Q` pentru a ieși.

## Construire și rulare

Necesită GNU Make și un compilator GNU C++17 (MinGW-w64 pe Windows).

```sh
make clean
make
./Snake.exe
```

Pe Windows, execută `Snake.exe` din PowerShell sau Command Prompt.
