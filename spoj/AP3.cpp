#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;
using u128 = __uint128_t;

long double ld_abs(long double x) { return x < 0 ? -x : x; }

long double ld_sqrt(long double x) {
    if (x <= 0) return 0;
    long double r = x;
    for (int i = 0; i < 100; ++i) {
        if (r == 0) break;
        long double nr = 0.5L * (r + x / r);
        if (ld_abs(nr - r) < 1e-18L * ld_abs(r)) { r = nr; break; }
        r = nr;
    }
    return r;
}

long long llroundl_safe(long double x) {
    if (x < 0) return (long long)(x - 0.5L);
    return (long long)(x + 0.5L);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long A_ll, B_ll, S_ll;
        cin >> A_ll >> B_ll >> S_ll;
        i128 A = (i128)A_ll;
        i128 B = (i128)B_ll;
        i128 S = (i128)S_ll;

        long double Af = (long double)A_ll;
        long double Bf = (long double)B_ll;
        long double Sf = (long double)S_ll;

        long long n_ans = -1;
        i128 d_ans = 0;
        i128 a_ans = 0;

        // constant series case
        if (A == B) {
            if (A > 0 && S % A == 0) {
                i128 n_c = S / A;
                if (n_c >= 7 && n_c <= (i128)LLONG_MAX) {
                    n_ans = (long long)n_c;
                    d_ans = 0;
                    a_ans = A;
                }
            }
        }

        if (n_ans == -1) {
            long double a2 = Af + Bf;
            long double a1 = -(7.0L * Af + 5.0L * Bf + 2.0L * Sf);
            long double a0 = 12.0L * Sf;

            long double D = a1 * a1 - 4.0L * a2 * a0;
            if (D < 0) D = 0;
            long double sq = ld_sqrt(D);

            long double q = -0.5L * (a1 + (a1 >= 0 ? 1.0L : -1.0L) * sq);
            long double r1 = 0, r2 = 0;
            if (ld_abs(a2) > 1e-30L) r1 = q / a2;
            if (ld_abs(q) > 1e-30L) r2 = a0 / q;
            else r2 = -a1 / (2.0L * a2);

            vector<long double> roots;
            if (ld_abs(r1) > 1e-30L) roots.push_back(r1);
            if (ld_abs(r2) > 1e-30L) roots.push_back(r2);

            for (long double r : roots) {
                long long center = llroundl_safe(r);
                for (long long cand = center - 3; cand <= center + 3; ++cand) {
                    if (cand < 7) continue;
                    i128 n = (i128)cand;
                    if (n - 6 == 0) continue;
                    if ((B - A) % (n - 6) != 0) continue;
                    i128 d = (B - A) / (n - 6);
                    i128 a = A - 2 * d;
                    if (a <= 0) continue;
                    i128 last = a + (n - 1) * d;
                    if (last <= 0) continue;
                    // sum = n * (a + last) / 2
                    i128 sum_num = n * (a + last);
                    if (sum_num % 2 != 0) continue;
                    i128 sum = sum_num / 2;
                    if (sum == S) {
                        n_ans = cand;
                        d_ans = d;
                        a_ans = a;
                        break;
                    }
                }
                if (n_ans != -1) break;
            }
        }

        // output
        cout << n_ans << "\n";
        for (long long i = 0; i < n_ans; ++i) {
            if (i) cout << " ";
            i128 term = a_ans + (i128)i * d_ans;
            cout << (long long)term;
        }
        cout << "\n";
    }
    return 0;
}
