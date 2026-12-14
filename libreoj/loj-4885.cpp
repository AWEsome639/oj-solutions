#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (int i = 0; i < h; ++i) cin >> g[i];

    // run[i][c]: consecutive 1s to the right starting at row i, col c
    vector<vector<int>> run(h, vector<int>(w, 0));
    for (int i = 0; i < h; ++i) {
        int cur = 0;
        for (int c = w - 1; c >= 0; --c) {
            if (g[i][c] == '1') ++cur; else cur = 0;
            run[i][c] = cur;
        }
    }

    long long ans = 0;
    for (int c = 0; c < w; ++c) {
        vector<pair<int, int>> st; // (level, count)
        long long cur = 0;
        for (int i = 0; i < h; ++i) {
            int lv = run[i][c];
            if (lv == 0) {
                st.clear();
                cur = 0;
                continue;
            }
            int cnt = 1;
            while (!st.empty() && st.back().first > lv) {
                cur -= (long long)st.back().first * st.back().second;
                cnt += st.back().second;
                st.pop_back();
            }
            st.push_back(make_pair(lv, cnt));
            cur += (long long)lv * cnt;
            if (cur > ans) ans = cur;
        }
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(h*w), Memory: O(h*w)
