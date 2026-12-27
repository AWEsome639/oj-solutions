#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int w, i, n, g;
    cin >> w >> i >> n >> g;

    // map letter to index: W=0, I=1, N=2, G=3
    auto idx = [](char c) -> int {
        if (c == 'W') return 0;
        if (c == 'I') return 1;
        if (c == 'N') return 2;
        return 3; // 'G'
    };

    // rules[4][4][4] : rules[L][B][C] = true if L can be replaced by BC
    bool rules[4][4][4] = {false};

    // read W rules
    for (int k = 0; k < w; ++k) {
        string s;
        cin >> s;
        int b = idx(s[0]);
        int c = idx(s[1]);
        rules[0][b][c] = true;
    }
    // read I rules
    for (int k = 0; k < i; ++k) {
        string s;
        cin >> s;
        int b = idx(s[0]);
        int c = idx(s[1]);
        rules[1][b][c] = true;
    }
    // read N rules
    for (int k = 0; k < n; ++k) {
        string s;
        cin >> s;
        int b = idx(s[0]);
        int c = idx(s[1]);
        rules[2][b][c] = true;
    }
    // read G rules
    for (int k = 0; k < g; ++k) {
        string s;
        cin >> s;
        int b = idx(s[0]);
        int c = idx(s[1]);
        rules[3][b][c] = true;
    }

    string name;
    cin >> name;
    int L = (int)name.size();

    // comb[mask1][mask2] = mask of possible parent letters
    int comb[16][16];
    for (int m1 = 0; m1 < 16; ++m1) {
        for (int m2 = 0; m2 < 16; ++m2) {
            int res = 0;
            for (int p = 0; p < 4; ++p) {
                for (int b = 0; b < 4; ++b) {
                    if (!(m1 & (1 << b))) continue;
                    for (int c = 0; c < 4; ++c) {
                        if (!(m2 & (1 << c))) continue;
                        if (rules[p][b][c]) {
                            res |= (1 << p);
                        }
                    }
                }
            }
            comb[m1][m2] = res;
        }
    }

    // can[l][r] : bitmask of possible letters for substring [l, r]
    vector<vector<int>> can(L, vector<int>(L, 0));
    for (int pos = 0; pos < L; ++pos) {
        can[pos][pos] = (1 << idx(name[pos]));
    }

    for (int len = 2; len <= L; ++len) {
        for (int l = 0; l + len - 1 < L; ++l) {
            int r = l + len - 1;
            int mask = 0;
            for (int m = l; m < r; ++m) {
                int left = can[l][m];
                int right = can[m+1][r];
                mask |= comb[left][right];
            }
            can[l][r] = mask;
        }
    }

    int finalMask = can[0][L-1];
    string ans;
    const string letters = "WING";
    for (int p = 0; p < 4; ++p) {
        if (finalMask & (1 << p)) {
            ans.push_back(letters[p]);
        }
    }

    if (ans.empty()) {
        cout << "The name is wrong!\n";
    } else {
        cout << ans << "\n";
    }

    return 0;
}
