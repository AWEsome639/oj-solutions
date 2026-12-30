#include <bits/stdc++.h>
using namespace std;

/*
  GCJ101C - Load Testing

  Knowing that the site supports at least L people and cannot yet support P
  people, one binary test can branch the possible capacity interval.  After
  t optimally chosen tests, the worst-case multiplicative uncertainty is
  (P/L)^(1 / 2^t), so we need

      (P / L)^(1 / 2^t) <= C   <=>   P <= L * C^(2^t).

  With need = ceil(P / L), the answer is the smallest t >= 0 such that
  C^(2^t) >= need.  Start with factor = C, and repeatedly square factor
  while it is still smaller than need, counting the number of squarings.
  Since P <= 1e9, need <= 1e9 and __int128 safely holds every intermediate
  value.
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        long long L, P, C;
        cin >> L >> P >> C;
        long long need = (P + L - 1) / L; // ceil(P / L), fits in 1e9
        __int128 factor = C;
        int ans = 0;
        while (factor < need) {
            factor *= factor;
            ++ans;
        }
        cout << "Case #" << tc << ": " << ans << '\n';
    }
    return 0;
}
