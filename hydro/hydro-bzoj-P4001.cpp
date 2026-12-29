#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;
    if (!(cin >> n)) return 0;
    long double ans = (long double)n * (long double)(n + 1) / (2.0L * (2.0L * n - 1.0L));
    cout << fixed << setprecision(12) << ans << "\n";
    return 0;
}
