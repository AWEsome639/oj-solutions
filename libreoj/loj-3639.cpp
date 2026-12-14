#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int v;
    cin >> v;
    vector<array<int,3>> out;
    if (v % 6 == 3) {
        int n = (v - 3) / 6;
        int m = 2 * n + 1;
        int half = (m + 1) / 2;
        auto enc = [&](int x, int l) { return 3 * x + l + 1; };
        auto op = [&](int x, int y) { return (int)((long long)half * (x + y) % m); };
        for (int x = 0; x < m; x++)
            out.push_back({enc(x,0), enc(x,1), enc(x,2)});
        for (int x = 0; x < m; x++)
            for (int y = x+1; y < m; y++) {
                int z = op(x,y);
                out.push_back({enc(x,0), enc(y,0), enc(z,1)});
                out.push_back({enc(x,1), enc(y,1), enc(z,2)});
                out.push_back({enc(x,2), enc(y,2), enc(z,0)});
            }
    } else {
        int n = (v - 1) / 6;
        int m = 2 * n;
        auto f = [&](int s) { return (s % 2 == 0) ? s / 2 : n + s / 2; };
        auto op = [&](int x, int y) { return f((x + y) % m); };
        auto inf = 1;
        auto enc = [&](int x, int l) { return 2 + 3 * x + l; };
        for (int x = 0; x < n; x++)
            out.push_back({enc(x,0), enc(x,1), enc(x,2)});
        for (int x = 0; x < n; x++) {
            out.push_back({inf, enc(n+x,0), enc(x,1)});
            out.push_back({inf, enc(n+x,1), enc(x,2)});
            out.push_back({inf, enc(n+x,2), enc(x,0)});
        }
        for (int x = 0; x < m; x++)
            for (int y = x+1; y < m; y++) {
                int z = op(x,y);
                out.push_back({enc(x,0), enc(y,0), enc(z,1)});
                out.push_back({enc(x,1), enc(y,1), enc(z,2)});
                out.push_back({enc(x,2), enc(y,2), enc(z,0)});
            }
    }
    for (auto &t : out) {
        sort(t.begin(), t.end());
        cout << t[0] << ' ' << t[1] << ' ' << t[2] << '\n';
    }
    return 0;
}
// Time: O(v^2), Memory: O(v^2)
