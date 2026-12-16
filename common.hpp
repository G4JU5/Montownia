#ifndef COMMON_HPP
#define COMMON_HPP

// Ścieżki i identyfikatory IPC
constexpr const char* IPC_KEY_PATH    = ".";
constexpr int         IPC_PROJ_ID     = 'M';
constexpr const char* STATE_FILE_PATH = "magazyn_stan.dat";
constexpr const char* LOG_FILE_PATH   = "symulacja.log";

// Limity techniczne buforów i procesów
constexpr int MAX_BELT_CAPACITY   = 1024;
constexpr int MAX_TOTAL_PROCESSES = 250;

// Jednostki magazynowe podzespołów P1..P4
constexpr int SIZE_P1 = 1;
constexpr int SIZE_P2 = 2;
constexpr int SIZE_P3 = 3;
constexpr int SIZE_P4 = 3;

// Masy gotowych wyrobów na taśmie (S1 = 1+2+3 = 6, S2 = 2+3+3 = 8)
constexpr int MASS_PRODUCT_S1 = 6;
constexpr int MASS_PRODUCT_S2 = 8;

// Indeksy semaforów w zestawie System V
enum SemIndex : unsigned short {
    SEM_MUTEX      = 0, // Muteks chroniący pamięć dzieloną (init: 1)
    SEM_LOG        = 1, // Muteks chroniący zapis do pliku logów (init: 1)
    SEM_WAREHOUSE  = 2, // Oczekiwanie dostawców na miejsce w magazynie (init: 0)
    SEM_PARTS_S1   = 3, // Oczekiwanie stanowiska S1 na komplet P1+P2+P3 (init: 0)
    SEM_PARTS_S2   = 4, // Oczekiwanie stanowiska S2 na komplet P2+P3+P4 (init: 0)
    SEM_BELT_SPACE = 5, // Oczekiwanie pracowników na miejsce/udźwig taśmy (init: 0)
    SEM_RAMP       = 6, // Wyłączny dostęp jednej ciężarówki do rampy (init: 1)
    SEM_BELT_ITEMS = 7, // Oczekiwanie ciężarówki na wyrób lub polecenie_4 (init: 0)
    SEM_COUNT      = 8
};

#endif // COMMON_HPP