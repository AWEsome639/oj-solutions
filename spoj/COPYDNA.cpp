#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        string S, T;
        cin >> S >> T;
        int n = (int)T.size();
        if (n == 0) { cout << 0 << "\n"; continue; }
        bool possible = true;
        for (char c : T) if (S.find(c) == string::npos) { possible = false; break; }
        if (!possible) { cout << "impossible\n"; continue; }
        string RS = S;
        reverse(RS.begin(), RS.end());
        if (S.find(T) != string::npos || RS.find(T) != string::npos) {
            cout << 1 << "\n";
            continue;
        }
        // directMax[l] = longest prefix of T[l..] that is substring of S or reverse(S)
        vector<int> directMax(n, 0);
        for (int l = 0; l < n; ++l) {
            string cur;
            for (int k = l; k < n; ++k) {
                cur.push_back(T[k]);
                if (S.find(cur) != string::npos || RS.find(cur) != string::npos)
                    directMax[l] = k - l + 1;
                else break;
            }
        }
        // lcpF[l][s]: max k with T[l..l+k-1] == T[s..s+k-1]
        vector<vector<int>> lcpF(n, vector<int>(n, 0));
        for (int l = 0; l < n; ++l)
            for (int s = 0; s < n; ++s) {
                int k = 0;
                while (l + k < n && s + k < n && T[l + k] == T[s + k]) ++k;
                lcpF[l][s] = k;
            }
        // lcpR[l][e]: max k with T[l+t] == T[e-t] for t=0..k-1 (source interval ending at e, read reversed)
        vector<vector<int>> lcpR(n, vector<int>(n, 0));
        for (int l = 0; l < n; ++l)
            for (int e = 0; e < n; ++e) {
                int k = 0;
                while (l + k < n && e - k >= 0 && T[l + k] == T[e - k]) ++k;
                lcpR[l][e] = k;
            }
        // contrib[a][b][l] = max copy length to target start l from fully built interval [a,b]
        // store as [a][b][l]
        static unsigned char contrib[20][20][20];
        for (int a = 0; a < n; ++a)
            for (int b = a; b < n; ++b)
                for (int l = 0; l < n; ++l) {
                    int best = 0;
                    for (int s = a; s <= b; ++s) {
                        int kf = min(lcpF[l][s], b - s + 1);
                        if (kf > best) best = kf;
                        int kr = min(lcpR[l][s], s - a + 1);
                        if (kr > best) best = kr;
                    }
                    contrib[a][b][l] = (unsigned char)best;
                }
        int total = 1 << n;
        vector<int> dist(total, -1);
        vector<int> q(total);
        int qh = 0, qt = 0;
        dist[0] = 0;
        q[qt++] = 0;
        int full = total - 1;
        int answer = -1;
        while (qh < qt) {
            int mask = q[qh++];
            int d = dist[mask];
            if (mask == full) { answer = d; break; }
            unsigned char maxLen[20];
            for (int l = 0; l < n; ++l) maxLen[l] = (unsigned char)directMax[l];
            // find maximal runs of set bits
            int pos = 0;
            while (pos < n) {
                if (!(mask & (1 << pos))) { ++pos; continue; }
                int a = pos;
                while (pos < n && (mask & (1 << pos))) ++pos;
                int b = pos - 1;
                for (int l = 0; l < n; ++l) {
                    unsigned char v = contrib[a][b][l];
                    if (v > maxLen[l]) maxLen[l] = v;
                }
            }
            for (int l = 0; l < n; ++l) {
                int len = maxLen[l];
                if (len <= 0) continue;
                int bits = ((1 << len) - 1) << l;
                int nm = mask | bits;
                if (nm != mask && dist[nm] == -1) {
                    dist[nm] = d + 1;
                    q[qt++] = nm;
                }
            }
        }
        if (answer == -1) cout << "impossible\n";
        else cout << answer << "\n";
    }
    return 0;
}
