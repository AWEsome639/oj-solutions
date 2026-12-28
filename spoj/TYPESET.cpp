#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    int N;
    int caseNo = 0;
    while (cin >> N) {
        getline(cin, line);
        if (N == 0) break;
        vector<string> rows(N);
        for (int i = 0; i < N; i++) {
            getline(cin, rows[i]);
            if (!rows[i].empty() && rows[i].back() == '\r') rows[i].pop_back();
        }
        vector<string> firstTokens;
        {
            stringstream ss(rows[0]);
            string tok;
            while (ss >> tok) firstTokens.push_back(tok);
        }
        int K = (int)firstTokens.size();
        vector<vector<string>> grids(K, vector<string>(N));
        for (int g = 0; g < K; g++) {
            int w = 0;
            for (int r = 0; r < N; r++) {
                stringstream ss(rows[r]);
                vector<string> toks;
                string tok;
                while (ss >> tok) toks.push_back(tok);
                // fallback for lines where a glyph could be single "."? still token
                if (g < (int)toks.size()) grids[g][r] = toks[g];
                else grids[g][r] = "";
                w = max(w, (int)grids[g][r].size());
            }
            for (int r = 0; r < N; r++) grids[g][r].resize(w, '.');
        }
        vector<vector<vector<int>>> pix(K, vector<vector<int>>(N));
        vector<int> width(K);
        vector<vector<int>> minp(K, vector<int>(N)), maxp(K, vector<int>(N));
        for (int g = 0; g < K; g++) {
            width[g] = (int)grids[g][0].size();
            for (int r = 0; r < N; r++) {
                bool has = false;
                for (int c = 0; c < width[g]; c++) {
                    char ch = grids[g][r][c];
                    if (ch != '.') {
                        pix[g][r].push_back(c);
                        if (!has) { minp[g][r] = c; has = true; }
                        maxp[g][r] = c;
                    }
                }
            }
        }
        vector<long long> off(K, 0);
        for (int j = 1; j < K; j++) {
            bool any = false;
            long long best = LLONG_MIN;
            for (int i = 0; i < j; i++) {
                for (int r = 0; r < N; r++) {
                    if (!pix[i][r].empty() && !pix[j][r].empty()) {
                        long long val = off[i] + maxp[i][r] - minp[j][r] + 2;
                        if (!any || val > best) { best = val; any = true; }
                    }
                }
            }
            off[j] = any ? best : 0;
        }
        long long minoff = off[0], maxx = 0;
        for (int j = 0; j < K; j++) {
            minoff = min(minoff, off[j]);
            maxx = max(maxx, off[j] + width[j]);
        }
        int W = (int)(maxx - minoff);
        vector<string> out(N, string(W, '.'));
        for (int g = 0; g < K; g++) {
            int o = (int)(off[g] - minoff);
            for (int r = 0; r < N; r++)
                for (int c = 0; c < width[g]; c++)
                    if (grids[g][r][c] == '#') out[r][o + c] = '#';
        }
        int lo = -1, hi = -1;
        for (int c = 0; c < W; c++) {
            bool vis = false;
            for (int r = 0; r < N; r++) if (out[r][c] == '#') { vis = true; break; }
            if (vis) { if (lo < 0) lo = c; hi = c; }
        }
        cout << (++caseNo) << '\n';
        for (int r = 0; r < N; r++)
            cout << out[r].substr(lo, hi - lo + 1) << '\n';
    }
    return 0;
}
