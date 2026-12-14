#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<vector<int>> a(N, vector<int>(M));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < M; ++j) cin >> a[i][j];

    vector<int> h(M, 0);
    ll ans = 0;

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            if (i > 0 && a[i][j] == a[i-1][j]) ++h[j];
            else h[j] = 1;
        }
        int lo = 0;
        while (lo < M) {
            int hi = lo;
            while (hi + 1 < M && a[i][hi+1] == a[i][lo]) ++hi;
            int len = hi - lo + 1;
            vector<int> L(len), R(len);
            stack<int> st;
            for (int k = 0; k < len; ++k) {
                while (!st.empty() && h[lo+st.top()] >= h[lo+k]) st.pop();
                L[k] = st.empty() ? -1 : st.top();
                st.push(k);
            }
            while (!st.empty()) st.pop();
            for (int k = len - 1; k >= 0; --k) {
                while (!st.empty() && h[lo+st.top()] > h[lo+k]) st.pop();
                R[k] = st.empty() ? len : st.top();
                st.push(k);
            }
            for (int k = 0; k < len; ++k) {
                ans += (ll)h[lo+k] * (k - L[k]) * (R[k] - k);
            }
            lo = hi + 1;
        }
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(NM), Memory: O(NM)
