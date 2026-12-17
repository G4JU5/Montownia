#ifndef COMMON_HPP
#define COMMON_HPP

#include <sys/types.h>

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

// Pojedynczy wyrób znajdujący się na taśmie FIFO
struct BeltItem {
    int station_id; // 1 (S1) lub 2 (S2)
    int mass;       // 6 lub 8
    int seq_num;    // Unikalny numer seryjny wyrobu
};

// Główna struktura w pamięci dzielonej
struct SharedState {
    // Parametry symulacji
    int P;      // Pojemność magazynu [jednostki]
    int K;      // Maksymalna liczba sztuk na taśmie
    int M;      // Maksymalny udźwig taśmy [jednostki masy]
    int L;      // Ładowność pojedynczej ciężarówki [sztuki]
    int N;      // Liczba ciężarówek we flocie
    int num_s1; // Liczba pracowników na stanowisku S1
    int num_s2; // Liczba pracowników na stanowisku S2

    // Stan magazynu
    int p1;
    int p2;
    int p3;
    int p4;

    // Bufor cykliczny FIFO taśmy transportowej
    BeltItem belt[MAX_BELT_CAPACITY];
    int belt_head;
    int belt_tail;
    int belt_count;
    int belt_weight;
    int next_product_seq;

    // Obsługa rampy załadunkowej
    pid_t truck_at_ramp_pid;
    int truck_at_ramp_loaded;
    bool  force_truck_depart; // Flaga dla polecenia_4

    // Flagi sterujące pracą wydziałów (polecenia 1, 2, 3, 5)
    bool warehouse_open;
    bool s1_open;
    bool s2_open;
    bool emergency_abort;

    // Liczniki aktywnych procesów
    int active_suppliers;
    int active_s1_workers;
    int active_s2_workers;
    int active_trucks;

    // Statystyki końcowe
    int total_delivered_parts[4];
    int total_produced_s1;
    int total_produced_s2;
    int total_shipped_items;
    int total_truck_trips;
};

// Komunikat przesyłany przez kolejkę komunikatów System V
struct IpcMessage {
    long mtype;      // Typ komunikatu (np. 1 = raport audytowy do Dyrektora)
    pid_t sender_pid;
    char text[160];
};

// Unia wymagana przez semctl w standardzie POSIX/Linux
union semun {
    int              val;
    struct semid_ds* buf;
    unsigned short*  array;
};

// Pomocnicza funkcja obliczająca aktualną zajętość magazynu
inline int warehouse_used_units(const SharedState* s) {
    return s->p1 * SIZE_P1 + s->p2 * SIZE_P2 + s->p3 * SIZE_P3 + s->p4 * SIZE_P4;
}

#endif // COMMON_HPP