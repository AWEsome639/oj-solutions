#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<long long> a(2 * n + 2);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        a[i + n] = a[i];
    }
    if (n == 1) {
        cout << a[1] << "\n";
        return 0;
    }
    // F[l]: it is IOI's turn on interval [l, l+len-1]
    // G[l]: it is JOI's turn on interval [l, l+len-1]
    vector<long long> prevF(2 * n + 2, 0), prevG(2 * n + 2, 0);
    vector<long long> curF(2 * n + 2, 0), curG(2 * n + 2, 0);
    // length 1
    for (int l = 1; l <= 2 * n; l++) {
        prevF[l] = 0;          // IOI takes the only cake, JOI gets 0
        prevG[l] = a[l];       // JOI takes it
    }
    // increase length up to n-1
    for (int len = 2; len <= n - 1; len++) {
        for (int l = 1; l + len - 1 <= 2 * n; l++) {
            int r = l + len - 1;
            if (a[l] >= a[r]) {
                curF[l] = prevG[l + 1];  // IOI takes left
            } else {
                curF[l] = prevG[l];      // IOI takes right
            }
            curG[l] = max(a[l] + prevF[l + 1], a[r] + prevF[l]);
        }
        swap(prevF, curF);
        swap(prevG, curG);
    }
    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        long long cand = a[i] + prevF[i + 1];
        ans = max(ans, cand);
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(n^2), Memory: O(n)
