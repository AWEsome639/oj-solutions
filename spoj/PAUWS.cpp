#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 20];
static int ip = 0, ilen = 0;
inline int gc() {
    if (ip == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ip = 0;
        if (ilen == 0) return -1;
    }
    return ibuf[ip++];
}
inline long long readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) c = gc();
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}
inline string readStr() {
    int c = gc();
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = gc();
    string s;
    while (c >= 'A' && c <= 'Z') { s.push_back((char)c); c = gc(); }
    return s;
}

static char obuf[1 << 20];
static int op = 0;
inline void flushOut() { fwrite(obuf, 1, op, stdout); op = 0; }
inline void writeLL(long long x) {
    if (op + 24 > (int)sizeof(obuf)) flushOut();
    if (x == 0) { obuf[op++] = '0'; }
    else {
        char t[24]; int k = 0;
        while (x) { t[k++] = char('0' + x % 10); x /= 10; }
        while (k--) obuf[op++] = t[k];
    }
    obuf[op++] = '\n';
}

int main() {
    int T = (int)readInt();
    while (T--) {
        int N = (int)readInt();
        string s = readStr();
        long long dp2 = 0, dp1 = 0; // dp[i-2], dp[i-1]
        for (int i = 1; i <= N; ++i) {
            long long best = dp1 + 1; // keep i independent, weight 1
            if (i >= 2) {
                int cost = (s[i - 2] != s[i - 1]) ? 0 : 1; // flip to make AB/BA
                long long pair = dp2 + 4 - cost;
                if (pair > best) best = pair;
            }
            dp2 = dp1;
            dp1 = best;
        }
        writeLL(dp1);
    }
    flushOut();
    return 0;
}
