#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int caseNo = 1;
    while (getline(cin, s)) {
        if (!s.empty() && s.back() == '\r') s.pop_back();
        if (s.empty()) break;
        int n = (int)s.size();
        int bestCost = INT_MAX, bestLen = 0;
        for (int l = 0; l < n; ++l) {
            for (int r = l; r < n; ++r) {
                string T = s.substr(l, r - l + 1);
                int m = (int)T.size();
                int base = n - m;
                int bestAdd = INT_MAX, bestL = 0;
                // character centers
                for (int k = 0; k < m; ++k) {
                    int dL = k, dR = m - 1 - k;
                    bool ok = true;
                    for (int j = 1; j <= min(dL, dR); ++j) {
                        if (T[k - j] != T[k + j]) { ok = false; break; }
                    }
                    if (ok) {
                        int add = abs(dL - dR);
                        int L = m + add;
                        if (add < bestAdd || (add == bestAdd && L > bestL)) {
                            bestAdd = add; bestL = L;
                        }
                    }
                }
                // gap centers between k and k+1
                for (int k = 0; k + 1 < m; ++k) {
                    int dL = k + 1, dR = m - 1 - k;
                    bool ok = true;
                    for (int j = 0; j < min(dL, dR); ++j) {
                        if (T[k - j] != T[k + 1 + j]) { ok = false; break; }
                    }
                    if (ok) {
                        int add = abs(dL - dR);
                        int L = m + add;
                        if (add < bestAdd || (add == bestAdd && L > bestL)) {
                            bestAdd = add; bestL = L;
                        }
                    }
                }
                int cost = base + bestAdd;
                if (cost < bestCost || (cost == bestCost && bestL > bestLen)) {
                    bestCost = cost; bestLen = bestL;
                }
            }
        }
        cout << "Case " << caseNo << ", sequence = " << s
             << ", cost = " << bestCost
             << ", length = " << bestLen << "\n";
        caseNo++;
    }
    return 0;
}
