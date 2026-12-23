#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char buf[BUFSIZE];
static int pos = 0, len = 0;
inline int gc() {
    if (pos >= len) {
        len = (int)fread(buf, 1, BUFSIZE, stdin);
        pos = 0;
        if (len == 0) return -1;
    }
    return buf[pos++];
}
inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
int main() {
    int T = readInt();
    if (T <= 0) return 0;
    vector<int> q(T);
    int maxN = 1;
    for (int i = 0; i < T; ++i) {
        q[i] = readInt();
        if (q[i] > maxN) maxN = q[i];
    }
    vector<int> spf(maxN + 1, 0);
    vector<int> primes;
    primes.reserve(maxN / 10);
    for (int i = 2; i <= maxN; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            primes.push_back(i);
        }
        for (int p : primes) {
            long long v = 1LL * p * i;
            if (v > maxN || p > spf[i]) break;
            spf[(int)v] = p;
        }
    }
    string out;
    out.reserve((size_t)T * 17);
    const string psycho = "Psycho Number\n";
    const string ordinary = "Ordinary Number\n";
    for (int n : q) {
        int even = 0, odd = 0;
        int x = n;
        while (x > 1) {
            int p = spf[x];
            int cnt = 0;
            do { x /= p; ++cnt; } while (x > 1 && x % p == 0);
            if (cnt & 1) ++odd; else ++even;
        }
        out += (even > odd) ? psycho : ordinary;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
