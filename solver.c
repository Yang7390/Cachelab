/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

#define PROBE(k)  ((uint32_t)((uint32_t)(k) << 20))

static int find_b(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(PROBE(0));
    while (b < 31 && cache_load((uint32_t)1 << b))
        b++;
    return b;
}

static int find_E(void)
{
    static const int cand[9] = { 1, 2, 3, 4, 5, 6, 8, 12, 16 };
    int E = 1;
    int c, i;

    for (c = 0; c < 9; c++) {
        int n = cand[c];
        int ok = 1;

        cache_flush();
        for (i = 0; i < n; i++)
            cache_load(PROBE(i));
        for (i = 0; i < n; i++) {
            if (!cache_load(PROBE(i))) {
                ok = 0;
                break;
            }
        }
        if (ok)
            E = n;
    }
    return E;
}

static int same_set(int k, int b, int E)
{
    uint32_t x = (uint32_t)1 << (b + k);
    int i, h = 0;

    cache_flush();
    for (i = 0; i < E; i++)
        cache_load(PROBE(i));
    cache_load(x);
    for (i = 0; i < E; i++)
        if (cache_load(PROBE(i)))
            h++;
    return h < E;
}

static int find_s(int b, int E)
{
    int k;

    for (k = 1; k <= 9; k++)
        if (same_set(k, b, E))
            return k;
    return 9;
}

static int find_write_allocate(void)
{
    uint32_t x = PROBE(0);

    cache_flush();
    cache_store(x);
    return cache_load(x) ? 1 : 0;
}

static int policy_trial(int E)
{
    int i, r1, r0;

    cache_flush();
    for (i = 0; i < E; i++)
        cache_load(PROBE(i));
    cache_load(PROBE(0));
    cache_load(PROBE(E));

    r1 = cache_load(PROBE(1));
    r0 = cache_load(PROBE(0));
    if (r1 == 0 && r0 == 1)
        return 1;
    if (r1 == 1 && r0 == 0)
        return 0;
    return -1;
}

static int find_policy(int E)
{
    const int T = 300;
    int t, lru = 0, fifo = 0;

    if (E <= 1)
        return POLICY_LRU;

    for (t = 0; t < T; t++) {
        int r = policy_trial(E);
        if (r == 1)
            lru++;
        else if (r == 0)
            fifo++;
    }

    if (lru + fifo < 5)
        return POLICY_RANDOM;
    if (fifo == 0)
        return POLICY_LRU;
    if (lru == 0)
        return POLICY_FIFO;
    return POLICY_RANDOM;
}

void solve(void)
{
    int b = find_b();
    int E = find_E();
    int s = find_s(b, E);
    int wa = find_write_allocate();
    int policy = find_policy(E);

    report(b, s, E, policy, wa);
}
