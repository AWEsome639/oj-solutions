#include <bits/stdc++.h>
using namespace std;

int P, L;
vector<int> ranks;

long long pratas_in_time(long long t, int r) {
    long long k = 0;
    while (r * (k + 1) * (k + 2) / 2 <= t) {
        ++k;
    }
    return k;
}

bool enough(long long t) {
    long long total = 0;
    for (int i = 0; i < L; ++i) {
        total += pratas_in_time(t, ranks[i]);
        if (total >= P) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tc;
    cin >> tc;

    while (tc--) {
        cin >> P;
        cin >> L;

        ranks.assign(L, 0);
        for (int i = 0; i < L; ++i) {
            cin >> ranks[i];
        }

        long long lo = 0;
        long long hi = 4LL * P * (P + 1); // 8 * P*(P+1)/2, enough for one rank-8 cook

        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            if (enough(mid)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        cout << lo << "\n";
    }

    return 0;
}
