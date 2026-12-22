#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int MAXS = 10000005;

int spf[MAXS];

// Sieve for smallest prime factors
void sieve_spf() {
    for (int i = 2; i < MAXS; ++i) {
        if (!spf[i]) {
            for (int j = i; j < MAXS; j += i) {
                if (!spf[j]) spf[j] = i;
            }
        }
    }
}

struct BIT {
    vector<int> t;
    int n;
    BIT(int _n = 0) : n(_n), t(_n+2) {}
    void add(int i, int v) {
        while (i <= n) {
            t[i] += v;
            i += i & -i;
        }
    }
    int sum(int i) {
        int r = 0;
        while (i) {
            r += t[i];
            i -= i & -i;
        }
        return r;
    }
    int query(int l, int r) {
        return sum(r) - sum(l-1);
    }
};

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    sieve_spf();
    string s;
    cin >> s;
    int n = s.size();
    s = " " + s;

    vector<BIT> bits(26, BIT(n));
    vector<char> arr(n+1, '#');
    for (int i = 1; i <= n; ++i) {
        if (s[i] != '#') bits[s[i]-'a'].add(i, 1);
    }

    int q;
    cin >> q;
    while (q--) {
        string typ;
        cin >> typ;
        if (typ == "Update") {
            int X; char V;
            cin >> X >> V;
            int d = spf[X];
            if (d == 0) d = X; // prime
            for (long long p = d; p <= n; p *= d) {
                int i = int(p);
                if (arr[i] != V) {
                    if (arr[i] != '#') bits[arr[i]-'a'].add(i, -1);
                    bits[V-'a'].add(i, 1);
                    arr[i] = V;
                }
            }
        } else if (typ == "Query") {
            int L, R; char V;
            cin >> L >> R >> V;
            cout << bits[V-'a'].query(L, R) << '\n';
        }
    }
    return 0;
}