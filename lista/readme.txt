# Lista jednokierunkowa na strukturze (`struct`) — odwracanie i usuwanie (C++ / INF.04)

Repozytorium zawiera zadanie z programowania w języku **C++**, polegające na implementacji listy jednokierunkowej opartej na strukturze `struct` wraz z operacjami odwracania listy w miejscu oraz bezpiecznego usuwania wszystkich jej elementów z pamięci.

Kod został przygotowany w czytelnym standardzie komentarzy i dokumentacji zgodnym z wymaganiami egzaminu zawodowego **INF.04**.

---

## Zakres funkcjonalny programu

* **Reprezentacja węzła (`struct Wezel`)** — przechowuje wartość całkowitą (`int wartosc`) oraz wskaźnik na kolejny element listy (`Wezel* nastepny`).
* **Dodawanie elementów**:
* `dodajNaPoczatek(Wezel*& glowa, int wartosc)` — wstawia nowy węzeł na początek listy w czasie $O(1)$.
* `dodajNaKoniec(Wezel*& glowa, int wartosc)` — wstawia nowy węzeł na koniec listy w czasie $O(n)$.


* **Wyświetlanie listy (`wyswietlListe`)** — wypisuje zawartość kolejnych węzłów lub komunikat dla listy pustej.
* **Odwracanie listy (`odwrocListe`)** — odwraca kolejność elementów w miejscu przy użyciu trzech wskaźników (`poprzedni`, `biezacy`, `nastepny`) w czasie $O(n)$ i pamięci $O(1)$.
* **Usuwanie listy (`usunListe`)** — przechodzi przez wszystkie węzły, zwalnia przydzieloną pamięć operatorem `delete` i ustawia wskaźnik `glowa` na `nullptr` (ochrona przed wiszącym wskaźnikiem).

---

## Struktura plików

```text
.
├── lista_struct.cpp   # Kod źródłowy zadania z komentarzami i testami w main()
└── README.md          # Dokumentacja zadania

```

---

## Kompilacja i uruchomienie

Wymagany kompilator wspierający standard **C++17** lub **C++20** (np. `g++`):

```bash
g++ -std=c++20 lista_struct.cpp -o lista
./lista

```

### Przykładowe wyjście programu

```text
Lista poczatkowa: 5 -> 10 -> 20 -> 30
Lista po odwroceniu: 30 -> 20 -> 10 -> 5
Lista po usunieciu: [pusta lista]
Odwrocona pusta lista: [pusta lista]

```

---

## Kluczowe założenia projektowe (INF.04)

* **Referencja do wskaźnika (`Wezel*& glowa`)** — funkcje modyfikujące początek listy (`dodajNaPoczatek`, `odwrocListe`, `usunListe`) przyjmują `glowa` przez referencję, dzięki czemu zmiana adresu pierwszego węzła jest widoczna poza funkcją.
* **Zarządzanie pamięcią dynamiczną** — każdy węzeł utworzony operatorem `new` jest zwalniany odpowiadającym mu wywołaniem `delete` w funkcji `usunListe`.
* **Obsługa przypadków brzegowych** — funkcje poprawnie obsługują listę pustą (`glowa == nullptr`) oraz listę jednoelementową.
