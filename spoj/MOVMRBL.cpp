#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll INF = (1LL << 60);

// fullGame[n][k]: minimum moves to finish with one marble at k and all other slots empty
// addGame[n][k] : minimum moves to stop when a marble first reaches k
static ll fullGame[16][1 << 15];
static ll addGame[16][1 << 15];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    vector<int> N(t), K(t);
    int maxN = 1, maxK = 1;

    for (int i = 0; i < t; ++i) {
        cin >> N[i] >> K[i];
        maxN = max(maxN, N[i]);
        maxK = max(maxK, K[i]);
    }

    for (int n = 0; n <= maxN; ++n) {
        for (int k = 0; k <= maxK; ++k) {
            fullGame[n][k] = INF;
            addGame[n][k] = INF;
        }
    }

    for (int n = 1; n <= maxN; ++n) {
        fullGame[n][1] = 1;
        addGame[n][1] = 1;
    }

    for (int n = 2; n <= maxN; ++n) {
        // Compute the full game values.
        int limitFull = min(maxK, 1 << (n - 1));

        for (int k = 2; k <= limitFull; ++k) {
            int lo = max(1, k - (1 << (n - 2)));
            int hi = min(k - 1, 1 << (n - 2));

            // The objective is unimodal; find its minimum by binary search on the slope.
            int l = lo, r = hi;
            while (l < r) {
                int mid = (l + r) >> 1;

                ll v1 = fullGame[n][mid]
                      + fullGame[n - 1][k - mid]
                      + fullGame[n - 1][mid];

                ll v2 = fullGame[n][mid + 1]
                      + fullGame[n - 1][k - mid - 1]
                      + fullGame[n - 1][mid + 1];

                if (v1 <= v2) r = mid;
                else l = mid + 1;
            }

            fullGame[n][k] = fullGame[n][l]
                           + fullGame[n - 1][k - l]
                           + fullGame[n - 1][l];
        }

        // Compute the addition game values.
        int limitAdd = min(maxK, (1 << n) - 1);

        for (int k = 2; k <= limitAdd; ++k) {
            int lo = max(1, k - ((1 << (n - 1)) - 1));
            int hi = min(k - 1, 1 << (n - 1));

            int l = lo, r = hi;
            while (l < r) {
                int mid = (l + r) >> 1;

                ll v1 = fullGame[n][mid] + addGame[n - 1][k - mid];
                ll v2 = fullGame[n][mid + 1] + addGame[n - 1][k - mid - 1];

                if (v1 <= v2) r = mid;
                else l = mid + 1;
            }

            addGame[n][k] = fullGame[n][l] + addGame[n - 1][k - l];
        }
    }

    for (int i = 0; i < t; ++i) {
        int n = N[i], k = K[i];

        ll total = addGame[n][k];

        // At the end of an optimal game, the board contains min(n, k) marbles.
        ll remaining = min(n, k);

        ll puts = (total + remaining) / 2;
        ll removes = (total - remaining) / 2;

        cout << puts << ' ' << removes << '\n';
    }

    return 0;
}
