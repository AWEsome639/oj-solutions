#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    if (!(cin >> N >> K)) return 0;

    vector<long long> pref(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        long long x;
        cin >> x;
        pref[i] = pref[i - 1] + x;
    }
    vector<long long> lb(K + 1), ub(K + 1);
    for (int i = 1; i <= K; ++i) cin >> lb[i] >> ub[i];

    const int INF = 60000;
    vector<int> pMin(K + 2, 1), pMax(K + 2, 0);
    long long sumLb = 0, sumUb = 0;
    for (int i = K; i >= 1; --i) {
        sumLb += lb[i];
        sumUb += ub[i];
        int loCount = i;
        int hiCount = N - (K - i);
        long long highP = pref[N] - sumLb;
        if (highP < 0) { pMin[i] = 1; pMax[i] = 0; }
        else {
            long long lowP = pref[N] - sumUb;
            int idxLo = (int)(lower_bound(pref.begin(), pref.end(), lowP) - pref.begin());
            int idxHi = (int)(upper_bound(pref.begin(), pref.end(), highP) - pref.begin()) - 1;
            pMin[i] = max(loCount, idxLo + 1);
            pMax[i] = min(hiCount, idxHi + 1);
        }
        if (pMin[i] > pMax[i]) {
            cout << -1 << '\n';
            return 0;
        }
    }

    vector<vector<uint16_t>> nt(K + 1);
    vector<unsigned char> cur;
    for (int i = K; i >= 1; --i) {
        int lo = pMin[i], hi = pMax[i];
        int width = hi - lo + 1;
        cur.assign(width, 0);

        long long base0 = pref[lo - 1];
        int L = (int)(lower_bound(pref.begin() + lo, pref.end(), base0 + lb[i]) - pref.begin());
        int R = (int)(upper_bound(pref.begin() + lo, pref.end(), base0 + ub[i]) - pref.begin()) - 1;

        for (int p = lo; p <= hi; ++p) {
            long long base = pref[p - 1];
            if (L < p) L = p;
            while (L <= N && pref[L] - base < lb[i]) ++L;
            if (R < p - 1) R = p - 1;
            while (R + 1 <= N && pref[R + 1] - base <= ub[i]) ++R;
            if (L <= R && L <= N) {
                int x;
                if (i == K) {
                    x = (L + 1 <= N + 1) ? (N + 1) : INF;
                } else {
                    int row = i + 1;
                    int q = L + 1;
                    if (q > pMax[row]) x = INF;
                    else {
                        if (q < pMin[row]) q = pMin[row];
                        x = nt[row][q - pMin[row]];
                    }
                }
                if (x <= R + 1) cur[p - lo] = 1;
            }
        }
        nt[i].assign(width + 1, (uint16_t)INF);
        for (int w = width - 1; w >= 0; --w)
            nt[i][w] = cur[w] ? (uint16_t)(lo + w) : nt[i][w + 1];
    }

    auto getNext = [&](int row, int x) -> int {
        if (x > pMax[row]) return INF;
        if (x < pMin[row]) x = pMin[row];
        return nt[row][x - pMin[row]];
    };

    if (getNext(1, 1) != 1) {
        cout << -1 << '\n';
        return 0;
    }

    vector<int> ans;
    ans.reserve(K - 1);
    int start = 1;
    for (int i = 1; i <= K - 1; ++i) {
        long long base = pref[start - 1];
        int L = (int)(lower_bound(pref.begin() + start, pref.end(), base + lb[i]) - pref.begin());
        int R = (int)(upper_bound(pref.begin() + start, pref.end(), base + ub[i]) - pref.begin()) - 1;
        if (L > R || L > N) { cout << -1 << '\n'; return 0; }
        int x = getNext(i + 1, L + 1);
        int q = x - 1;
        if (q > R || q > N) { cout << -1 << '\n'; return 0; }
        ans.push_back(q);
        start = q + 1;
    }
    for (int i = 0; i < (int)ans.size(); ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
