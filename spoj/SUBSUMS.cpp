#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long lo, hi;
    if (!(cin >> n >> lo >> hi)) return 0;

    vector<long long> s(n);
    for (int i = 0; i < n; i++) cin >> s[i];

    int n1 = n / 2;
    int n2 = n - n1;

    // Enumerate all subset sums of the first half.
    vector<long long> a(1, 0LL);
    for (int i = 0; i < n1; i++) {
        int sz = (int)a.size();
        for (int j = 0; j < sz; j++) a.push_back(a[j] + s[i]);
    }

    // Enumerate all subset sums of the second half.
    vector<long long> b(1, 0LL);
    for (int i = 0; i < n2; i++) {
        int sz = (int)b.size();
        for (int j = 0; j < sz; j++) b.push_back(b[j] + s[n1 + i]);
    }

    sort(b.begin(), b.end());

    // For every sum of the first half, count sums of the second half
    // that fall into [lo - a[i], hi - a[i]].
    long long ans = 0;
    for (size_t i = 0; i < a.size(); i++) {
        long long needLo = lo - a[i];
        long long needHi = hi - a[i];
        ans += (long long)(upper_bound(b.begin(), b.end(), needHi) -
                           lower_bound(b.begin(), b.end(), needLo));
    }

    cout << ans << "\n";
    return 0;
}
