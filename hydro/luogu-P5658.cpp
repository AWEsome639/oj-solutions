#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    static char s[500005];
    scanf("%s", s + 1);  // 1-indexed

    vector<int> par(n + 1, 0), head(n + 1, 0), nxt(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        scanf("%d", &par[i]);
        nxt[i] = head[par[i]];
        head[par[i]] = i;
    }

    vector<int> matched(n + 1, 0);
    vector<int> bracket;
    bracket.reserve(n);

    vector<long long> val(n + 1, 0), sum(n + 1, 0);

    vector<int> events;
    events.reserve(2 * n + 5);
    events.push_back(1);  // positive: enter, negative: exit

    long long ans = 0;

    while (!events.empty()) {
        int e = events.back();
        events.pop_back();

        if (e > 0) {
            int u = e;

            if (s[u] == '(') {
                bracket.push_back(u);
            } else {
                if (!bracket.empty()) {
                    int t = bracket.back();
                    bracket.pop_back();
                    matched[u] = t;
                    val[u] = val[par[t]] + 1;
                } else {
                    val[u] = 0;
                }
            }

            sum[u] = sum[par[u]] + val[u];
            ans ^= (long long)u * sum[u];

            events.push_back(-u);
            for (int v = head[u]; v != 0; v = nxt[v]) {
                events.push_back(v);
            }
        } else {
            int u = -e;

            if (s[u] == '(') {
                bracket.pop_back();
            } else if (matched[u] != 0) {
                bracket.push_back(matched[u]);
            }
        }
    }

    printf("%lld\n", ans);
    return 0;
}
