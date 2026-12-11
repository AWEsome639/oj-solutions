#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<string> g(n);
    for (int i = 0; i < n; i++) cin >> g[i];
    vector<int> h(m, 0);
    lll ans = 0;
    vector<int> L(m), R(m), st;
    st.reserve(m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) h[j] = (g[i][j] == '.') ? h[j] + 1 : 0;
        st.clear();
        for (int j = 0; j < m; j++) {
            while (!st.empty() && h[st.back()] >= h[j]) st.pop_back();
            L[j] = st.empty() ? -1 : st.back();
            st.push_back(j);
        }
        st.clear();
        for (int j = m - 1; j >= 0; j--) {
            while (!st.empty() && h[st.back()] > h[j]) st.pop_back();
            R[j] = st.empty() ? m : st.back();
            st.push_back(j);
        }
        for (int j = 0; j < m; j++) {
            ll hv = h[j];
            if (hv == 0) continue;
            ll a = j - L[j];
            ll b = R[j] - j;
            ll s1l = (ll)L[j] * (L[j] + 1) / 2;
            ll s1j = (ll)j * (j + 1) / 2;
            ll s1r = (ll)R[j] * (R[j] + 1) / 2;
            ll wsum = a * (s1r - s1j) - b * (s1j - s1l);
            lll g2 = (lll)hv * (hv + 1) / 2;
            ans += g2 * (lll)wsum;
        }
    }
    string out;
    lll x = ans;
    if (x == 0) out = "0";
    while (x > 0) {
        out += char('0' + (int)(x % 10));
        x /= 10;
    }
    reverse(out.begin(), out.end());
    cout << out << "\n";
    return 0;
}
