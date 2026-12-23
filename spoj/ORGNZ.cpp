#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (!(cin >> N)) return 0;
    vector<int> a(N);
    int maxA = 0;
    for (int i = 0; i < N; ++i) { cin >> a[i]; maxA = max(maxA, a[i]); }
    vector<int> freq(maxA + 1, 0);
    for (int x : a) freq[x]++;
    long long ans = 0;
    for (int d = 1; d <= maxA; ++d) {
        int cnt = 0;
        for (int m = d; m <= maxA; m += d) cnt += freq[m];
        if (cnt >= 2) {
            long long fin = 1LL * d * cnt;
            if (fin > ans) ans = fin;
        }
    }
    cout << ans << '\n';
    return 0;
}
