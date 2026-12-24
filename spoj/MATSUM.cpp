#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int BUFSZ = 1 << 20;
static char inbuf[BUFSZ];
static int inpos = 0, inlen = 0;
static inline int gc() {
    if (inpos >= inlen) {
        inlen = (int)fread(inbuf, 1, BUFSZ, stdin);
        inpos = 0;
        if (inlen <= 0) return EOF;
    }
    return inbuf[inpos++];
}
static bool readToken(char* s, int maxlen) {
    int c = gc();
    while (c != EOF && c <= ' ') c = gc();
    if (c == EOF) return false;
    int n = 0;
    while (c > ' ') {
        if (n + 1 < maxlen) s[n++] = (char)c;
        c = gc();
    }
    s[n] = 0;
    return true;
}
static bool readInt(int& out) {
    int c = gc();
    while (c != EOF && c <= ' ') c = gc();
    if (c == EOF) return false;
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = v * sign;
    return true;
}
int main() {
    int t;
    if (!readInt(t)) return 0;
    string out;
    out.reserve(1 << 20);
    char cmd[16];
    for (int tc = 0; tc < t; ++tc) {
        int N;
        readInt(N);
        int S = N + 1;
        vector<ll> bit((size_t)S * S, 0);
        vector<int> cur((size_t)N * N, 0);
        while (readToken(cmd, 16)) {
            if (cmd[0] == 'E') break;
            if (cmd[1] == 'E') { // SET x y num
                int x, y, num;
                readInt(x); readInt(y); readInt(num);
                size_t id = (size_t)x * N + y;
                ll delta = (ll)num - cur[id];
                cur[id] = num;
                for (int i = x + 1; i <= N; i += i & -i) {
                    ll* row = &bit[(size_t)i * S];
                    for (int j = y + 1; j <= N; j += j & -j) row[j] += delta;
                }
            } else { // SUM x1 y1 x2 y2
                int x1, y1, x2, y2;
                readInt(x1); readInt(y1); readInt(x2); readInt(y2);
                ll res = 0;
                int xs[2] = {x2 + 1, x1};
                int ys[2] = {y2 + 1, y1};
                for (int a = 0; a < 2; ++a)
                    for (int b = 0; b < 2; ++b) {
                        ll s = 0;
                        for (int i = xs[a]; i > 0; i -= i & -i) {
                            ll* row = &bit[(size_t)i * S];
                            for (int j = ys[b]; j > 0; j -= j & -j) s += row[j];
                        }
                        if (a == b) res += s; else res -= s;
                    }
                char buf[32];
                int len = sprintf(buf, "%lld\n", res);
                out.append(buf, len);
                if (out.size() >= (1u << 20)) { fwrite(out.data(), 1, out.size(), stdout); out.clear(); }
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
