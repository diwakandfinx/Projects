/*
    Rozwiąznie zadania "Agrest".
    Piotr Magolan
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define początkowa_długość 20

// Struktura "wektor", zawierająca tablicę - (*dane), największy index w którym jest coś wpisane - (rozmiar), na ile intów jest zaalokowana tablica - (pojemność).
typedef struct{
    int *dane;
    int pojemność;
    int rozmiar;
} wektor;

// Struktury wektor używamy do rejestrów i komórek (osobno dodatnich i ujemnych).
wektor rejestr;
wektor komórka_dodatnia;
wektor komórka_ujemna;

// Ten wektor przechowuje wskaźniki do tablic w których są zapisane liczby (instrukcje). Każdy blok kończy się liczbami 0 0.
wektor * instrukcje;
// Zmienne przechowujące rozmiar i pojemność tablicy "instrukcje"
int liczba_bloków;
int pojemność_bloków;
// Zmienne przechowujące dane na temat wejścia.
// Jeśli wczytując wejście dotariśmy do EOF: koniec_instrukcji = 1, w przeciwnym razie jest równe 0;
// Jeśli wczytaliśmy z wejścia '!' oznaczający początek inputu, koniec_wejścia = 1 (bo więcej instrukcji już nie wczytamy),
// w przeciwnym razie jest równe 0.
int koniec_instrukcji;
int koniec_wejścia;

// Funkcja która wpisuje w "wektor" na danym miejscu (index), daną liczbę (a).
// Jeśli miejsce które zapisujemy jest większe niż pojemność wektora, alokujemy tyle miejsca, ile potrzeba i wypełniamy nowe miejsca zerami (używając funkcji "memset").
void wpisz_w_wektor(wektor *v, int index, int a) {
    if (index >= (*v).pojemność) {
        int wykładnik = 1;
        while ((1 << wykładnik) * (*v).pojemność <= index) { wykładnik++; }
        (*v).dane = realloc((*v).dane, (size_t)(*v).pojemność * (size_t)(1 << wykładnik) * sizeof(int));
        memset((*v).dane + (*v).pojemność, 0, sizeof(int) * (size_t)((1 << wykładnik) - 1) * (size_t)(*v).pojemność);
        (*v).pojemność *= (1 << wykładnik);
    }
    (*v).dane[index] = a;
}

// To samo, tylko w nowo utworzonych miejscach w wektorze wpisujemy za wartość index danego miejsca. 
void wpisz_w_rejestr(int index, int a) {
    if (index >= rejestr.pojemność) {
        int wykładnik = 1;
        while ((1 << wykładnik) * rejestr.pojemność <= index) { wykładnik++; }
        rejestr.dane = realloc(rejestr.dane, (size_t)rejestr.pojemność * (size_t)(1 << wykładnik) * sizeof(int));
        int i = rejestr.pojemność;
        while (i < rejestr.pojemność * (1 << wykładnik)) {
            rejestr.dane[i] = i;
            i++;
        }
        rejestr.pojemność *= (1 << wykładnik);
    }
    rejestr.dane[index] = a;
    return;
}

// Funkcja czytająca z wektora, jeśli czytamy liczbę o indeksie większym od pojemności wektora ->
// -> wtedy wartością jest 0.
int czytaj_wektor(wektor *v, int a) {
    if (a >= (*v).pojemność) { return 0; }
    return (*v).dane[a];
}

// To samo tylko dla wekora rejestrów. Jeśli próbujemy wczytać liczbę z poza zakresu wektora,
// wtedy wartością jest ten index.
int czytaj_rejestr(int a){
    if (a >= rejestr.pojemność) { return a; }
    return rejestr.dane[a];
}

// Funkcja która inicjuje na początku programu wektory rejstrów.
void ustaw_rejestry(){
    rejestr.dane = calloc(początkowa_długość, sizeof(int));
    rejestr.pojemność = początkowa_długość;
    int i = 0;
    while (i < początkowa_długość) {
        rejestr.dane[i] = i;
        i++;
    }
    return;
}
// Funkcja która inicjuje wektory komórek dodatnich i ujemnych.
void ustaw_komórki(){
    komórka_dodatnia.dane = calloc(początkowa_długość, sizeof(int));
    komórka_dodatnia.pojemność = początkowa_długość;
    komórka_ujemna.dane = calloc(początkowa_długość, sizeof(int));
    komórka_ujemna.pojemność = początkowa_długość;
    return;
}
// Funkcja która pomija komentarz, przez pobierania z wejścia znaków, az trafi na znak nowej linii. 
// Przkazuje w wyniku 1 jeśli dotarł do EOF, 0 w przeciwnym przypadku.
bool pomiń_komentarz() {
    int znak = getchar();
    while (znak != '\n' && znak != EOF) { znak = getchar(); }
    if (znak != EOF) { return 1; }
    else { return 0; }
}

// gdy wczytał liczbę zwraca 1, inaczej zwraca 0
// jeśli doszedł do ! lub do EOF to zapisauje w *koniec_instrukcji = 1 
// (niezależnie od wczytania lub niewczytania liczby)
bool czytaj(int *a) {
    int num = 0;
    int znak = 1, poprzedni_znak = 1;
    bool done = false;
    bool pom = true;
    // faza pierwsza - znajdywanie liczby
    while (!done) {
        poprzedni_znak = znak;
        znak = getchar();
        if (znak == '!') { koniec_instrukcji = 1; return 0;}
        if (znak == EOF) { koniec_instrukcji = 1; koniec_wejścia = 1; return 0; }
        if (znak >= '0' && znak <= '9') { done = true; }
        else if(znak == '#') {
            pom = pomiń_komentarz();
            if (!pom) { koniec_instrukcji = 1; return 0; }
        }
    }
    // faza druga - czytanie liczby
    while (znak >= '0' && znak <= '9') {
        num *= 10;
        num += znak - '0';
        znak = getchar();;
    }
    if (poprzedni_znak == '-') { num *= (-1); }
    *a = num;
    if (znak == '!') { koniec_instrukcji = 1; }
    if (znak == EOF) { koniec_instrukcji = 1; koniec_wejścia = 1; }
    else if (znak == '#') {
        pom = pomiń_komentarz();
        if (!pom) { koniec_instrukcji = 1; koniec_wejścia = 1;}
    }
    return 1;
}
// Funkcja która wczytuje pojedynczy blok instrukcji do wektora, do którego wskaźnik nam przekazała funkcja "wczytywanie".
// Za blok instrukcji rozumiem ciąg liczb, że dwie ostatnie z nich to 0 i 0.
// Do wczytanie pojedynczej liczby z wejścia używa funkcji "czytaj".
void wczytaj_blok(wektor * blok) {
    blok->dane = (int *) calloc(początkowa_długość, sizeof(int));
    int i = 0, poprzedni1 = 1;
    blok->pojemność = początkowa_długość;
    int liczba = 1;
    while (koniec_instrukcji == 0 && !(i%2==0 && poprzedni1 == 0 && liczba == 0) && czytaj(&liczba)) {
        if (i >= blok->pojemność) {
            blok->dane = (int *) realloc((blok->dane), (size_t)2 * (size_t)blok->pojemność * sizeof(int));
            blok->pojemność *= 2;
        }
        wpisz_w_wektor(blok, i, liczba);
        if(i > 0){ poprzedni1 = blok->dane[i-1]; }
        i++;
    }
    blok->rozmiar = i;
    if(i == 0) {
        free(blok->dane);
        blok->dane = NULL; }
    return;
}
// Ta funkcja inicjuje tablicę wskaźników do bloków instrukcji, następnie wczytuje z wejścia bloki instrukcji (jeśli wykracza poza zaalokowaną pamięć, alokujemy nową).
// Wczytuje kolejne bloki i zapisuje adresy ich tablic, używając funkcji "wczytaj_blok", do tablicy "instrukcje".
// Kończy wczytywanie gdy dojdziemy do znaku "EOF", lub gdy zacznie się wejście (od znaku '!').
void wczytywanie() {
    instrukcje = (wektor *) calloc(początkowa_długość, sizeof(wektor));
    pojemność_bloków = początkowa_długość;
    int i = 0;
    koniec_instrukcji = 0;
    koniec_wejścia = 0;
    wczytaj_blok(&(instrukcje[0]));
    while (instrukcje[i].dane != NULL && koniec_instrukcji == 0) {
        i++;
        if (i >= pojemność_bloków) {
            instrukcje = (wektor *) realloc(instrukcje, (size_t)2 * (size_t)pojemność_bloków * sizeof(wektor));
            pojemność_bloków *= 2;
        }
        wczytaj_blok(&(instrukcje[i]));
    }
    if (instrukcje[i].dane == NULL) { liczba_bloków = i;}
    else { liczba_bloków = i+1;}
    // pamiętać o zwolnieniu pamięci na koniec
    return;
}

// Prototyp funkcji która się później pojawia, żeby kompilator widział że funkcja "wykonaj_instrukcje" istnieje.
// Jest on potrzebny ponieważ funckja "wykonaj_funkcje", owywołuje funkcję "wykonuj_podprogram", a on wywołuje ją.
void wykonaj_instrukcje(int a, int b);

// Ta funkcja wykonuje blok instrukcji o numerze "numer" -
// czyta instrukcje z odpowiedniego wektora bloku i przekazuje kolejne dwie liczby do funckji która 
// wykonuje pojedyncze instrukcje. Wykonuje także "optymalizację ogonową" - sprawdza czy przedostatnia para liczb
// odpowiada instrukcji wykonania innego podprogramu. Jeśli tak - oddaje numer bloku instrukcji, który powinien się wywołać,
// wtedy funkcja która wywołała ją, wywoła funkcję o numerze który oodała nasza, przez co nie wywołujemy bez sensu kolejnej zagnieżdżonej funkcji.
int wykonuj_podprogram(int numer) {
    numer--;                                                                   //adresujemy instrukcje od zera
    for (int i = 0; i < instrukcje[numer].rozmiar / 2; i++) {
        int a, b;
        a = instrukcje[numer].dane[2 * i];
        b = instrukcje[numer].dane[2 * i + 1];
        if (i == instrukcje[numer].rozmiar / 2 - 2 && a > 0 && b > 0) {
            if (czytaj_rejestr(a) > 0) { return b; }                           // optymalizacja ogonowa
        }
        if(a == 0 && b == 0) { return 0;}
        else { wykonaj_instrukcje(a, b); }
    }
    return 0;
}


// Ta funkcja wykonuje pojedynczą instrukcje na wartościach liczb a i b.
// Sprawdza odpowiednie warunki dotyczące odpowiednich instrukcji i je wykonuje.
void wykonaj_instrukcje(int a, int b) {
    if(a > 0 && b > 0){
        if (czytaj_rejestr(a) > 0) {
            int numer_kolejnego_podprogramu = wykonuj_podprogram(b);           // zawijanie ogonowe
            while (numer_kolejnego_podprogramu != 0) {
                numer_kolejnego_podprogramu = wykonuj_podprogram(numer_kolejnego_podprogramu);
            }
        }
    }
    else if (a < 0 && b > 0) {
        int a1 = (-1) * a;
        wpisz_w_rejestr(a1, czytaj_rejestr(a1) - czytaj_rejestr(b));
    }
    else if (a > 0 && b < 0) {
        int rejestr_b = czytaj_rejestr(b * (-1));
        if (rejestr_b >= 0) {
            wpisz_w_wektor(&komórka_dodatnia, rejestr_b, czytaj_rejestr(a));
        }
        else {
            wpisz_w_wektor(&komórka_ujemna, rejestr_b * (-1), czytaj_rejestr(a));
        }
    }
    else if (a < 0 && b < 0) {
        int rejestr_b = czytaj_rejestr(b * (-1));
        if (rejestr_b >= 0) {
            wpisz_w_rejestr(a * (-1), czytaj_wektor(&komórka_dodatnia, rejestr_b));
        }
        else {
            wpisz_w_rejestr(a * (-1), czytaj_wektor(&komórka_ujemna, (-1) * rejestr_b));
        }
    }
    else if (a > 0 && b == 0) {
        int zawartość_rejestru = czytaj_rejestr(a);
        int znak = zawartość_rejestru;
        printf("%c",znak);
    }
    else if (a < 0 && b == 0) {
        if (koniec_wejścia == 0) { 
            int znak = getchar();
            if (znak == EOF) { koniec_wejścia = 1;}
            else {
                int liczba_od_znaku = znak;
                wpisz_w_rejestr(a * (-1), liczba_od_znaku);
            }
        }
        if (koniec_wejścia == 1) {
            wpisz_w_rejestr(a * (-1), -1);
        }
    }
    else if (a == 0 && b > 0) {
        int liczba = czytaj_rejestr(b);
        printf("%d", liczba);
    }
    else if (a == 0 && b < 0) {
        if (koniec_wejścia == 0) { 
            int liczba;
            if (scanf("%d", &liczba) != -1) { wpisz_w_rejestr(b * (-1), liczba); }
            else {
                wpisz_w_rejestr(b * (-1), -1);
                koniec_wejścia = 1;
            }
        }
        else if (koniec_wejścia == 1) {
            wpisz_w_rejestr(b * (-1), -1);
        }
    }
    return;
}


// W funkcji "main" na początek inicjujemy rejestry komórki, wczytujemy bloki instrukcji, następnie
// używając optymalizacji ogonowej wykonujemy główny podprogram, oraz podprogram które zostaną na końcu głównego podprogramu wywołane.
int main(void){
    ustaw_rejestry();
    ustaw_komórki();
    wczytywanie();
    int kolejny_program = liczba_bloków;
    while (kolejny_program != 0) {                                              // "optymalizacja ogonowa"
        kolejny_program = wykonuj_podprogram(kolejny_program);
    }
    free(rejestr.dane);                                                        // Zwalniamy pamięć komórek, rejestrów i bloków instrukcji
    free(komórka_dodatnia.dane);
    free(komórka_ujemna.dane);
    int i=0;
    while(i < liczba_bloków){
        free(instrukcje[i].dane);
        i++;
    }
    free(instrukcje);
    return 0;
}