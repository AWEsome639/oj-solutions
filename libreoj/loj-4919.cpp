#include <bits/stdc++.h>
using namespace std;

int code(char c) {
    if (c == 'A') return 0;
    if (c == 'C') return 1;
    if (c == 'G') return 2;
    return 3; // T
}

int main() {
    string S, T;
    if (!(cin >> S >> T)) return 0;
    int n = (int)S.size(), m = (int)T.size();
    vector<array<int, 4> > nextS(n + 1), nextT(m + 1);
    for (int c = 0; c < 4; c++) nextS[n][c] = n;
    for (int i = n - 1; i >= 0; i--) {
        nextS[i] = nextS[i + 1];
        nextS[i][code(S[i])] = i;
    }
    for (int c = 0; c < 4; c++) nextT[m][c] = m;
    for (int i = m - 1; i >= 0; i--) {
        nextT[i] = nextT[i + 1];
        nextT[i][code(T[i])] = i;
    }
    // Build the answer from both ends: keep a tentative prefix extended greedily
    // with earliest positions (the "front") inside the window that the already
    // committed suffix (matched from the right, latest positions) still allows.
    vector<pair<int, int> > pos;
    pos.push_back(make_pair(-1, -1));
    int LS = n - 1, LT = m - 1;
    string ans;
    while (true) {
        int xs = pos.back().first, xt = pos.back().second;
        bool extended = false;
        for (int c = 0; c < 4; c++) {
            int ps = nextS[xs + 1][c], pt = nextT[xt + 1][c];
            if (ps <= LS && pt <= LT) {
                pos.push_back(make_pair(ps, pt));
                extended = true;
                break;
            }
        }
        if (extended) continue;
        if (pos.size() == 1) break;
        pos.pop_back();
        char ch = S[xs];
        ans.push_back(ch);
        while (S[LS] != ch) LS--;
        LS--;
        while (T[LT] != ch) LT--;
        LT--;
    }
    reverse(ans.begin(), ans.end());
    cout << ans << "\n";
    return 0;
}
