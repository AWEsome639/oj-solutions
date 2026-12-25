#include <bits/stdc++.h>
using namespace std;

// LOJ 6744 / THUPC 2021 preliminary "切切糕"
// N cakes with sizes a_i.  Each round Kiana chooses a remaining cake and cuts
// it into two pieces (arbitrary nonnegative real sizes summing to a_i).
// Tinytree observes and may spend one of M priority rights: if she spends,
// she takes the larger piece (Kiana gets the smaller); if she does not (or has
// no rights left), Kiana takes the larger piece and Tinytree gets the smaller.
// Both play optimally to maximize their own total.  Output Kiana's final total.
//
// Let f[i][j] be Kiana's optimal final total when the remaining cakes are the
// sorted suffix a[i..n] and Tinytree still has j priority rights, with cakes
// played in nondecreasing order.  (Public editorial: sorting ascending is an
// optimal order for Kiana; playing small cakes first reduces the threat of the
// priority rights because Tinytree must decide whether to save them for larger
// cakes.)  For cake a = a[i], let A = f[i+1][j] (opponent keeps j rights after
// declining) and B = f[i+1][j-1] (opponent used one right now).  Since more
// rights can only help Tinytree, A <= B.  If Kiana cuts the cake so that she
// gets y (0 <= y <= a/2) when Tinytree takes the larger piece, then:
//   Tinytree spends a right: Kiana gets y + B   (suffix with j-1 rights)
//   Tinytree declines:        Kiana gets (a-y) + A (suffix with j rights)
// Tinytree minimizes Kiana's total, so Kiana chooses y in [0,a/2] maximizing
// min(y+B, a-y+A).  The two lines meet at y0 = (a + A - B)/2.
//   If B - A >= a, then y0 <= 0: the min is a-y+A, maximized at y=0 -> a+A.
//   Otherwise y0 in (0, a/2] (for A <= B), and the optimum is the meeting
//   value B + (a - B + A)/2.
// With no rights left (j=0), Kiana takes every whole cake: f[i][0]=sum suffix.
// Computing i from n down to 1 and keeping only two rows gives O(NM) time,
// O(M) memory.  Long double avoids precision loss in repeated halving.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long double> a(N + 1);
    for (int i = 1; i <= N; ++i) {
        long long x;
        cin >> x;
        a[i] = (long double)x;
    }
    sort(a.begin() + 1, a.end());
    vector<long double> nxt(M + 1, 0.0L), cur(M + 1, 0.0L);
    for (int i = N; i >= 1; --i) {
        cur[0] = nxt[0] + a[i];
        for (int j = 1; j <= M; ++j) {
            long double A = nxt[j];
            long double B = nxt[j - 1];
            if (B - A <= a[i]) cur[j] = B + (a[i] - B + A) / 2.0L;
            else cur[j] = A + a[i];
        }
        swap(cur, nxt);
    }
    cout << fixed << setprecision(6) << nxt[M] << "\n";
    return 0;
}
