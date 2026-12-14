#include <bits/stdc++.h>
using namespace std;

const int MAXN = 400005;
const int LOG = 19;
const int INF = 1e9;

int fa[LOG][MAXN], son[MAXN][2], bot[MAXN];
int emp[MAXN], f[MAXN], d[MAXN];
int bel[MAXN], tip[MAXN];
vector<pair<int,int>> g[MAXN];

int find(int x) {
    if (!bel[x]) return x;
    return bel[x] = find(bel[x]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<pair<int,int>> hb;
        for (int i = 1; i < n; ++i) {
            int h; cin >> h;
            hb.push_back({h, i});
        }
        sort(hb.begin(), hb.end());

        int dt = n;
        for (int i = 0; i <= 2 * n + 2; ++i) {
            fa[0][i] = son[i][0] = son[i][1] = 0;
            bot[i] = 0; emp[i] = f[i] = d[i] = 0;
            bel[i] = 0; tip[i] = i;
            g[i].clear();
        }
        bot[0] = INF;

        for (auto &pr : hb) {
            int h = pr.first, i = pr.second;
            int a = find(i), b = find(i + 1);
            ++dt;
            bot[dt] = h;
            fa[0][tip[a]] = dt;
            fa[0][tip[b]] = dt;
            son[dt][0] = tip[a];
            son[dt][1] = tip[b];
            bel[b] = a;
            tip[a] = dt;
        }

        for (int k = 1; k < LOG; ++k)
            for (int i = 1; i <= dt; ++i)
                fa[k][i] = fa[k-1][fa[k-1][i]];

        for (int i = 0; i < m; ++i) {
            int x, hei, type;
            cin >> x >> hei >> type;
            for (int k = LOG - 1; k >= 0; --k) {
                if (bot[fa[k][x]] <= hei) x = fa[k][x];
            }
            g[x].push_back({hei, type});
            emp[x] += (type == 0);
        }
        for (int i = 1; i <= dt; ++i)
            sort(g[i].begin(), g[i].end());

        for (int i = 1; i <= dt; ++i) {
            if (!g[i].empty()) {
                int sz = (int)g[i].size();
                int sum = emp[i];
                if (i > n) sum += f[son[i][0]] + f[son[i][1]];
                d[i] = sum;
                int S = 0;
                while (S < sz) {
                    int T2 = S;
                    int tmp = g[i][T2].second ? 1 : -1;
                    while (T2 + 1 < sz && g[i][T2+1].first == g[i][T2].first) {
                        ++T2;
                        tmp += g[i][T2].second ? 1 : -1;
                    }
                    sum += tmp;
                    d[i] = max(d[i], sum);
                    S = T2 + 1;
                }
                f[i] = sum;
            }
            if (i > n) {
                d[i] = max(d[i], emp[i] + d[son[i][0]] + d[son[i][1]]);
                f[i] = max(f[i], f[son[i][0]] + f[son[i][1]]);
            }
        }
        cout << d[dt] << '\n';
    }
    return 0;
}
