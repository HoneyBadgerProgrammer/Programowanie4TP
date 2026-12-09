# Wczytywanie rekordu danych (`struct`) z pliku TXT i eksport do innego pliku (C++ / INF.04)

Zadanie z programowania w języku **C++**, przedstawiające odczyt danych do struktury `RekordDanych` z pliku tekstowego (`dane.txt`) znajdującego się w tym samym katalogu, modyfikację jej pól w pamięci oraz zapis wyniku do osobnego pliku (`eksport.txt`).

Kod przygotowano z czytelnymi komentarzami i obsługą błędów wejścia/wyjścia zgodnie ze standardem dokumentacji **INF.04**.

---

## Opis działania programu

* **Struktura danych (`struct RekordDanych`)** — przechowuje pola: `identyfikator` (`std::string`), `liczbaProbek` (`int`), `wartoscSrednia` (`double`) oraz `poprawny` (`bool`), zainicjowane wartościami domyślnymi.
* **Odczyt i parsowanie (`wczytajRekordZPliku`, `przetworzLinie`)** — otwiera plik `dane.txt` (`std::ifstream`), pomija puste wiersze oraz linie komentarza (`#`), dzieli wpis po znaku `=` i konwertuje wartości liczbowe z użyciem `std::stringstream`.
* **Przetwarzanie rekordu** — aktualizuje licznik próbek, przelicza wartość średnią oraz weryfikuje flagę poprawności rekordu przed zapisem.
* **Eksport do pliku (`zapiszRekordDoPliku`)** — zapisuje zaktualizowaną strukturę w formacie `klucz=wartosc` do pliku `eksport.txt` (`std::ofstream`).

---

## Struktura katalogu

```text
.
├── rekord_danych_plik.cpp   # Kod zrodlowy programu z komentarzami i testami w main()
├── dane.txt                 # Plik wejsciowy z danymi (w tym samym folderze)
├── eksport.txt              # Plik wyjsciowy tworzony podczas pracy programu
└── README.md                # Dokumentacja zadania
