#include <bits/stdc++.h>
using namespace std;

// memo[rem][last digit][current run already has length >= 2]
long long memo[14][10][2];
bool seen[14][10][2];

long long suf(int rem, int d, int g) {
    if (rem == 0) return g == 1 ? 1 : 0;
    if (seen[rem][d][g]) return memo[rem][d][g];
    long long res = 0;
    for (int e = 0; e < 10; ++e) {
        if (e == d) {
            res += suf(rem - 1, e, 1);
        } else if (g == 1) {
            res += suf(rem - 1, e, 0);
        }
    }
    seen[rem][d][g] = true;
    return memo[rem][d][g] = res;
}

string kth(long long K) {
    int n = 2;
    while (true) {
        long long c = 0;
        for (int d = 1; d <= 9; ++d) c += suf(n - 1, d, 0);
        if (K <= c) break;
        K -= c;
        ++n;
    }
    string ans;
    int last = -1, g = 0;
    for (int pos = 0; pos < n; ++pos) {
        int lo = (pos == 0) ? 1 : 0;
        for (int e = lo; e < 10; ++e) {
            int ng;
            if (pos == 0) {
                ng = 0;
            } else if (e == last) {
                ng = 1;
            } else {
                if (g != 1) continue;
                ng = 0;
            }
            long long cnt = suf(n - pos - 1, e, ng);
            if (K <= cnt) {
                ans.push_back(char('0' + e));
                last = e;
                g = ng;
                break;
            }
            K -= cnt;
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        long long K;
        cin >> K;
        cout << kth(K) << '\n';
    }
    return 0;
}
