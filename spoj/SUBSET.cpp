#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

static int n, half;
static long long m[24];
struct Ent { long long s; int mask; };
static Ent L[60000];
static int lc;
static unsigned int flag[1 << 15];

static void gen(int i, int end, long long sum, int mask) {
    if (i == end) { L[lc].s = sum; L[lc].mask = mask; ++lc; return; }
    gen(i + 1, end, sum, mask);
    gen(i + 1, end, sum + m[i], mask | (1 << i));
    gen(i + 1, end, sum - m[i], mask | (1 << i));
}

static bool cmpS(const Ent& a, const Ent& b) { return a.s < b.s; }

static void gen2(int i, int end, long long sum, int mask) {
    if (i == end) {
        Ent key; key.s = -sum; key.mask = 0;
        int lo = (int)(lower_bound(L, L + lc, key, cmpS) - L);
        for (int k = lo; k < lc && L[k].s == -sum; ++k) {
            int mk = L[k].mask | mask;
            flag[mk >> 5] |= (1u << (mk & 31));
        }
        return;
    }
    gen2(i + 1, end, sum, mask);
    gen2(i + 1, end, sum + m[i], mask | (1 << i));
    gen2(i + 1, end, sum - m[i], mask | (1 << i));
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%lld", &m[i]);
    half = n / 2;
    gen(0, half, 0, 0);
    sort(L, L + lc, cmpS);
    gen2(half, n, 0, 0);
    int total = 1 << n, ans = 0;
    for (int i = 1; i < total; ++i)
        if ((flag[i >> 5] >> (i & 31)) & 1u) ++ans;
    printf("%d\n", ans);
    return 0;
}
