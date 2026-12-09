// ============================================================================
// Zadanie: Wczytywanie rekordu danych (struct) z pliku TXT i zapis do innego pliku
// Standard: C++17 / C++20 (kompilacja: g++ -std=c++20 rekord_danych_plik.cpp -o program)
// Autor: Material szkoleniowy (styl dokumentacji INF.04)
// ============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

// Struktura reprezentujaca typowy rekord danych / metryke (np. wezel / kanal danych).
// Przechowuje identyfikator tekstowy, licznik calkowity, wartosc srednia (double)
// oraz flage stanu logicznego.
struct RekordDanych {
    string identyfikator = "unknown";
    int liczbaProbek = 0;
    double wartoscSrednia = 0.0;
    bool poprawny = false;
};

// Parsuje pojedyncza linie w formacie "klucz=wartosc" i wypelnia odpowiednie
// pole struktury 'rekord'. Zwraca true, jesli linia byla poprawnym wpisem.
bool przetworzLinie(const string& linia, RekordDanych& rekord) {
    // Pomijamy puste linie oraz komentarze zaczynajace sie od '#'
    if (linia.empty() || linia[0] == '#') {
        return false;
    }

    size_t pozycjaRownosci = linia.find('=');
    if (pozycjaRownosci == string::npos) {
        return false;
    }

    string klucz = linia.substr(0, pozycjaRownosci);
    string wartosc = linia.substr(pozycjaRownosci + 1);

    if (klucz == "identyfikator") {
        rekord.identyfikator = wartosc;
        return true;
    }
    if (klucz == "liczba_probek") {
        // Bezpieczna konwersja tekstu na liczbe calkowita przez strumien
        stringstream ss(wartosc);
        int tmp = 0;
        if (ss >> tmp) {
            rekord.liczbaProbek = tmp;
            return true;
        }
        return false;
    }
    if (klucz == "wartosc_srednia") {
        // Bezpieczna konwersja tekstu na liczbe zmiennoprzecinkowa
        stringstream ss(wartosc);
        double tmp = 0.0;
        if (ss >> tmp) {
            rekord.wartoscSrednia = tmp;
            return true;
        }
        return false;
    }
    if (klucz == "poprawny") {
        if (wartosc == "1" || wartosc == "true") {
            rekord.poprawny = true;
            return true;
        }
        if (wartosc == "0" || wartosc == "false") {
            rekord.poprawny = false;
            return true;
        }
        return false;
    }

    return false;
}

// Wczytuje dane struktury z pliku tekstowego o podanej nazwie (w biezacym katalogu).
// Zwraca true, jesli plik udalo sie otworzyc i odczytac.
bool wczytajRekordZPliku(const string& nazwaPliku, RekordDanych& rekord) {
    ifstream plikWejsciowy(nazwaPliku);

    // Weryfikacja, czy strumien wejsciowy zostal poprawnie otwarty
    if (!plikWejsciowy.is_open()) {
        cerr << "Blad: Nie mozna otworzyc pliku wejsciowego: " << nazwaPliku << '\n';
        return false;
    }

    string linia;
    while (getline(plikWejsciowy, linia)) {
        // Usuwamy ewentualny znak powrotu karetki '\r' (np. przy plikach z Windowsa)
        if (!linia.empty() && linia.back() == '\r') {
            linia.pop_back();
        }
        przetworzLinie(linia, rekord);
    }

    return true;
}

// Zapisuje zawartosc struktury do nowego pliku tekstowego w formacie klucz=wartosc.
// Zwraca true, jesli zapis zakonczyl sie bez bledow strumienia.
bool zapiszRekordDoPliku(const string& nazwaPliku, const RekordDanych& rekord) {
    ofstream plikWyjsciowy(nazwaPliku);

    if (!plikWyjsciowy.is_open()) {
        cerr << "Blad: Nie mozna utworzyc/otworzyc pliku wyjsciowego: " << nazwaPliku << '\n';
        return false;
    }

    plikWyjsciowy << "# Wyeksportowany rekord danych (struktura RekordDanych)\n";
    plikWyjsciowy << "identyfikator=" << rekord.identyfikator << '\n';
    plikWyjsciowy << "liczba_probek=" << rekord.liczbaProbek << '\n';
    plikWyjsciowy << "wartosc_srednia=" << rekord.wartoscSrednia << '\n';
    plikWyjsciowy << "poprawny=" << (rekord.poprawny ? "true" : "false") << '\n';

    if (!plikWyjsciowy.good()) {
        cerr << "Blad podczas zapisywania danych do pliku: " << nazwaPliku << '\n';
        return false;
    }

    return true;
}

// Wyswietla aktualny stan pol struktury na standardowym wyjsciu.
void wypiszRekord(const RekordDanych& rekord) {
    cout << "Identyfikator: " << rekord.identyfikator << '\n'
         << "Liczba probek: " << rekord.liczbaProbek << '\n'
         << "Wartosc srednia: " << rekord.wartoscSrednia << '\n'
         << "Poprawny: " << (rekord.poprawny ? "tak" : "nie") << '\n';
}

int main() {
    const string plikWejsciowy = "dane.txt";
    const string plikWyjsciowy = "eksport.txt";

    RekordDanych rekord;

    // 1. Wczytanie rekordu z pliku w tym samym katalogu
    if (!wczytajRekordZPliku(plikWejsciowy, rekord)) {
        cout << "Uruchamiam program z wartosciami domyslnymi struktury.\n";
    }

    cout << "--- Rekord wczytany z pliku ---\n";
    wypiszRekord(rekord);

    // 2. Aktualizacja pol rekordu przed eksportem do nowego pliku
    rekord.liczbaProbek += 10;
    rekord.wartoscSrednia = (rekord.wartoscSrednia + 42.5) / 2.0;
    rekord.poprawny = (rekord.liczbaProbek > 0);

    cout << "\n--- Rekord po aktualizacji ---\n";
    wypiszRekord(rekord);

    // 3. Zapis zmodyfikowanej struktury do drugiego pliku tekstowego
    if (zapiszRekordDoPliku(plikWyjsciowy, rekord)) {
        cout << "\nDane zostaly zapisane do pliku: " << plikWyjsciowy << '\n';
    }

    return 0;
}
