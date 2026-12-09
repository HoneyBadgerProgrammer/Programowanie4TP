// ============================================================================
// Zadanie: Lista jednokierunkowa na strukturze (struct) - odwracanie i usuwanie
// Standard: C++17 / C++20 (kompilacja: g++ -std=c++20 lista_struct.cpp -o lista)
// Autor: Material szkoleniowy (styl dokumentacji INF.04)
// ============================================================================

#include <iostream>

using namespace std;

// Struktura reprezentujaca pojedynczy wezel listy jednokierunkowej.
// Przechowuje wartosc calkowita oraz wskaznik na kolejny wezel.
struct Wezel {
    int wartosc;
    Wezel* nastepny;

    // Konstruktor ulatwiajacy tworzenie nowego wezla z wartoscia domyslna nullptr
    explicit Wezel(int w, Wezel* n = nullptr) : wartosc(w), nastepny(n) {}
};

// Dodaje nowy element na poczatek listy (zlozonosc czasowa O(1)).
// Parametr 'glowa' przekazywany przez referencje do wskaznika, aby modyfikowac
// poczatek listy bezposrednio w funkcji wywolujacej.
void dodajNaPoczatek(Wezel*& glowa, int wartosc) {
    Wezel* nowy = new Wezel(wartosc, glowa);
    glowa = nowy;
}

// Dodaje nowy element na koniec listy (zlozonosc czasowa O(n)).
void dodajNaKoniec(Wezel*& glowa, int wartosc) {
    Wezel* nowy = new Wezel(wartosc, nullptr);

    // Jesli lista jest pusta, nowy wezel staje sie jej glowa
    if (glowa == nullptr) {
        glowa = nowy;
        return;
    }

    // Przechodzimy wskaznikiem pomocniczym do ostatniego elementu
    Wezel* biezacy = glowa;
    while (biezacy->nastepny != nullptr) {
        biezacy = biezacy->nastepny;
    }

    biezacy->nastepny = nowy;
}

// Wyswietla wszystkie elementy listy w jednej linii.
void wyswietlListe(const Wezel* glowa) {
    if (glowa == nullptr) {
        cout << "[pusta lista]\n";
        return;
    }

    const Wezel* biezacy = glowa;
    while (biezacy != nullptr) {
        cout << biezacy->wartosc;
        if (biezacy->nastepny != nullptr) {
            cout << " -> ";
        }
        biezacy = biezacy->nastepny;
    }
    cout << '\n';
}

// Odwraca kolejnosc wezlow w liscie jednokierunkowej w miejscu (bez nowej listy).
// Dziala na trzech wskaznikach: poprzedni, biezacy, nastepny (zlozonosc O(n)).
void odwrocListe(Wezel*& glowa) {
    Wezel* poprzedni = nullptr;
    Wezel* biezacy = glowa;
    Wezel* nastepny = nullptr;

    while (biezacy != nullptr) {
        // 1. Zapamietaj dalsza czesc listy, zeby nie zgubic wskaznika
        nastepny = biezacy->nastepny;

        // 2. Odwroc wskaznik biezacego wezla na element poprzedni
        biezacy->nastepny = poprzedni;

        // 3. Przesun wskazniki 'poprzedni' oraz 'biezacy' o jeden krok do przodu
        poprzedni = biezacy;
        biezacy = nastepny;
    }

    // Nowa glowa listy to ostatni przetworzony wezel ('poprzedni')
    glowa = poprzedni;
}

// Usuwa wszystkie wezly listy i zwalnia zaalokowana pamiec (operatorem delete).
// Po zakonczeniu wskaznik 'glowa' zostaje ustawiony na nullptr.
void usunListe(Wezel*& glowa) {
    Wezel* biezacy = glowa;

    while (biezacy != nullptr) {
        Wezel* doUsuniecia = biezacy;
        biezacy = biezacy->nastepny;
        delete doUsuniecia;
    }

    glowa = nullptr;
}

int main() {
    Wezel* glowa = nullptr;

    // Test 1: Dodawanie elementow na koniec i poczatek listy
    dodajNaKoniec(glowa, 10);
    dodajNaKoniec(glowa, 20);
    dodajNaKoniec(glowa, 30);
    dodajNaPoczatek(glowa, 5);

    cout << "Lista poczatkowa: ";
    wyswietlListe(glowa);

    // Test 2: Odwrocenie listy
    odwrocListe(glowa);
    cout << "Lista po odwroceniu: ";
    wyswietlListe(glowa);

    // Test 3: Usuniecie calej listy i weryfikacja stanu pustego
    usunListe(glowa);
    cout << "Lista po usunieciu: ";
    wyswietlListe(glowa);

    // Test 4: Odwrocenie pustej listy (sprawdzenie brzegowe)
    odwrocListe(glowa);
    cout << "Odwrocona pusta lista: ";
    wyswietlListe(glowa);

    return 0;
}
