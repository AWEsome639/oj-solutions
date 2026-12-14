#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = 0x7f7f7f7f7f7f7f7fLL;

int n, m;

inline int R(int i, int j) { return (i - 1) * (m + 1) + j; }
inline int S(int i, int j, int d) { return ((R(i, j) - 1) << 2) + d; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    vector<vector<int>> hv(n + 2, vector<int>(m + 2, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            cin >> hv[i][j];
    vector<vector<ll>> dn(n + 2, vector<ll>(m + 2, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m + 1; j++)
            cin >> dn[i][j];
    vector<vector<ll>> rt(n + 2, vector<ll>(m + 2, 0));
    for (int i = 1; i <= n + 1; i++)
        for (int j = 1; j <= m; j++)
            cin >> rt[i][j];

    int C = (n + 1) * (m + 1);
    vector<vector<pair<int,ll>>> g1(C + 1);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m + 1; j++) {
            g1[R(i, j)].push_back(make_pair(R(i + 1, j), dn[i][j]));
            g1[R(i + 1, j)].push_back(make_pair(R(i, j), dn[i][j]));
        }
    for (int i = 1; i <= n + 1; i++)
        for (int j = 1; j <= m; j++) {
            g1[R(i, j)].push_back(make_pair(R(i, j + 1), rt[i][j]));
            g1[R(i, j + 1)].push_back(make_pair(R(i, j), rt[i][j]));
        }

    vector<ll> dis(C + 1, INF);
    vector<int> pre(C + 1, 0);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    dis[1] = 0;
    pq.push(make_pair(0LL, 1));
    while (!pq.empty()) {
        ll d = pq.top().first; int u = pq.top().second; pq.pop();
        if (d != dis[u]) continue;
        for (auto &e : g1[u]) {
            int v = e.first; ll w = e.second;
            if (dis[v] > d + w) {
                dis[v] = d + w; pre[v] = u;
                pq.push(make_pair(dis[v], v));
            }
        }
    }

    int SN = 4 * C;
    vector<char> ban(SN + 1, 0), tg(SN + 1, 0), vs(C + 1, 0);

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (!hv[i][j]) continue;
            int x = R(i, j);
            while (x && !vs[x]) {
                vs[x] = 1;
                int y = pre[x];
                if (!y) break;
                int X = (x - 1) << 2, Y = (y - 1) << 2;
                if (y == x - 1) { tg[Y + 2] = 1; tg[X + 4] = 1; }
                else if (y == x + 1) { tg[X + 2] = 1; tg[Y + 4] = 1; }
                else if (y == x - m - 1) { tg[Y + 3] = 1; tg[X + 1] = 1; }
                else { tg[X + 3] = 1; tg[Y + 1] = 1; }
                x = y;
            }
            ban[S(i, j, 3)] = 1;
            ban[S(i, j + 1, 4)] = 1;
            ban[S(i + 1, j, 2)] = 1;
            ban[S(i + 1, j + 1, 1)] = 1;
        }
    }

    ban[1] = 1;
    vector<vector<pair<int,ll>>> g2(SN + 1);
    auto lk = [&](int u, int v, ll w) {
        if (ban[u] || ban[v]) return;
        g2[u].push_back(make_pair(v, w));
        g2[v].push_back(make_pair(u, w));
    };

    for (int i = 1; i <= n + 1; i++) {
        for (int j = 1; j <= m + 1; j++) {
            int base = (R(i, j) - 1) << 2;
            for (int d = 1; d <= 4; d++)
                if (!tg[base + d]) lk(base + d, base + d % 4 + 1, 0);
        }
    }
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m + 1; j++) {
            lk(S(i, j, 3), S(i + 1, j, 2), dn[i][j]);
            lk(S(i + 1, j, 1), S(i, j, 4), dn[i][j]);
        }
    for (int i = 1; i <= n + 1; i++)
        for (int j = 1; j <= m; j++) {
            lk(S(i, j, 2), S(i, j + 1, 1), rt[i][j]);
            lk(S(i, j + 1, 4), S(i, j, 3), rt[i][j]);
        }

    vector<ll> d2(SN + 1, INF);
    d2[2] = 0;
    pq.push(make_pair(0LL, 2));
    while (!pq.empty()) {
        ll d = pq.top().first; int u = pq.top().second; pq.pop();
        if (d != d2[u]) continue;
        for (auto &e : g2[u]) {
            int v = e.first; ll w = e.second;
            if (d2[v] > d + w) {
                d2[v] = d + w;
                pq.push(make_pair(d2[v], v));
            }
        }
    }
    cout << d2[4] << "\n";
    return 0;
}
// Time: O(NM log(NM)), Memory: O(NM)
