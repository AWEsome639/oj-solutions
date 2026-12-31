#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000003LL;

long long pw(long long b, long long e, long long m) {
    b %= m; long long r = 1 % m;
    while (e > 0) { if (e & 1) r = r * b % m; b = b * b % m; e >>= 1; }
    return r;
}

int n;
string s;
int pos;

int parseExpr();

int parseAtom() {
    if (s[pos] == '!') { pos++; int v = parseAtom(); return (~v) & 0xFFFF; }
    if (s[pos] == '(') { pos++; int v = parseExpr(); pos++; /* ')' */ return v; }
    char c = s[pos++];
    int bit = 0;
    if (c == 'Z') bit = 0; else if (c == 'P') bit = 1; else if (c == 'D') bit = 2; else bit = 3;
    int m = 0;
    for (int M = 0; M < 16; M++) if ((M >> bit) & 1) m |= (1 << M);
    return m;
}

int parseExpr() {
    int v = parseAtom();
    while (pos < (int)s.size() && (s[pos] == 'v' || s[pos] == '^' || s[pos] == '\\')) {
        char op = s[pos++];
        int r = parseAtom();
        if (op == 'v') v |= r;
        else if (op == '^') v &= r;
        else v &= (~r) & 0xFFFF;
    }
    return v;
}

int main() {
    if (!(cin >> n)) return 0;
    int q; cin >> q;
    // exponent residues mod (MOD-1)
    long long e2n = pw(2, n, MOD - 1);               // 2^n
    long long e2n1 = pw(2, n - 1, MOD - 1);          // 2^(n-1)
    long long half = (e2n - 1 + MOD - 1) % (MOD - 1);      // 2^n - 1
    long long quart = (e2n - 2 + 2 * (MOD - 1)) % (MOD - 1); // 2^n - 2
    long long dh = (e2n1 - 1 + MOD - 1) % (MOD - 1);       // 2^(n-1) - 1

    long long N[16];
    N[0]  = pw(2, e2n, MOD);
    N[1]  = pw(2, half, MOD);
    N[2]  = pw(2, half, MOD);
    N[3]  = pw(2, quart, MOD);
    N[4]  = pw(2, e2n1, MOD);
    N[5]  = pw(2, dh, MOD);
    N[6]  = pw(2, dh, MOD);
    N[7]  = pw(2, dh, MOD);
    N[8]  = pw(2, (long long)(n + 1), MOD);
    N[9]  = pw(2, (long long)n, MOD);
    N[10] = pw(2, (long long)n, MOD);
    N[11] = pw(2, (long long)(n - 1), MOD);
    N[12] = pw(2, (long long)n, MOD);
    N[13] = pw(2, (long long)(n - 1), MOD);
    N[14] = pw(2, (long long)(n - 1), MOD);
    N[15] = pw(2, (long long)(n - 1), MOD);

    // Moebius: cnt[M] = sum_{T superset M} (-1)^(|T|-|M|) N[T]
    long long cnt[16];
    for (int M = 0; M < 16; M++) {
        long long acc = 0;
        for (int T = 0; T < 16; T++) if ((T & M) == M) {
            int d = __builtin_popcount((unsigned)T) - __builtin_popcount((unsigned)M);
            if (d & 1) acc -= N[T]; else acc += N[T];
        }
        acc %= MOD; if (acc < 0) acc += MOD;
        cnt[M] = acc;
    }

    string line;
    getline(cin, line);
    for (int qi = 0; qi < q; qi++) {
        s.clear();
        while (s.empty()) {
            if (!getline(cin, line)) return 0;
            for (size_t i = 0; i < line.size(); i++) {
                char c = line[i];
                if (c == ' ' || c == '\t' || c == '\r' || c == '\n') continue;
                s.push_back(c);
            }
        }
        pos = 0;
        int mask = parseExpr();
        long long ans = 0;
        for (int M = 0; M < 16; M++) if ((mask >> M) & 1) ans += cnt[M];
        ans %= MOD;
        cout << ans << "\n";
    }
    return 0;
}
