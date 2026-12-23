#include <bits/stdc++.h>
using namespace std;
vector<int> primes;
void genDivs(int idx, long long cur, const vector<pair<long long,int>>& fac, vector<long long>& divs) {
    if (idx == (int)fac.size()) { divs.push_back(cur); return; }
    long long p = fac[idx].first;
    int e = fac[idx].second;
    for (int k = 0; k <= e; ++k) {
        genDivs(idx + 1, cur, fac, divs);
        cur *= p;
    }
}
int main() {
    const int LIM = 1000000;
    vector<bool> comp(LIM + 1, false);
    for (int i = 2; i <= LIM; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            if (1LL * i * i <= LIM)
                for (long long j = 1LL * i * i; j <= LIM; j += i) comp[(int)j] = true;
        }
    }
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        long long n;
        cin >> n;
        if (n <= 0 || (n & 1LL)) { cout << "0\n"; continue; }
        long long m = n / 2;
        long long x = m;
        vector<pair<long long,int>> fac;
        for (int p : primes) {
            if (1LL * p * p > x) break;
            if (x % p == 0) {
                int cnt = 0;
                while (x % p == 0) { x /= p; ++cnt; }
                fac.push_back({(long long)p, cnt});
            }
        }
        if (x > 1) fac.push_back({x, 1});
        vector<long long> divs;
        genDivs(0, 1, fac, divs);
        sort(divs.begin(), divs.end());
        vector<long long> ans;
        for (long long d : divs) {
            bool isPrime = false;
            for (auto &pe : fac) if (pe.first == d) { isPrime = true; break; }
            if (!isPrime) ans.push_back(d);
        }
        if (ans.empty()) { cout << "0\n"; continue; }
        cout << ans.size();
        for (long long v : ans) cout << ' ' << v;
        cout << '\n';
    }
    return 0;
}
