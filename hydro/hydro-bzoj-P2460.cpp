// BZOJ P2460 [BeiJing2011] Yuan Su (Elements) - Hydro pid bzoj-P2460
// Linear matroid greedy: sort items by magic value descending, try to insert
// each element number into a XOR linear basis (64 bit); if the insertion makes
// the set independent, take the item and add its magic value.
// Correctness: independent sets of vectors form a matroid, and the greedy that
// scans decreasing weights and keeps an element whenever it stays independent
// yields a maximum weight independent set.
// Complexity: O(n log n + n * 62) time, O(62) memory.
#include <cstdio>
#include <algorithm>
using namespace std;

struct Item {
    unsigned long long num;
    int magic;
};

static bool cmpMagicDesc(const Item &a, const Item &b) {
    return a.magic > b.magic;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static Item a[1005];
    for (int i = 0; i < n; i++) {
        unsigned long long x;
        int m;
        if (scanf("%llu %d", &x, &m) != 2) return 0;
        a[i].num = x;
        a[i].magic = m;
    }
    sort(a, a + n, cmpMagicDesc);
    unsigned long long basis[64];
    for (int b = 0; b < 64; b++) basis[b] = 0ULL;
    int ans = 0;
    for (int i = 0; i < n; i++) {
        unsigned long long x = a[i].num;
        for (int b = 62; b >= 0; b--) {
            if (((x >> b) & 1ULL) == 0) continue;
            if (basis[b] == 0ULL) {
                basis[b] = x;
                ans += a[i].magic;
                break;
            }
            x ^= basis[b];
        }
    }
    printf("%d\n", ans);
    return 0;
}
