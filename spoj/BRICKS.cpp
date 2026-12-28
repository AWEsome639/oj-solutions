#include <bits/stdc++.h>
using namespace std;

static const unsigned long long MOD = 4294967296ULL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int c;
    cin >> c;
    while (c--) {
        string S, T;
        cin >> S >> T;
        int m;
        cin >> m;
        bool allowed[26][26] = {};
        for (int i = 0; i < m; ++i) {
            char a, b;
            cin >> a >> b;
            int x = a - 'a', y = b - 'a';
            allowed[x][y] = allowed[y][x] = true;
        }
        int n = (int)S.size();
        if ((int)T.size() != n) {
            cout << -1 << "\n";
            continue;
        }
        vector<int> cntS(26, 0), cntT(26, 0);
        for (char ch : S) cntS[ch - 'a']++;
        for (char ch : T) cntT[ch - 'a']++;
        bool ok = true;
        for (int i = 0; i < 26; ++i) if (cntS[i] != cntT[i]) { ok = false; break; }
        if (!ok) {
            cout << -1 << "\n";
            continue;
        }
        // reachability check
        vector<vector<int>> posS(26), posT(26);
        for (int i = 0; i < n; ++i) {
            posS[S[i] - 'a'].push_back(i);
            posT[T[i] - 'a'].push_back(i);
        }
        for (int a = 0; a < 26; ++a) {
            for (int b = a + 1; b < 26; ++b) {
                if (allowed[a][b]) continue;
                // projection must be equal as letter sequences
                string projS, projT;
                {
                    int ia = 0, ib = 0;
                    while (ia < (int)posS[a].size() || ib < (int)posS[b].size()) {
                        bool takeA;
                        if (ia == (int)posS[a].size()) takeA = false;
                        else if (ib == (int)posS[b].size()) takeA = true;
                        else takeA = posS[a][ia] < posS[b][ib];
                        projS.push_back(takeA ? char('a' + a) : char('a' + b));
                        if (takeA) ++ia; else ++ib;
                    }
                    ia = 0; ib = 0;
                    while (ia < (int)posT[a].size() || ib < (int)posT[b].size()) {
                        bool takeA;
                        if (ia == (int)posT[a].size()) takeA = false;
                        else if (ib == (int)posT[b].size()) takeA = true;
                        else takeA = posT[a][ia] < posT[b][ib];
                        projT.push_back(takeA ? char('a' + a) : char('a' + b));
                        if (takeA) ++ia; else ++ib;
                    }
                }
                if (projS != projT) { ok = false; break; }
            }
            if (!ok) break;
        }
        if (!ok) {
            cout << -1 << "\n";
            continue;
        }
        // build permutation pos[i] = position in T of matched S[i]
        vector<int> nextPos[26];
        for (int i = 0; i < 26; ++i) nextPos[i] = posT[i];
        vector<int> idx(26, 0);
        vector<int> perm(n);
        for (int i = 0; i < n; ++i) {
            int ch = S[i] - 'a';
            perm[i] = nextPos[ch][idx[ch]++];
        }
        // count inversions modulo 2^32
        unsigned long long inv = 0;
        // Fenwick tree
        vector<int> bit(n + 1, 0);
        auto add = [&](int idx, int val) {
            for (; idx <= n; idx += idx & -idx) bit[idx] += val;
        };
        auto sum = [&](int idx) {
            int res = 0;
            for (; idx > 0; idx -= idx & -idx) res += bit[idx];
            return res;
        };
        for (int i = n - 1; i >= 0; --i) {
            inv += (unsigned long long)sum(perm[i]);
            add(perm[i] + 1, 1);
        }
        cout << (inv % MOD) << "\n";
    }
    return 0;
}
