#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    const int MAXV = 200000;
    vector<long long> cnt(MAXV + 1, 0);
    for (int i = 0; i < N; ++i) {
        int a;
        cin >> a;
        cnt[a]++;
    }

    long long ans = 0;
    for (int j = 1; j <= MAXV; ++j) {
        if (cnt[j] == 0) continue;
        for (int k = 1; (long long)j * k <= MAXV; ++k) {
            if (cnt[k] == 0) continue;
            ans += cnt[j * k] * cnt[j] * cnt[k];
        }
    }

    cout << ans << "\n";
    return 0;
}
