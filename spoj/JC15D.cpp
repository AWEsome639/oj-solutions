#include <bits/stdc++.h>
using namespace std;

static const int BUFSZ = 1 << 16;
static char inbuf[BUFSZ];
static int inpos = 0, inlen = 0;

static int gc() {
    if (inpos >= inlen) {
        inlen = (int)fread(inbuf, 1, BUFSZ, stdin);
        inpos = 0;
        if (inlen <= 0) return -1;
    }
    return (unsigned char)inbuf[inpos++];
}
static bool readInt(long long &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = neg ? -v : v;
    return true;
}

int main() {
    long long Nll = 0;
    if (!readInt(Nll)) return 0;
    int N = (int)Nll;
    long long Kll = 0;
    readInt(Kll);
    int K = (int)Kll;
    string X;
    if (K > 0) {
        X.reserve(K);
        int c = gc();
        while (c != -1 && c != '0' && c != '1') c = gc();
        while (c == '0' || c == '1') { X.push_back((char)c); c = gc(); }
        K = (int)X.size();
    }

    int V = N - 1;
    int mask = (1 << V) - 1;

    int v0 = 0;
    for (int i = 0; i < V; i++) {
        int bit = (i < K) ? (X[i] - '0') : 0;
        v0 = (v0 << 1) | bit;
    }
    int forced = (K == N && N >= 1) ? (X[N - 1] - '0') : -1;

    size_t nVert = (size_t)1 << V;
    vector<unsigned char> used(nVert, 0);

    size_t cap = ((size_t)1 << N) + 4;
    vector<int> stV(cap + 2), stB(cap + 2);
    vector<int> pV(cap + 2), pB(cap + 2);

    int top = 0;
    stV[0] = v0; stB[0] = -1;
    int pn = 0;
    bool firstdone = (forced < 0);

    while (top >= 0) {
        int u = stV[top];
        int b = -1;
        if (!firstdone) {
            b = forced;
            firstdone = true;
        }
        if (b < 0) {
            unsigned char msk = used[u];
            if (!(msk & 1)) b = 0;
            else if (!(msk & 2)) b = 1;
        }
        if (b < 0) {
            pV[pn] = u; pB[pn] = stB[top]; pn++;
            top--;
        } else {
            used[u] |= (unsigned char)(1 << b);
            top++;
            stV[top] = ((u << 1) | b) & mask;
            stB[top] = b;
        }
    }

    long long L = ((long long)1 << N) + N - 1;
    string out;
    out.reserve((size_t)L);
    for (int i = 0; i < V; i++) out.push_back((char)('0' + ((v0 >> (V - 1 - i)) & 1)));
    for (int i = pn - 2; i >= 0; i--) out.push_back((char)('0' + pB[i]));

    printf("%lld\n", L);
    fwrite(out.data(), 1, out.size(), stdout);
    fputc('\n', stdout);
    return 0;
}
