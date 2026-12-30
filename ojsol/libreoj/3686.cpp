#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    cin >> H >> W;
    vector<long long> A(H), B(W);
    for (auto &x : A) cin >> x;
    for (auto &x : B) cin >> x;

    auto hull = [&](const vector<long long> &v) {
        int n = v.size();
        vector<int> st;
        for (int i = 0; i < n; ++i) {
            while ((int)st.size() >= 2) {
                int o = st[st.size() - 2], a = st.back();
                long long cr = (long long)(a - o) * (v[i] - v[o])
                              - (v[a] - v[o]) * (long long)(i - o);
                if (cr <= 0) st.pop_back();
                else break;
            }
            st.push_back(i);
        }
        return st;
    };

    vector<int> HA = hull(A);
    vector<int> HB = hull(B);
    int h = HA.size(), w = HB.size();

    long long ans = 0;
    int k = 0, l = 0;
    while (k < h - 1 || l < w - 1) {
        if (k == h - 1) {
            ans += A[HA[k]] * (HB[l + 1] - HB[l]);
            ++l;
        } else if (l == w - 1) {
            ans += B[HB[l]] * (HA[k + 1] - HA[k]);
            ++k;
        } else {
            long long an = A[HA[k + 1]] - A[HA[k]];
            long long ad = HA[k + 1] - HA[k];
            long long bn = B[HB[l + 1]] - B[HB[l]];
            long long bd = HB[l + 1] - HB[l];
            if (an * bd < bn * ad) {
                ans += B[HB[l]] * (HA[k + 1] - HA[k]);
                ++k;
            } else {
                ans += A[HA[k]] * (HB[l + 1] - HB[l]);
                ++l;
            }
        }
    }
    cout << ans << '\n';
    return 0;
}
