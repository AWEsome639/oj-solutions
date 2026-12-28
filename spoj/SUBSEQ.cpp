#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<long long> a(N);
        for (int i = 0; i < N; ++i) cin >> a[i];

        unordered_map<long long, long long> freq;
        freq[0] = 1;
        long long pref = 0;
        long long ans = 0;

        for (int i = 0; i < N; ++i) {
            pref += a[i];
            long long need = pref - 47;
            auto it = freq.find(need);
            if (it != freq.end()) ans += it->second;
            freq[pref]++;
        }

        cout << ans << '\n';
    }

    return 0;
}
