#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    while (cin >> N) {
        vector<long long> piles(N);
        long long mn = LLONG_MAX;

        for (int i = 0; i < N; ++i) {
            cin >> piles[i];
            mn = min(mn, piles[i]);
        }

        long long step = (long long)N + 1;
        long long reduce = (mn / step) * step;

        for (long long &x : piles) {
            x -= reduce;
        }

        sort(piles.begin(), piles.end());

        bool canMove = true;
        for (int i = 0; i < N; ++i) {
            if (piles[i] < (long long)i + 1) {
                canMove = false;
                break;
            }
        }

        cout << (canMove ? 'N' : 'S') << '\n';
    }

    return 0;
}
