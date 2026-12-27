#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// windy number: no leading zeros, adjacent digits differ by at least 2
ll dp[12][12][2];
vector<int> dig;

ll dfs(int pos, int last, bool tight) {
    if (pos == (int)dig.size()) return last == -1 ? 0 : 1;
    ll &res = dp[pos][last + 1][tight];
    if (res != -1) return res;
    res = 0;
    int up = tight ? dig[pos] : 9;
    for (int d = 0; d <= up; ++d) {
        bool nt = tight && (d == up);
        if (last == -1 && d == 0) {
            res += dfs(pos + 1, -1, nt);
        } else if (last == -1) {
            res += dfs(pos + 1, d, nt);
        } else if (abs(d - last) >= 2) {
            res += dfs(pos + 1, d, nt);
        }
    }
    return res;
}

ll countWindy(ll n) {
    if (n <= 0) return 0;
    dig.clear();
    while (n) { dig.push_back((int)(n % 10)); n /= 10; }
    reverse(dig.begin(), dig.end());
    memset(dp, -1, sizeof(dp));
    return dfs(0, -1, true);
}

int main() {
    ll a, b;
    if (!(cin >> a >> b)) return 0;
    cout << countWindy(b) - countWindy(a - 1) << endl;
    return 0;
}
