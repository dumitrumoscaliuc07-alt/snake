# Snake

## Descrierea proiectului

Snake este un joc clasic realizat în limbajul C++ și destinat rulării în consolă.

Jucătorul controlează o șarpelui care se deplasează pe teren și trebuie să mănânce hrana. Pentru fiecare hrană consumată, lungimea șarpelui și scorul cresc.

## Regulile jocului

- Șarpele se deplasează pe terenul de joc.
- Controlul se realizează cu tastele W, A, S și D.
- W - deplasare în sus.
- S - deplasare în jos.
- A - deplasare la stânga.
- D - deplasare la dreapta.
- Pentru fiecare hrană consumată se primește un punct.
- Dacă șarpele lovește marginea terenului, jocul se termină.
- Scopul jocului este obținerea unui scor cât mai mare.

## Structuri de date

### Position

Structura `Position` memorează poziția unui element pe terenul de joc.

- `x` - coordonata orizontală.
- `y` - coordonata verticală.

### Direction

Enumerarea `Direction` stabilește direcția de deplasare a șarpelui:

- `Up` - sus
- `Down` - jos
- `Left` - stânga
- `Right` - dreapta

### std::deque<Position>

Containerul `std::deque<Position>` este utilizat pentru memorarea segmentelor șarpelui.

Acesta permite adăugarea rapidă a unui nou cap și eliminarea segmentului din coadă.

## Componentele proiectului

- `GameEngine.hpp` - definește structurile și elementele principale ale motorului jocului.
- `Renderer.hpp` - definește componenta responsabilă de afișarea jocului.
- `Listener.hpp` - definește componenta responsabilă de preluarea comenzilor utilizatorului.
- `main.cpp` - conține punctul de pornire al aplicației.

## Tehnologii utilizate

- C++
- Visual Studio 2022
- Git
- GitHub