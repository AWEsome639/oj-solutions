#include <bits/stdc++.h>
using namespace std;

bool win(const vector<string>& g, char c) {
    for (int i = 0; i < 3; ++i) {
        if (g[i][0] == c && g[i][1] == c && g[i][2] == c) return true;
        if (g[0][i] == c && g[1][i] == c && g[2][i] == c) return true;
    }
    if (g[0][0] == c && g[1][1] == c && g[2][2] == c) return true;
    if (g[0][2] == c && g[1][1] == c && g[2][0] == c) return true;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    while (N--) {
        vector<string> g(3);
        for (int i = 0; i < 3; ++i) cin >> g[i];

        int x = 0, o = 0;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (g[i][j] == 'X') ++x;
                else if (g[i][j] == 'O') ++o;
            }
        }

        bool wx = win(g, 'X');
        bool wo = win(g, 'O');

        bool ok = (x == o || x == o + 1);

        if (wx && wo) ok = false;
        if (wx && x != o + 1) ok = false;
        if (wo && x != o) ok = false;

        cout << (ok ? "yes" : "no") << '\n';
    }

    return 0;
}
