#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 i128;
static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static int readInt() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen == 0) return -1000000000;
    }
    char c;
    do { c = ibuf[ipos++]; if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return -1000000000; } } while (c <= ' ' && c != '-');
    int sign = 1;
    if (c == '-') { sign = -1; c = ibuf[ipos++]; }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x * sign;
}

int main() {
    string out;
    int caseNo = 0;
    while (true) {
        int n = readInt();
        if (n == -1) break;
        if (n < 0) continue;
        vector<ll> coef(n + 1);
        for (int i = 0; i <= n; i++) coef[i] = readInt();
        int k = readInt();
        vector<ll> xs(k);
        for (int i = 0; i < k; i++) xs[i] = readInt();
        caseNo++;
        out += "Case ";
        out += to_string(caseNo);
        out += ":\n";
        for (int i = 0; i < k; i++) {
            i128 val = (i128)coef[0];
            ll x = xs[i];
            for (int j = 1; j <= n; j++) {
                val = val * (i128)x + (i128)coef[j];
            }
            ll ans = (ll)val;
            out += to_string(ans);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
