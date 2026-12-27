#include <bits/stdc++.h>
using namespace std;

// UOFTBB - Attack of the Bloons

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int L, N;
        cin >> L >> N;
        vector<long long> diff(L + 2, 0); // difference array for damage

        for (int i = 0; i < N; ++i) {
            int Ci, Ri, Di;
            cin >> Ci >> Ri >> Di;
            int l = max(1, Ci - Ri);
            int r = min(L, Ci + Ri);
            diff[l] += Di;
            if (r + 1 <= L) diff[r + 1] -= Di;
        }

        // Build per-cell damage
        vector<long long> damage(L + 2, 0);
        for (int i = 1; i <= L; ++i) {
            damage[i] = damage[i - 1] + diff[i];
        }

        // Build prefix sum of damage for cumulative damage
        vector<long long> prefix(L + 2, 0);
        for (int i = 1; i <= L; ++i) {
            prefix[i] = prefix[i - 1] + damage[i];
        }

        int M;
        cin >> M;
        while (M--) {
            long long Hi;
            cin >> Hi;
            // Binary search for first cell where cumulative damage >= Hi
            int left = 1, right = L, ans = -1;
            while (left <= right) {
                int mid = (left + right) / 2;
                if (prefix[mid] >= Hi) {
                    ans = mid;
                    right = mid - 1;
                } else {
                    left = mid + 1;
                }
            }
            if (ans == -1) {
                cout << "Bloon leakage\n";
            } else {
                cout << ans << '\n';
            }
        }
    }
    return 0;
}
