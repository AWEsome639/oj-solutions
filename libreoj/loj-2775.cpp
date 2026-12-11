#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, K, R;
    if (!(cin >> n >> K >> R)) return 0;
    vector<int> s(n);
    for (int i = 0; i < n; i++) cin >> s[i];
    vector<int> req(K, 0);
    for (int i = 0; i < R; i++) {
        int b, q;
        cin >> b >> q;
        if (b >= 0 && b < K) req[b] = q;
    }
    vector<int> cnt(K, 0);
    int sat = 0, left = 0, ans = INT_MAX;
    for (int r = 0; r < n; r++) {
        int c = s[r];
        cnt[c]++;
        if (req[c] > 0 && cnt[c] == req[c]) sat++;
        while (sat == R) {
            if (r - left + 1 < ans) ans = r - left + 1;
            int d = s[left];
            if (req[d] > 0 && cnt[d] == req[d]) sat--;
            cnt[d]--;
            left++;
        }
    }
    if (ans == INT_MAX) cout << "impossible\n";
    else cout << ans << "\n";
    return 0;
}
