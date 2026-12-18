#ifndef IPC_UTILS_HPP
#define IPC_UTILS_HPP

#include "common.hpp"
#include <csignal>

// Zgłoszenie błędu wywołania systemowego (perror + errno) i zakończenie procesu
[[noreturn]] void fatal_syscall(const char* context);

// Bezpieczna operacja na semaforze z obsługą EINTR i flagi przerwania
bool sem_op_retry(int semid, unsigned short sem_num, short sem_op,
                  volatile sig_atomic_t* wakeup_flag = nullptr);

// Nieblokująca operacja na semaforze (IPC_NOWAIT)
bool sem_op_nowait(int semid, unsigned short sem_num, short sem_op);

#endif // IPC_UTILS_HPP