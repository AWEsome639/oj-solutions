#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000003;

int parent[1000005], parity[1000005];

int find(int x) {
    if (parent[x] == x) return x;
    int p = parent[x];
    int r = find(p);
    parity[x] ^= parity[p];
    parent[x] = r;
    return r;
}

void unite(int u, int v, int rel) {
    int ru = find(u), rv = find(v);
    if (ru == rv) return;
    parent[ru] = rv;
    parity[ru] = parity[u] ^ parity[v] ^ rel;
}


long long modPow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static int readInt() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return 0; }
    int c = ibuf[ipos++];
    while (c <= ' ' && ipos < ilen) c = ibuf[ipos++];
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return x; }
        c = ibuf[ipos++];
    }
    return x;
}

int main() {
    int N = readInt(), K = readInt();
    if (N <= 0) return 0;
    int L = N - K + 1;
    static vector<int> s;
    s.assign(L + 1, 0);
    for (int i = 1; i <= L; i++) s[i] = readInt();

    for (int i = 1; i <= N; i++) {
        parent[i] = i;
        parity[i] = 0;
    }

    for (int i = 1; i < L; i++) {
        int d = s[i + 1] - s[i];
        if (d == 0) unite(i, i + K, 0);
        else unite(i, i + K, 1);
    }

    vector<int> forced(N + 1, -1);
    bool ok = true;
    auto applyForce = [&](int x, int val) {
        int r = find(x);
        int rootBit = val ^ parity[x];
        if (forced[r] != -1 && forced[r] != rootBit) ok = false;
        forced[r] = rootBit;
    };
    for (int i = 1; i < L; i++) {
        int d = s[i + 1] - s[i];
        if (d == 1) {
            applyForce(i, 0);
            applyForce(i + K, 1);
        } else if (d == -1) {
            applyForce(i, 1);
            applyForce(i + K, 0);
        }
    }

    if (!ok) {
        cout << 0 << "\n";
        return 0;
    }

    int freeComp = 0, forcedOnes = 0;
    vector<char> seen(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        int r = find(i);
        if (seen[r]) continue;
        seen[r] = 1;
        if (forced[r] == -1) freeComp++;
    }
    for (int i = 1; i <= K; i++) {
        int r = find(i);
        if (forced[r] != -1) {
            int bit = forced[r] ^ parity[i];
            forcedOnes += bit;
        }
    }

    int target = s[1];
    int need = target - forcedOnes;
    if (need < 0 || need > freeComp) {
        cout << 0 << "\n";
        return 0;
    }

    int kk = need;
    if (freeComp - kk < kk) kk = freeComp - kk;
    long long num = 1, den = 1;
    for (int i = 1; i <= kk; i++) {
        num = num * (long long)(freeComp - kk + i) % MOD;
        den = den * i % MOD;
    }
    long long ans = num * modPow(den, MOD - 2) % MOD;
    cout << ans << "\n";
    return 0;
}
// Time: O(N + MOD), Memory: O(N)
