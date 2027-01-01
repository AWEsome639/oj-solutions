#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    while (cin >> T) {
        while (T--) {
            int N;
            cin >> N;
            vector<int> a(N + 1);
            vector<int> head(N + 1, 0), nxt(N + 1, 0);
            for (int i = 1; i <= N; i++) {
                cin >> a[i];
                nxt[i] = head[a[i]];
                head[a[i]] = i;
            }

            vector<int> order;
            order.reserve(N);
            vector<int> stk;
            stk.reserve(N);
            for (int i = 1; i <= N; i++)
                if (a[i] == 0) stk.push_back(i);

            while (!stk.empty()) {
                int u = stk.back();
                stk.pop_back();
                order.push_back(u);
                for (int v = head[u]; v; v = nxt[v])
                    stk.push_back(v);
            }

            const int INF = 1e9;
            vector<int> dp0(N + 1, 0), dp1(N + 1, 0), dp2(N + 1, 0);

            for (int idx = N - 1; idx >= 0; idx--) {
                int u = order[idx];
                int s1 = 0, best = INF;
                bool hasChild = false;
                for (int v = head[u]; v; v = nxt[v]) {
                    hasChild = true;
                    int m01 = min(dp0[v], dp1[v]);
                    s1 += m01;
                    best = min(best, dp0[v] - m01);
                }
                int sumAll = 0;
                for (int v = head[u]; v; v = nxt[v]) {
                    sumAll += min({dp0[v], dp1[v], dp2[v]});
                }
                dp0[u] = 1 + sumAll;
                dp2[u] = hasChild ? s1 : 0;
                dp1[u] = hasChild ? s1 + best : INF;
            }

            int ans = 0;
            for (int i = 1; i <= N; i++)
                if (a[i] == 0) ans += min(dp0[i], dp1[i]);
            cout << ans << '\n';
        }
    }
    return 0;
}
