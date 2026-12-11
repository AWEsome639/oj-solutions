#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;
    if (!(cin >> n)) return 0;
    vector<long long> res;
    long long lo = n - 200;
    if (lo < 1) lo = 1;
    for (long long x = lo; x <= n; x++) {
        long long s = x, d = 0;
        while (s > 0) { d += s % 10; s /= 10; }
        if (x + d == n) res.push_back(x);
    }
    cout << res.size() << "\n";
    for (size_t i = 0; i < res.size(); i++) cout << res[i] << "\n";
    return 0;
}
