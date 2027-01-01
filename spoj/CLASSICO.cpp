#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int tc = 1; tc <= T; ++tc) {
        int N;
        cin >> N;
        vector<long long> a(N);
        for (int i = 0; i < N; ++i) cin >> a[i];

        cout << "Case " << tc << ":";
        if (N < 11) {
            cout << " go home!\n";
            continue;
        }

        const int K = 11;
        vector<long long> ans;
        int cur = 0;
        for (int j = 0; j < K; ++j) {
            int end = N - K + j + 1; // exclusive right endpoint
            int best = cur;
            for (int p = cur + 1; p < end; ++p) {
                if (a[p] > a[best]) best = p; // keep leftmost on tie
            }
            ans.push_back(a[best]);
            cur = best + 1;
        }
        for (int i = 0; i < K; ++i) cout << ' ' << ans[i];
        cout << '\n';
    }
    return 0;
}
