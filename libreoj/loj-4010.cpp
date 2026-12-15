#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll BIG = (ll)4e18;

template <class T> void ckmin(T &a, T b) { if (b < a) a = b; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    ll T;
    cin >> N >> T;
    vector<ll> times[2];
    for (int i = 0; i < N; ++i) {
        char s; ll t;
        cin >> s >> t;
        times[s == 'B'].push_back(t);
    }
    sort(times[0].begin(), times[0].end());
    sort(times[1].begin(), times[1].end());
    int n0 = (int)times[0].size(), n1 = (int)times[1].size();

    vector<vector<array<ll, 2> > > dp(
        n0 + 1, vector<array<ll, 2> >(n1 + 1, array<ll, 2>{{BIG, BIG}}));
    if (n0 > 0) dp[1][0][0] = 0;
    if (n1 > 0) dp[0][1][1] = 0;

    int sent_so_far[2] = {0, 0};
    ll ans = BIG;

    // Process all states whose latest departure is the next train of `side`
    // departing exactly on time (at its release time).
    auto process_all = [&](int side) {
        const int i = ++sent_so_far[side];
        ll t = times[side][i - 1] + T;
        ll dp2 = BIG, add = 0;
        int cur[2] = {i, 0};

        for (int j = (int)times[side ^ 1].size(); j >= 0; --j) {
            if (j < (int)times[side ^ 1].size() && times[side ^ 1][j] <= t) {
                add += t - times[side ^ 1][j];
                if (cur[1] == 0) cur[1] = j + 1;
            }
            int di = i, dj = j;
            if (side) swap(di, dj);
            ll v = dp[di][dj][side];
            if (v != BIG) {
                // stay on the same side
                if (i < (int)times[side].size()) {
                    int ui = i + 1, uj = j;
                    if (side) swap(ui, uj);
                    ckmin(dp[ui][uj][side], v);
                }
                // or switch sides right after this train
                ckmin(dp2, v + add);
            }
        }

        if (side) swap(cur[0], cur[1]);
        for (int k = 1; k <= N; ++k, t += T) {
            const int s = (side + k) & 1;
            int lim = (int)times[s].size();
            for (; cur[s] < lim && times[s][cur[s]] <= t; ++cur[s]) {
                dp2 += t - times[s][cur[s]];
            }
            if (cur[s] == lim) {
                if (cur[s ^ 1] == (int)times[s ^ 1].size()) ckmin(ans, dp2);
            } else {
                int ui = cur[0] + (s == 0 ? 1 : 0);
                int uj = cur[1] + (s == 1 ? 1 : 0);
                ckmin(dp[ui][uj][s], dp2);
            }
        }
    };

    while (sent_so_far[0] < n0 && sent_so_far[1] < n1) {
        if (times[0][sent_so_far[0]] < times[1][sent_so_far[1]]) process_all(0);
        else process_all(1);
    }
    for (int side = 0; side < 2; ++side)
        while (sent_so_far[side] < (int)times[side].size()) process_all(side);

    cout << ans << '\n';
    return 0;
}
