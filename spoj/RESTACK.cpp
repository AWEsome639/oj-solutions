#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> pref(n);
    long long cur = 0;
    for (int i = 0; i < n; ++i) {
        long long a, b;
        cin >> a >> b;
        cur += a - b;
        pref[i] = cur;
    }

    sort(pref.begin(), pref.end());
    long long median = pref[n / 2];
    long long answer = 0;
    for (long long x : pref) {
        answer += llabs(x - median);
    }

    cout << answer << '\n';
    return 0;
}
