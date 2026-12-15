#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;
static const int MAXN = 2000005;
static const int HBITS = 22;
static const int HSIZE = 1 << HBITS;
static ull htab[HSIZE];
static int stk[MAXN];
static unsigned char lastc[MAXN];
static int cntState[MAXN];

static inline ull splitmix64(ull x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
int main() {
    freopen("game.in", "r", stdin);
    freopen("game.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    string s;
    cin >> s;
    memset(htab, 0, sizeof(htab));
    memset(cntState, 0, sizeof(int) * 2);
    lastc[0] = 255;
    stk[0] = 0;
    int top = 0;
    int stateCnt = 0;
    cntState[0] = 1;
    for (int i = 0; i < n && i < (int)s.size(); ++i) {
        int c = s[i] - 'a';
        int u = stk[top];
        if (u != 0 && (int)lastc[u] == c) {
            --top;
        } else {
            unsigned int k = (unsigned int)(u * 26 + c);
            ull want = ((ull)(k + 1)) << 32;
            int h = (int)(splitmix64((ull)k) & (ull)(HSIZE - 1));
            int v = -1;
            while (htab[h]) {
                if ((htab[h] >> 32) == (ull)(k + 1)) {
                    v = (int)(htab[h] & 0xffffffffULL);
                    break;
                }
                h = (h + 1) & (HSIZE - 1);
            }
            if (v < 0) {
                v = ++stateCnt;
                lastc[v] = (unsigned char)c;
                htab[h] = (((ull)(k + 1)) << 32) | (ull)v;
            }
            stk[++top] = v;
        }
        cntState[stk[top]]++;
    }
    ll ans = 0;
    for (int i = 0; i <= stateCnt; ++i) {
        ll c = cntState[i];
        ans += c * (c - 1) / 2;
    }
    cout << ans << '\n';
    return 0;
}
