#include "ipc_utils.hpp"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <sys/sem.h>
#include <unistd.h>

[[noreturn]] void fatal_syscall(const char* context) {
    int saved_errno = errno;
    std::fprintf(stderr, "[BŁĄD SYSTEMOWY] (PID=%d, errno=%d): ", getpid(), saved_errno);
    errno = saved_errno;
    std::perror(context);
    std::exit(EXIT_FAILURE);
}

bool sem_op_retry(int semid, unsigned short sem_num, short sem_op,
                  volatile sig_atomic_t* wakeup_flag) {
    struct sembuf op {};
    op.sem_num = sem_num;
    op.sem_op  = sem_op;
    op.sem_flg = 0;

    while (true) {
        if (semop(semid, &op, 1) == 0) {
            return true;
        }
        if (errno == EINTR) {
            if (wakeup_flag != nullptr && *wakeup_flag != 0) {
                return false;
            }
            continue;
        }
        if (errno == EIDRM || errno == EINVAL) {
            // Zestaw semaforów został usunięty przy zamykaniu symulacji
            return false;
        }
        fatal_syscall("semop");
    }
}

bool sem_op_nowait(int semid, unsigned short sem_num, short sem_op) {
    struct sembuf op {};
    op.sem_num = sem_num;
    op.sem_op  = sem_op;
    op.sem_flg = IPC_NOWAIT;

    while (true) {
        if (semop(semid, &op, 1) == 0) {
            return true;
        }
        if (errno == EINTR) {
            continue;
        }
        if (errno == EAGAIN || errno == EIDRM || errno == EINVAL) {
            return false;
        }
        fatal_syscall("semop (IPC_NOWAIT)");
    }
}