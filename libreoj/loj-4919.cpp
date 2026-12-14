#include <bits/stdc++.h>
using namespace std;

int code(char c) {
    if (c == 'A') return 0;
    if (c == 'C') return 1;
    if (c == 'G') return 2;
    return 3; // T
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S, T;
    cin >> S >> T;
    int n = S.size(), m = T.size();

    // nextT[j][c] = first index >= j holding c, or m
    vector<array<int, 4>> nextT(m + 1);
    for (int c = 0; c < 4; ++c) nextT[m][c] = m;
    for (int j = m - 1; j >= 0; --j) {
        for (int c = 0; c < 4; ++c) nextT[j][c] = nextT[j + 1][c];
        nextT[j][code(T[j])] = j;
    }

    string ans;
    int i = 0, j = 0;
    while (true) {
        bool active[4] = {false, false, false, false};
        for (int c = 0; c < 4; ++c) active[c] = nextT[j][c] < m;

        int p = i;
        while (p < n && !active[code(S[p])]) ++p;
        if (p == n) break;

        int c = code(S[p]);
        int q = nextT[j][c];
        ans.push_back(S[p]);
        i = p + 1;
        j = q + 1;
    }

    cout << ans << '\n';
    return 0;
}
// Time: O(n + m), Memory: O(m)
