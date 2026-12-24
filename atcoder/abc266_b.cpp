#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    const long long MOD = 998244353LL;
    long long r = N % MOD;
    if (r < 0) r += MOD;
    cout << r << "\n";
    return 0;
}
