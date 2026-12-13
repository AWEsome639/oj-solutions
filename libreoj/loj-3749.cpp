#include <bits/stdc++.h>
using namespace std;

int g(long long i, long long j) {
    int ans = 0;
    while ((i & 1) || (j & 1)) {
        i >>= 1;
        j >>= 1;
        ans++;
    }
    return ans;
}

int sg(long long a, long long b) {
    return g(a - 1, b - 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<long long> s(N);
        for (int i = 0; i < N; i++) cin >> s[i];
        int xorsum = 0;
        for (int i = 0; i < N; i += 2) {
            xorsum ^= (int)sg(s[i], s[i + 1]);
        }
        cout << (xorsum != 0 ? "YES" : "NO") << "\n";
    }
    return 0;
}
// Time: O(T * N * log S), Memory: O(N)
