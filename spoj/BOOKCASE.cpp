#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<pair<int,int>> books(N);
        int W = 0;
        for (int i = 0; i < N; ++i) {
            cin >> books[i].first >> books[i].second;
            W += books[i].second;
        }
        sort(books.begin(), books.end(), [](const pair<int,int>& a, const pair<int,int>& b) {
            return a.first > b.first;
        });

        vector<int> dp((W+1)*(W+1), INF);
        dp[0] = 0;
        int prefix = 0;

        for (int idx = 0; idx < N; ++idx) {
            int h = books[idx].first;
            int t = books[idx].second;
            vector<int> ndp((W+1)*(W+1), INF);
            for (int w1 = 0; w1 <= prefix; ++w1) {
                for (int w2 = 0; w2 <= prefix - w1; ++w2) {
                    int val = dp[w1*(W+1) + w2];
                    if (val >= INF) continue;
                    int w3 = prefix - w1 - w2;
                    // shelf1
                    int add1 = (w1 == 0 ? h : 0);
                    int nw1 = w1 + t;
                    if (nw1 <= W) {
                        int &ref = ndp[nw1*(W+1) + w2];
                        if (val + add1 < ref) ref = val + add1;
                    }
                    // shelf2
                    int add2 = (w2 == 0 ? h : 0);
                    int nw2 = w2 + t;
                    if (nw2 <= W) {
                        int &ref = ndp[w1*(W+1) + nw2];
                        if (val + add2 < ref) ref = val + add2;
                    }
                    // shelf3
                    int add3 = (w3 == 0 ? h : 0);
                    int &ref = ndp[w1*(W+1) + w2];
                    if (val + add3 < ref) ref = val + add3;
                }
            }
            dp.swap(ndp);
            prefix += t;
        }

        int ans = INF;
        for (int w1 = 1; w1 <= W; ++w1) {
            for (int w2 = 1; w2 <= W - w1; ++w2) {
                int w3 = W - w1 - w2;
                if (w3 < 1) continue;
                int val = dp[w1*(W+1) + w2];
                if (val >= INF) continue;
                int width = max({w1, w2, w3});
                ans = min(ans, val * width);
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
