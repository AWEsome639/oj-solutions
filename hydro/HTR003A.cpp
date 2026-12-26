#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<ull> mask(n, 0);
        for (int i = 0; i < n; i++) {
            int L;
            string s;
            cin >> L >> s;
            ull m = 0;
            for (char ch : s) {
                if (ch >= 'A' && ch <= 'Z') m |= 1ULL << (ch - 'A');
                else if (ch >= 'a' && ch <= 'z') m |= 1ULL << (26 + ch - 'a');
            }
            mask[i] = m;
        }
        const int INF = 1000000;
        vector<int> dist(n, INF);
        vector<char> used(n, 0);
        dist[0] = 0;
        long long ans = 0;
        for (int it = 0; it < n; it++) {
            int u = -1;
            for (int i = 0; i < n; i++) {
                if (!used[i] && (u == -1 || dist[i] < dist[u])) u = i;
            }
            used[u] = 1;
            ans += dist[u];
            for (int v = 0; v < n; v++) {
                if (!used[v]) {
                    int w = __builtin_popcountll(mask[u] | mask[v]);
                    if (w < dist[v]) dist[v] = w;
                }
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
