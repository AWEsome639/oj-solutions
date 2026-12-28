#include <bits/stdc++.h>
using namespace std;
static string addBig(const string& a, const string& b) {
    int i = (int)a.size() - 1, j = (int)b.size() - 1, carry = 0;
    string r;
    while (i >= 0 || j >= 0 || carry) {
        int s = carry;
        if (i >= 0) s += a[i--] - '0';
        if (j >= 0) s += b[j--] - '0';
        r.push_back(char('0' + (s % 10)));
        carry = s / 10;
    }
    reverse(r.begin(), r.end());
    if (r.empty()) r = "0";
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    while (cin >> s) {
        if ((int)s.size() == 1) break;
        int N = (int)s.size();
        vector<vector<int>> lcp(N + 1, vector<int>(N + 1, 0));
        for (int i = N - 1; i >= 0; i--)
            for (int j = N - 1; j >= 0; j--)
                if (s[i] == s[j]) lcp[i][j] = 1 + lcp[i + 1][j + 1];
        auto lessSub = [&](int a, int la, int b, int lb) -> bool {
            int mn = min(la, lb);
            int l = min(lcp[a][b], mn);
            if (l == mn) return la < lb;
            return s[a + l] < s[b + l];
        };
        vector<vector<int>> dpMax(N + 1, vector<int>(N + 1, -1));
        vector<vector<string>> dpCnt(N + 1, vector<string>(N + 1, "0"));
        vector<vector<int>> bestLen(N + 1, vector<int>(N + 1, -1));
        for (int prev = 0; prev < N; prev++) {
            dpMax[N][prev] = 0;
            dpCnt[N][prev] = "1";
        }
        for (int pos = N - 1; pos >= 1; pos--) {
            for (int prev = 0; prev < pos; prev++) {
                int best = -1;
                string cnt = "0";
                int bl = -1;
                int prevLen = pos - prev;
                for (int L = 2; pos + L <= N; L++) {
                    if (prevLen < 1) continue;
                    if (!lessSub(prev, prevLen, pos, L)) continue;
                    int rest = dpMax[pos + L][pos];
                    if (rest < 0) continue;
                    int cand = 1 + rest;
                    if (cand > best) {
                        best = cand;
                        cnt = dpCnt[pos + L][pos];
                        bl = L;
                    } else if (cand == best) {
                        cnt = addBig(cnt, dpCnt[pos + L][pos]);
                        if (bl == -1 || lessSub(pos, L, pos, bl)) bl = L;
                    }
                }
                dpMax[pos][prev] = best;
                dpCnt[pos][prev] = cnt;
                bestLen[pos][prev] = bl;
            }
        }
        int best = -1;
        string totalCnt = "0";
        int firstLen = -1;
        for (int L = 2; L <= N; L++) {
            int rest = dpMax[L][0];
            if (rest < 0) continue;
            int cand = 1 + rest;
            if (cand > best) {
                best = cand;
                totalCnt = dpCnt[L][0];
                firstLen = L;
            } else if (cand == best) {
                totalCnt = addBig(totalCnt, dpCnt[L][0]);
                if (firstLen == -1 || lessSub(0, L, 0, firstLen)) firstLen = L;
            }
        }
        cout << best << ' ' << totalCnt << '\n';
        int pos = 0, len = firstLen;
        bool firstWord = true;
        while (pos < N) {
            if (!firstWord) cout << ' ';
            firstWord = false;
            cout << s.substr(pos, len);
            int nxt = pos + len;
            if (nxt < N) {
                int prev = pos;
                pos = nxt;
                len = bestLen[pos][prev];
            } else break;
        }
        cout << '\n';
    }
    return 0;
}
