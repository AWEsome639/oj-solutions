#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    set<pair<int, int>> seen;
    int x = 0, y = 0;
    seen.insert({x, y});
    for (char c : S) {
        if (c == 'R') ++x;
        else if (c == 'L') --x;
        else if (c == 'U') ++y;
        else if (c == 'D') --y;
        if (seen.count({x, y})) { cout << "Yes\n"; return 0; }
        seen.insert({x, y});
    }
    cout << "No\n";
    return 0;
}
