// Magic: bucket pairs by the decimal length of xor; binary trie counts pairs with xor < 10^d
#include <cstdio>
#include <cstring>

static const int MAXNODE = 3000005;
static const int MAXN = 50005;

static int ch[MAXNODE][2];
static int sub[MAXNODE];
static int nodes = 1;
static unsigned long long a[MAXN];
static int n;

static void insert(unsigned long long v) {
    int p = 0;
    for (int b = 59; b >= 0; --b) {
        int c = (int)((v >> b) & 1ULL);
        if (!ch[p][c]) ch[p][c] = nodes++;
        p = ch[p][c];
        ++sub[p];
    }
}

/* ordered pairs (x,y), x==y included, with x xor y < lim */
static unsigned long long countLess(unsigned long long lim) {
    if (lim == 0) return 0;
    if (lim > (1ULL << 60)) return (unsigned long long)n * n;
    unsigned long long res = 0;
    for (int i = 0; i < n; ++i) {
        unsigned long long v = a[i];
        int p = 0;
        for (int b = 59; b >= 0; --b) {
            int vb = (int)((v >> b) & 1ULL);
            if ((lim >> b) & 1ULL) {
                int same = ch[p][vb];
                if (same) res += sub[same];
                int diff = ch[p][vb ^ 1];
                if (!diff) { p = -1; break; }
                p = diff;
            } else {
                int same = ch[p][vb];
                if (!same) { p = -1; break; }
                p = same;
            }
        }
    }
    return res;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        scanf("%llu", &a[i]);
        insert(a[i]);
    }
    unsigned long long pw = 1, prev = countLess(1), ans = 0;
    for (int d = 1; d <= 19; ++d) {
        pw *= 10;
        unsigned long long cur = countLess(pw);
        ans += (unsigned long long)d * ((cur - prev) >> 1);
        prev = cur;
    }
    printf("%llu\n", ans);
    return 0;
}
