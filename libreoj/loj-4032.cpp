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

long long fact[MOD], invFact[MOD];

long long modPow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    cin >> N >> K;
    int L = N - K + 1;
    vector<int> s(L + 1);
    for (int i = 1; i <= L; i++) cin >> s[i];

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
    for (int i = 1; i <= N; i++) {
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

    fact[0] = 1;
    for (int i = 1; i < MOD; i++) fact[i] = fact[i - 1] * i % MOD;
    invFact[MOD - 1] = modPow(fact[MOD - 1], MOD - 2);
    for (int i = MOD - 2; i >= 0; i--) invFact[i] = invFact[i + 1] * (i + 1) % MOD;

    long long ans = fact[freeComp] * invFact[need] % MOD * invFact[freeComp - need] % MOD;
    cout << ans << "\n";
    return 0;
}
// Time: O(N + MOD), Memory: O(N)
