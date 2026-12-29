#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    bool firstCase = true;
    while (cin >> n) {
        vector<long long> s(n + 1);
        for (int i = 1; i <= n; i++) cin >> s[i];
        // rank 1 = highest score, target order: 1,2,...,n
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 1);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return s[a] > s[b]; });
        vector<int> p(n + 2, 0), pos(n + 2, 0);
        for (int r = 1; r <= n; r++) {
            p[r] = idx[r - 1]; // temporarily store player index? no: we need permutation value=rank at position
        }
        // Build p[position] = rank (1 = highest)
        vector<int> rankOfPlayer(n + 1);
        for (int r = 1; r <= n; r++) rankOfPlayer[idx[r - 1]] = r;
        for (int i = 1; i <= n; i++) { p[i] = rankOfPlayer[i]; pos[p[i]] = i; }
        p[n + 1] = n + 1;
        vector<int> posp(n + 2, 0);
        for (int i = 1; i <= n; i++) {
            int cnt = 0;
            for (int k = 1; k < i; k++) if (pos[k] < pos[i]) cnt++;
            posp[i] = 1 + cnt;
        }
        const long long INF = (long long)4e18;
        int N = n + 2;
        vector<long long> nextRow(N, INF), curRow(N, INF);
        vector<int> nextJ((size_t)(n + 2) * (n + 2), 0);
        auto at = [&](int i, int j) -> int& { return nextJ[(size_t)i * (n + 2) + j]; };
        nextRow[n + 1] = 0;
        for (int j = 1; j <= n; j++) nextRow[j] = INF;
        for (int i = n; i >= 1; i--) {
            fill(curRow.begin(), curRow.end(), INF);
            // move i
            int pdest = 1;
            for (int j = 1; j <= n + 1; j++) {
                if (j <= n && p[j] < i) pdest++;
                curRow[j] = nextRow[j] + posp[i] + pdest;
                at(i, j) = j; // move, next state same j
            }
            // stay
            long long extra = 0;
            for (int j = pos[i] + 1; j <= n + 1; j++) {
                long long cand = nextRow[j] + extra;
                if (cand < curRow[pos[i]]) {
                    curRow[pos[i]] = cand;
                    at(i, pos[i]) = j; // stay, next state j
                }
                if (j <= n && p[j] < i) extra += (i - p[j]);
            }
            nextRow = curRow;
            // fix: at(i,j) for move was set to j; for j==pos[i] stay override above happened before nextRow swap? at() uses i row fine.
        }
        // best initial j
        int bestj = 1;
        for (int j = 2; j <= n + 1; j++) if (nextRow[j] < nextRow[bestj]) bestj = j;
        vector<char> moved(n + 1, 0);
        int j = bestj;
        for (int i = 1; i <= n; i++) {
            int nj = at(i, j);
            if (nj == j) moved[i] = 1; else moved[i] = 0;
            j = nj;
        }
        // simulate moves: i from n down to 1
        vector<int> arr(n + 1);
        for (int i = 1; i <= n; i++) arr[i] = p[i];
        vector<pair<int,int>> ops;
        for (int i = n; i >= 1; i--) {
            if (!moved[i]) continue;
            int from = -1;
            for (int k = 1; k <= n; k++) if (arr[k] == i) { from = k; break; }
            int to;
            if (i == n) to = n;
            else {
                int pnext = -1;
                for (int k = 1; k <= n; k++) if (arr[k] == i + 1) { pnext = k; break; }
                to = (from < pnext) ? (pnext - 1) : pnext;
            }
            if (from == to || from < 0 || to < 1 || to > n) continue;
            int x = arr[from];
            for (int k = from; k < to; k++) arr[k] = arr[k + 1];
            for (int k = from; k > to; k--) arr[k] = arr[k - 1];
            arr[to] = x;
            ops.push_back({from, to});
        }
        if (!firstCase) { /* nothing extra */ }
        firstCase = false;
        cout << ops.size() << "\n";
        for (auto &op : ops) cout << op.first << " " << op.second << "\n";
    }
    return 0;
}
