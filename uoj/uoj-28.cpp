// UOJ #28 【IOI2014】Friend
// Function-style problem: submit ONLY findSample(); the judge supplies main().
#include "friend.h"

// Process people in reverse order. In G_i (people 0..i) person i was added as
//   protocol 0 -- pendant of host[i]         (adjacent to host[i] only)
//   protocol 1 -- false twin of host[i]      (same neighbours, not adjacent)
//   protocol 2 -- true twin of host[i]       (adjacent to host[i] and its neighbours)
// Deleting i restores G_{i-1}, so every person i is absorbed into host[i].
//
// For each current person v the collapsed group of v is summarised by
//   hi[v] : best total when v is chosen (its neighbourhood is then forbidden),
//   lo[v] : best total when v is not chosen (its neighbourhood stays free).
// The group of v is a module whose members are either adjacent to every vertex of
// N(v) or to none of them, which is exactly what these two numbers need.
int findSample(int n, int confidence[], int host[], int protocol[]) {
    static long long hi[100005], lo[100005];
    for (int i = 0; i < n; ++i) {
        hi[i] = confidence[i];
        lo[i] = 0;
    }
    for (int i = n - 1; i >= 1; --i) {
        const int h = host[i];
        if (protocol[i] == 0) {
            // pendant: chosen host forbids i; a free host may also take i.
            hi[h] += lo[i];
            lo[h] += hi[i] > lo[i] ? hi[i] : lo[i];
        } else if (protocol[i] == 1) {
            // false twins: non adjacent and with identical neighbourhoods, so the
            // pair blocks the neighbourhood as soon as one of them is taken.
            const long long best = hi[i] > lo[i] ? hi[i] : lo[i];
            const long long a = hi[h] + best;
            const long long b = lo[h] + hi[i];
            hi[h] = a > b ? a : b;
            lo[h] += lo[i];
        } else {
            // true twins: adjacent, at most one of them can be taken.
            const long long a = hi[h] + lo[i];
            const long long b = lo[h] + hi[i];
            hi[h] = a > b ? a : b;
            lo[h] += lo[i];
        }
    }
    return (int)(hi[0] > lo[0] ? hi[0] : lo[0]);
}
