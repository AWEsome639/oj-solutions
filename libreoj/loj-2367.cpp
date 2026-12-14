#include <bits/stdc++.h>
using namespace std;

int n, m, r, s;
vector<vector<long long>> pref; // pref[i][j] sum of rows 1..i in column j

bool feasible(long long X) {
    // enumerate row partitions: choose r cuts among n-1
    vector<int> cuts;
    cuts.push_back(0);
    cuts.push_back(n);
    function<bool(int)> dfs = [&](int start) -> bool {
        if ((int)cuts.size() == r + 2) {
            // greedy column partition
            int seg = 1;
            vector<long long> cur(r + 1, 0);
            for (int j = 1; j <= m; j++) {
                bool overflow = false;
                for (int b = 0; b <= r; b++) {
                    int top = cuts[b] + 1, bot = cuts[b + 1];
                    long long colSum = pref[bot][j] - pref[top - 1][j];
                    if (cur[b] + colSum > X) { overflow = true; break; }
                }
                if (overflow) {
                    seg++;
                    if (seg > s + 1) return false;
                    fill(cur.begin(), cur.end(), 0);
                }
                for (int b = 0; b <= r; b++) {
                    int top = cuts[b] + 1, bot = cuts[b + 1];
                    long long colSum = pref[bot][j] - pref[top - 1][j];
                    cur[b] += colSum;
                }
            }
            return seg <= s + 1;
        }
        for (int i = start; i <= n - (r + 2 - (int)cuts.size()); i++) {
            cuts.insert(cuts.end() - 1, i);
            if (dfs(i + 1)) return true;
            cuts.erase(cuts.end() - 2);
        }
        return false;
    };
    return dfs(1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> r >> s;
    vector<vector<long long>> a(n + 1, vector<long long>(m + 1, 0));
    pref.assign(n + 1, vector<long long>(m + 1, 0));
    long long total = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> a[i][j];
            total += a[i][j];
        }
    }
    for (int j = 1; j <= m; j++) {
        for (int i = 1; i <= n; i++) {
            pref[i][j] = pref[i - 1][j] + a[i][j];
        }
    }
    long long lo = 0, hi = total, ans = total;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (feasible(mid)) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(2^n * m * r * log(total)), Memory: O(nm)
