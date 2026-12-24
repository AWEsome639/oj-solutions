#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    string out;
    while (cin >> s) {
        if (s == "Q") break;
        if (!s.empty() && s.back() == 'Q') s.pop_back();
        set<pair<int,int>> verts;
        set<array<int,4>> edges;
        int x = 0, y = 0;
        verts.insert({x, y});
        for (char ch : s) {
            int nx = x, ny = y;
            if (ch == 'U') ++ny;
            else if (ch == 'D') --ny;
            else if (ch == 'L') --nx;
            else if (ch == 'R') ++nx;
            pair<int,int> a = {x, y}, b = {nx, ny};
            if (b < a) swap(a, b);
            edges.insert({a.first, a.second, b.first, b.second});
            verts.insert({nx, ny});
            x = nx; y = ny;
        }
        long long ans = (long long)edges.size() - (long long)verts.size() + 1;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
