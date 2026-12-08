#include <cstdio>
#include <algorithm>
using namespace std;

static const int BUF = 1 << 23;
static char buf[BUF];
static int bl = 0, bp = 0;
static inline int gc(){
    if (bp == bl) { bl = (int)fread(buf, 1, BUF, stdin); bp = 0; if (bl <= 0) return -1; }
    return buf[bp++];
}
static inline int ri(){
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static const int MAXN = 1000005;
#define POSBITS 21
#define POSMASK ((1LL << POSBITS) - 1)
static long long keys[2 * MAXN];   /* (value << 21) | eventPos */
static int vid[2 * MAXN];          /* eventPos -> compressed id */
static char ec[MAXN];              /* e of each constraint */
static int fa[2 * MAXN];

static inline int find(int x){
    while (fa[x] != x) { fa[x] = fa[fa[x]]; x = fa[x]; }
    return x;
}

int main(){
    int t = ri();
    if (t < 0) return 0;
    while (t--) {
        int n = ri();
        int m2 = 0;
        for (int k = 0; k < n; k++) {
            int i = ri(), j = ri(), e = ri();
            keys[m2] = ((long long)i << POSBITS) | (long long)m2; m2++;
            keys[m2] = ((long long)j << POSBITS) | (long long)m2; m2++;
            ec[k] = (char)e;
        }
        sort(keys, keys + m2);
        int id = -1;
        long long prevVal = -1;
        for (int p = 0; p < m2; p++) {
            long long v = keys[p] >> POSBITS;
            if (p == 0 || v != prevVal) { id++; prevVal = v; }
            vid[(int)(keys[p] & POSMASK)] = id;
        }
        int m = id + 1;
        for (int k = 0; k < m; k++) fa[k] = k;
        for (int k = 0; k < n; k++) {
            if (!ec[k]) continue;
            int ra = find(vid[2 * k]), rb = find(vid[2 * k + 1]);
            if (ra != rb) fa[ra] = rb;
        }
        bool ok = true;
        for (int k = 0; k < n; k++) {
            if (ec[k]) continue;
            if (find(vid[2 * k]) == find(vid[2 * k + 1])) { ok = false; break; }
        }
        printf(ok ? "YES\n" : "NO\n");
    }
    return 0;
}
