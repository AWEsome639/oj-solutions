#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m;
    if (!(cin >> m)) { cout << -1 << '\n'; return 0; }
    unordered_map<int, int> inside;
    inside.reserve(m * 2);
    int wild = 0;
    int bad = -1;
    for (int i = 1; i <= m; ++i) {
        char op;
        cin >> op;
        if (op == '?') { ++wild; continue; }
        int x;
        cin >> x;
        if (bad != -1) continue;
        if (op == 'I') {
            if (inside[x] == 1) { bad = i; continue; }
            inside[x] = 1;
        } else {
            if (inside[x] == 1) { inside[x] = 0; }
            else if (wild > 0) { --wild; }
            else { bad = i; }
        }
    }
    cout << bad << '\n';
    return 0;
}
// Time: O(m), Memory: O(m)
