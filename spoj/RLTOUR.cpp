#include <bits/stdc++.h>
using namespace std;

/*
  RLTOUR - Robert Langdon & Florence

  We are given the multiset of doll heights H[1..N] and an array C[1..N],
  where C[j] is the number of earlier dolls (positions 1..j-1) whose height
  is >= the height at position j.  We must reconstruct a valid ordering.

  Process positions from right to left.  When reconstructing position j,
  the multiset of heights still available is exactly the heights at
  positions 1..j (size j+1).  In a valid solution, the number of available
  elements >= the chosen height equals C[j] + 1 (the C[j] earlier dolls
  plus the current doll itself).  Therefore the value at position j is
  exactly the (C[j] + 1)-th largest element of the remaining multiset,
  i.e. index (size - 1 - C[j]) in ascending order.

  This is the standard inversion-sequence reconstruction, extended to
  handle equal heights (ties work with multiset order).
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        vector<long long> h(N);
        for (int i = 0; i < N; ++i) cin >> h[i];
        vector<int> c(N);
        for (int i = 0; i < N; ++i) cin >> c[i];

        sort(h.begin(), h.end());
        vector<long long> ans(N);
        for (int j = N - 1; j >= 0; --j) {
            int idx = j - c[j]; // size of remaining multiset is j+1
            ans[j] = h[idx];
            h.erase(h.begin() + idx);
        }

        for (int i = 0; i < N; ++i) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }
    return 0;
}
