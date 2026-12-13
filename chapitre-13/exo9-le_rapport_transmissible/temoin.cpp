#include "NKThreading/NkMutex.h"
#include "NKThreading/NkSemaphore.h"
#include "NKThreading/NkThreadPool.h"
#include <cstdio>

using nkentseu::threading::NkMutex;
using nkentseu::threading::NkScopedLockMutex;
using nkentseu::threading::NkSemaphore;
using nkentseu::threading::NkThreadPool;

static void Essai(bool basseDabord) {
    NkThreadPool pool(1);
    NkSemaphore pret(0), feu(0);
    NkMutex mtx;
    const char *ordre[2] = {"", ""};
    int idx = 0;
    auto push = [&](const char *nom) {
        NkScopedLockMutex l(mtx);
        if (idx < 2) ordre[idx++] = nom;
    };
    pool.Enqueue([&]() { (void)pret.Release(); feu.Acquire(); });
    pret.Acquire();
    if (basseDabord) {
        pool.EnqueuePriority([&]() { push("basse"); }, -2);
        pool.EnqueuePriority([&]() { push("haute"); }, +2);
    } else {
        pool.EnqueuePriority([&]() { push("haute"); }, +2);
        pool.EnqueuePriority([&]() { push("basse"); }, -2);
    }
    (void)feu.Release();
    pool.Join();
    const bool ok = (ordre[0][0] == 'h' && ordre[1][0] == 'b');
    std::printf("%s soumise en premier : obtenu %s puis %s, attendu haute puis basse %s\n",
                basseDabord ? "basse" : "haute", ordre[0], ordre[1], ok ? "OK" : "ECHEC");
}

int main() {
    Essai(true);
    Essai(false);
    return 0;
}
