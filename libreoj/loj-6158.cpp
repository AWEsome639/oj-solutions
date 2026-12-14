#include <bits/stdc++.h>
using namespace std;

static int trailingZeros(const string& s) {
    int n = (int)s.size();
    if (n < 2) return 0;

    vector<int> zq(n, 0);

    auto calc = [&](int q) {
        zq.assign(n, 0);
        vector<char> alive(n, 0);
        for (int i = 1; i < n; ++i) alive[i] = 1;
        long long powq = 1;
        int level = 0;
        while (true) {
            if (powq > (long long)4e18 / q) break;
            powq *= q;
            ++level;
            vector<long long> pre(n + 1, 0), suf(n + 1, 0);
            for (int i = 1; i <= n; ++i) {
                pre[i] = (pre[i - 1] * 10 + (s[i - 1] - '0')) % powq;
            }
            long long p10 = 1;
            for (int i = n - 1; i >= 0; --i) {
                suf[i] = ((long long)(s[i] - '0') * p10 + suf[i + 1]) % powq;
                p10 = p10 * 10 % powq;
            }
            bool any = false;
            for (int i = 1; i < n; ++i) {
                if (!alive[i]) continue;
                if ((pre[i] + suf[i]) % powq != 0) {
                    zq[i] = level - 1;
                    alive[i] = 0;
                } else {
                    any = true;
                }
            }
            if (!any) break;
            if (level > n + 2) {
                for (int i = 1; i < n; ++i) if (alive[i]) zq[i] = level;
                break;
            }
        }
    };

    calc(2);
    vector<int> z2 = zq;
    calc(5);
    vector<int> z5 = zq;

    int ans = 0;
    for (int i = 1; i < n; ++i) {
        ans = max(ans, min(z2[i], z5[i]));
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    while (cin >> s) {
        cout << trailingZeros(s) << "\n";
    }
    return 0;
}
// Time: O(n * levels), Memory: O(n)
