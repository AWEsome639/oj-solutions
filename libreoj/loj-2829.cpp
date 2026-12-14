#include <bits/stdc++.h>
using namespace std;

int n, m;
long long A, B;
long long tr[100010];
bool vis[100010][8];

void add(int x, int val) {
    for (int i = x; i <= n; i += i & -i) tr[i] += val;
}
long long query(int x) {
    long long ans = 0;
    for (int i = x; i >= 1; i -= i & -i) ans += tr[i];
    return ans;
}

struct Node { long long u, d; };

int main() {
    scanf("%d %d %lld %lld", &n, &m, &A, &B);
    for (int i = 1; i <= n; ++i) {
        add(i, 2);
        for (int j = 1; j <= 6; ++j) vis[i][j] = true;
    }
    vector<Node> a(m + 1);
    long long tmp = 0;
    for (int i = 1; i <= m; ++i) {
        char buf[16];
        scanf("%s", buf);
        string s = buf;
        int x = 0, y = 0;
        for (int k = 0; k + 1 < (int)s.size(); ++k) x = x * 10 + (s[k] - '0');
        y = s[s.size() - 1] - 'A' + 1;
        if (y == 1) tmp += vis[x][2] ? 1 : 0;
        if (y == 6) tmp += vis[x][5] ? 1 : 0;
        if (y == 3 || y == 4) add(x, -1);
        vis[x][y] = false;
        a[i].u = query(x);
        a[i].d = query(n) - query(x - 1);
        tmp += a[i].u;
    }
    sort(a.begin() + 1, a.end(), [](const Node &x, const Node &y) {
        return (x.u - x.d) > (y.u - y.d);
    });
    long long sum = 0;
    long long ans = tmp * A + 1LL * m * (m - 1) / 2 * B;
    for (int i = 1; i <= m; ++i) {
        sum += a[i].u - a[i].d;
        long long cur = tmp * A - sum * A
            + 1LL * i * (i - 1) / 2 * B
            + 1LL * (m - i) * (m - i - 1) / 2 * B;
        ans = min(ans, cur);
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(m log n), Memory: O(n)
