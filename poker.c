/*
Program znajdujący najlepszą rękę pokerową. Algorytm polega na:
  - zapisaniu układu za pomącą dwóch tablic (int i char) opisujących numer/figurę karty 
      jako i kolor karty jako char
  - posortowaniu kart w układzie rosnąco po wartościach (funkcą quick_sort oraz funkcją pomocniczaj partition)
  - porównianiu kolejnych układów (funkcją comp) z najlepszym dotychczasowym układem oraz zliczaniu
      ich jeśli ich wartość jest taka sama.

autor: Piotr Magolan
*/

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// funkcją która konwertuje znak numeru/figury karty na liczbę jej odpowiadającą
// Potrzebna to jest potem podczas porównywania kart oraz ich sortowania

int num(char a) {
    int an;
    if (a == 'T') { an = 10; }
    else if (a == 'J') { an = 11; }
    else if (a == 'Q') { an = 12; }
    else if (a == 'K') { an = 13; }
    else if (a == 'A') { an = 14; }
    else an = a - '0';
    return an;
}

// Tutaj dwie funkcje która zamieniają dwie liczby/znaki miejscami.
// Potrzebne one są do funkcji sortującej.

void swap_int(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
    return;
}

void swap_char(char *a, char *b) {
    char t = *a;
    *a = *b;
    *b = t;
    return;
}

// Podobne funkcje pomocnicze, które z kolei zamieniają całe tablice miejscami.
void swap_arr_int(int a[], int b[], int n) {
    for (int i = 0; i < n; i++) {
        swap_int(&a[i], &b[i]);
    }
    return;
}
void swap_arr_char(char a[], char b[], int n) {
    for (int i = 0; i < n; i++) {
        swap_char(&a[i], &b[i]);
    }
    return;
}

//  Funkcja pomocnicza do funkcji sortującej: quicksort.
//  Na początku ustala określoną liczbę (pivot) równą ostatniemu elementowi części tablicy
//  którą przekazujemy do funkcji (a[low] to pierwszy element na którym wykonujemy operacje, a a[hi] - ostatni).
//  Następnie, po kolei się iterując, wszystkie elementy ostro mniejsze od pivot przenosimy na lewą część tablicy,
//  tak że na koniec elementy a[low:(i-1)] są mniejsze od pivot, a[i] = pivot, a a[(i+1):hi] są większe lub równe pivot

int partition(int a[], int low, int hi) {
    int pivot = a[hi];
    int i = low;
    for (int j = low; j <= hi; j++) {
        if (a[j] < pivot) { 
            swap_int(&a[j], &a[i]);
            i++;
        }
    }
    swap_int(&a[i], &a[hi]);
    return i;
}

//  Funkcja quicksort rekurencyjnie sortuje przedział tablicy a[low:hi].
//  Na początu na zadanym przedziale wykonujemy funkcję partition, dzieląc przediał na liczby większe od a[hi],
//  i większe od a[hi] (z a[hi] w środku). Następnie dla tych dwóch przedziałów wykonujemy rekurencję quicksort.
//  na koniec gdy wywołamy quicksort na przedziale o niedodatniej liczbie elementów, funkcja kończy rekurencję. 
//  Wynikiem jest posortowana tablica.

void quicksort(int a[], int low, int hi) {
    if (low >= hi) { return; }
    int k = partition(a, low, hi);
    quicksort(a, low, k-1);
    quicksort(a, k+1, hi);
    return;
}

// Poniżej jest zdefiniowanych 9 funkcji (is_układ) sprawdzających czy dane karty tworząc dany układ.
// Następnie zwracają liczbę. Zwracają 0 gdy nie tworzą tego układu, a gdy tworzą zwracają liczbę,
// odpowiadającą wartości tego układu, tak aby można było porównać tymi liczbami dwie ręce o tych samych układach.
// Jeśli dwie ręcę przy danej funkcji dostają te same liczby - to oznacza że byłby w grze poker remis tych dwóch rąk.
// W przeciwnym wypadku ręką z większą liczbą ma mocniejszy układ. 

// W tej funkcji dajemy wartośc ręki bez żadnego układu, mnożąc kolejne wartości kart (posortowane) razy 15.
int wysoka_karta(int n[]) {
    int wynik = 0;
    for (int i = 4; i >= 0; i--) {
        wynik = wynik * 15 + n[i];
    }
    return wynik;
}
// Tutaj spradzamy czy kolejne karty są coraz większe (oraz rozważamy przypadek gdy As jest najmniejszą kartą w stricie).
int is_strit(int n[]) {
    int strit = 0;
    if (n[3] == n[2] + 1 && n[2] == n[1] + 1 && n[1] == n[0] + 1) {
        if (n[4] == n[3] + 1) { strit = n[4]; }
        else if (n[4] == 14 && n[0] == 2) { strit = n[3];}
    }
    return strit;
}
// Funkcja sprawdzająca czy wszystkie karty mają ten sam kolor.
int is_kolor(int n[], char c[]) {
    bool kolor = true;
    for (int i = 1; i < 5; i++) {
        if (c[i] != c[i-1]) { kolor = false; }
    }
    if (!kolor) { return 0; }
    return wysoka_karta(n);
}

// Funkcja sprawdzająca czy ręka jest i stritem i kolorem.
int is_poker(int n[], char c[]) {
    if (is_strit(n) && is_kolor(n, c)) { return is_strit(n); }
    else { return 0; }
}

// Funkcja która srawdza czy są 4 karty które są równe wartościami.
int is_kareta(int n[]) {
    bool kareta = false;
    if (n[1] == n[2] && n[1] == n[3]) {
        if (n[0] == n[1] || n[4] == n[1]) { kareta = true; }
    }
    if (kareta) { return n[1]; }
    return 0;
}


// Funkcja sprawdzająca czy 2 największe karty i 3 najmniejsze są równe, lub 3 największe i 2 najmniejsze są równe.
int is_full(int n[]) {
    int full = 0;
    if (n[0] == n[1] && n[3] == n[4]) {
        if (n[2] == n[1]) { full = 15 * n[2] + n[3]; }
        if (n[2] == n[3]) { full = 15 * n[2] + n[1]; }
    }
    return full;
}



// Funkcja która srawdza czy jest wśród kart 3 które są równe wartościami.
int is_trojka(int n[]) {
    int trojka = 0;
    if (n[0] == n[1] && n[1] == n[2]) { trojka = 225 * n[0] + 15 * n[4] + n[3]; }
    else if (n[1] == n[2] && n[2] == n[3]) { trojka = 225 * n[1] + 15 * n[4] + n[0]; }
    else if (n[2] == n[3] && n[3] == n[4]) { trojka = 225 * n[2] + 15 * n[1] + n[0]; }
    return trojka;
}
// Funkcja która srawdza czy jest wśród kart dwie pary które są równe wartościami.
int is_dwie_pary(int n[]) {
    int dwie_pary = 0;
    if (n[0] == n[1]) {
        if (n[2] == n[3]) { dwie_pary = 225 * n[2] + 15 * n[0] + n[4]; }
        else if(n[3] == n[4]) { dwie_pary = 225 * n[3] + 15 * n[0] + n[2]; }
    }
    else if (n[1] == n[2] && n[3] == n[4]) { dwie_pary = 225 * n[3] + 15 * n[1] + n[0]; }
    return dwie_pary;
}
// Funkcja która srawdza czy jest wśród kart 2 które są równe wartościami.
int is_para(int n[]) {
    int para = 0;
    int j1 = 0, j2 = 0;
    for (int i = 1; i < 5; i++) {
        if (n[i] == n[i-1]) {
            j2 = i;
            j1 = i - 1;
            para = n[i];
        }
    }
    if (para != 0) {
        for (int i = 4; i >= 0; i--) {
            if (i != j1 && i != j2) {
                para = para * 15 + n[i];
            }
        }
        return para;
    }
    return 0;
}

// Funkcja pomocnicza zwracająca 1 gdy liczba jest dodatnia i 0 gdy jest ujemna.
int cmp(int a) {
    if(a > 0) { return 1; }
    else { return 0; }
}

// Funkcja porównująca dwie ręce. Sprawdza ona od najlepszego układu do najsłabszego, czy któryś z układów
// jest w nim silniejszy od drugiego (czy np. jedna ręka ma układ a duga nie ma, albo obydwie mają, ale jedna ma mocniejszy).
// Jeśli jest to zwrwacamy 1 - gdy ręka a lepsza od b, oraz 0 - gdy ręka b lepsza od a.
// Jeśli jednak na danym układzie mają remis (także gdy obydwie ręce go nie mają), sprawdzamy słabszy układ,
// aż w końcu na którymś nie będą równe, lub aż się okaże że są sobie równe, i wtedy zwrócimy -1.
int comp(int na[], char ca[], int nb[], char cb[]) {
    if (is_poker(na, ca) != is_poker(nb, cb)) { return cmp(is_poker(nb, cb) - is_poker(na, ca)); }
    if (is_kareta(na) != is_kareta(nb)) { return cmp(is_kareta(nb) - is_kareta(na)); }
    if (is_full(na) != is_full(nb)) { return cmp(is_full(nb) - is_full(na)); }
    if (is_kolor(na, ca) != is_kolor(nb, cb)) { return cmp(is_kolor(nb, cb) - is_kolor(na, ca)); }
    if (is_strit(na) != is_strit(nb)) { return cmp(is_strit(nb) - is_strit(na)); }
    if (is_trojka(na) != is_trojka(nb)) { return cmp(is_trojka(nb) - is_trojka(na)); }
    if (is_dwie_pary(na) != is_dwie_pary(nb)) { return cmp(is_dwie_pary(nb) - is_dwie_pary(na)); }
    if (is_para(na) != is_para(nb)) { return cmp(is_para(nb) - is_para(na)); }
    if (wysoka_karta(na) != wysoka_karta(nb)) { return cmp(wysoka_karta(nb) - wysoka_karta(na)); }
    else { return -1; }
}



// Funkcja wczytująca nasze dane do tablic int i char, i sortująca je. 
// Jeśli na wejściu już nie ma żadnych kart zwraca false. W przciwnym przypdaku zwraca true.

bool wczytaj(char a[11], int n[5], char c[5]) {
    if (scanf("%11s", a) == 1) {
        for (int i = 0; i < 5; i++) {
            n[i] = num(a[2 * i]);
            c[i] = a[1 + 2 * i];
        }
        quicksort(n, 0, 4);
        return true;
    }
    else { return false; }
}

// Funkcja wczytuje ręce, porównuje kolejne ręce, zapamiętuje najlapszą rękę, liczy jeśli są równe i na koniec wypisuje
// która jest namocniejsza, chyba że jest ich pare to wypisuje 0.
int best_hand() {
    char a[11], b[11], cb[5], ca[5];
    int na[5], nb[5];
    int mx = 1, j = 1, hmn = 1;
    wczytaj(a, na, ca);
    while (wczytaj(b, nb, cb)) {
        j++;
        int c = comp(na, ca, nb, cb);
        if (c == 1) {
            swap_arr_int(na, nb, 5);
            swap_arr_char(a, b, 10);
            swap_arr_char(cb, ca, 5);
            mx = j;
            hmn = 1;
        }
        else if (c == -1) { hmn++; }
    }
    if (hmn > 1) { return 0;}
    else { return mx; }
}



int main(void){
    printf("%d\n", best_hand());
    return 0;
}
