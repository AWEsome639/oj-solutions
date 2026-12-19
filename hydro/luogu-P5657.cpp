#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    unsigned long long k;
    cin >> n >> k;

    // The k-th Gray code equals k xor (k >> 1).
    unsigned long long g = k ^ (k >> 1);

    string ans(n, '0');
    for (int i = 0; i < n; ++i) {
        ans[n - 1 - i] = char('0' + ((g >> i) & 1ULL));
    }

    cout << ans << '\n';
    return 0;
}
