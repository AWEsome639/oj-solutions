#include <bits/stdc++.h>
using namespace std;
int gcdInt(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int MAXV = 10000;
    vector<bool> isPrime(MAXV + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= MAXV; ++i)
        if (isPrime[i])
            for (int j = i * i; j <= MAXV; j += i) isPrime[j] = false;
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        int base = 1;
        while (base <= MAXV) base <<= 1;
        vector<int> seg(base * 2, 0);
        vector<int> cnt(MAXV + 1, 0);
        int total = 0;
        auto setLeaf = [&](int v, int val) {
            int p = base + v;
            seg[p] = val;
            for (p >>= 1; p; p >>= 1) seg[p] = gcdInt(seg[p << 1], seg[p << 1 | 1]);
        };
        while (N--) {
            string op;
            cin >> op;
            if (op == "UPD") {
                string typ;
                int x;
                cin >> typ >> x;
                if (typ == "ADD") {
                    ++total;
                    if (cnt[x]++ == 0) setLeaf(x, x);
                } else {
                    --total;
                    if (--cnt[x] == 0) setLeaf(x, 0);
                }
            } else {
                if (total == 0) { cout << "-1\n"; continue; }
                int g = seg[1];
                vector<int> divs;
                for (int d = 1; 1LL * d * d <= g; ++d) {
                    if (g % d == 0) {
                        if (!isPrime[d]) divs.push_back(d);
                        int e = g / d;
                        if (e != d && !isPrime[e]) divs.push_back(e);
                    }
                }
                sort(divs.begin(), divs.end());
                for (size_t i = 0; i < divs.size(); ++i) {
                    if (i) cout << ' ';
                    cout << divs[i];
                }
                cout << '\n';
            }
        }
    }
    return 0;
}
