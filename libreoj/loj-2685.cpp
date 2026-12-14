#include <bits/stdc++.h>
using namespace std;

int Nmax;
vector<int> spf;
vector<int> f, nxt;
vector<char> allowed;

int find(int x) {
    while (nxt[x] != x) { nxt[x] = nxt[nxt[x]]; x = nxt[x]; }
    return x;
}

void sieve() {
    spf.assign(Nmax + 1, 0);
    vector<int> primes;
    for (int i = 2; i <= Nmax; i++) {
        if (spf[i] == 0) { spf[i] = i; primes.push_back(i); }
        for (int p : primes) {
            if (p > spf[i] || (long long)i * p > Nmax) break;
            spf[i * p] = p;
        }
    }
}

int main() {
    int m, Q;
    scanf("%d %d", &m, &Q);
    vector<int> P(m);
    vector<int> query(Q);
    Nmax = 0;
    for (int i = 0; i < m; i++) scanf("%d", &P[i]);
    for (int i = 0; i < Q; i++) { scanf("%d", &query[i]); Nmax = max(Nmax, query[i]); }

    allowed.assign(Nmax + 1, 0);
    for (int p : P) if (p <= Nmax) allowed[p] = 1;

    sieve();

    f.assign(Nmax + 1, -1);
    nxt.assign(Nmax + 2, 0);
    for (int i = 0; i <= Nmax + 1; i++) nxt[i] = i;

    queue<int> q;
    f[0] = 0;
    nxt[0] = find(1);
    q.push(0);

    while (!q.empty()) {
        int y = q.front(); q.pop();
        vector<int> divisors;
        if (y == 0) {
            for (int p : P) divisors.push_back(p);
        } else {
            int t = y;
            while (t > 1) {
                int p = spf[t];
                divisors.push_back(p);
                while (t % p == 0) t /= p;
            }
        }
        for (int p : divisors) {
            if (p > Nmax) {
                // predecessor n < p, within [0, Nmax]
                int upper = Nmax;
                int x = find(0);
                while (x <= upper) {
                    f[x] = f[y] + 1;
                    nxt[x] = find(x + 1);
                    q.push(x);
                    x = find(x);
                }
                continue;
            }
            if (!allowed[p]) continue;
            int upper = min(Nmax, y + p - 1);
            int x = find(y);
            while (x <= upper) {
                f[x] = f[y] + 1;
                nxt[x] = find(x + 1);
                q.push(x);
                x = find(x);
            }
        }
    }

    for (int i = 0; i < Q; i++) {
        if (f[query[i]] < 0) printf("oo\n");
        else printf("%d\n", f[query[i]]);
    }
    return 0;
}
// Time: O(Nmax alpha(Nmax) + sieve), Memory: O(Nmax)
