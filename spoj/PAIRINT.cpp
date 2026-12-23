#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long pw[12];
    pw[0] = 1;
    for (int i = 1; i < 12; ++i) pw[i] = pw[i - 1] * 10;

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        long long N;
        cin >> N;

        map<long long, string> ans;

        for (int p = 0; p <= 9; ++p) {
            long long P = pw[p];
            long long r = N % P;
            long long q = N / P;

            for (int kind = 0; kind < 2; ++kind) {
                long long twoT, A;

                if (kind == 0) {
                    if (r % 2 != 0) continue;
                    twoT = r;
                    A = q;
                } else {
                    if ((r + P) % 2 != 0) continue;
                    twoT = r + P;
                    if (twoT >= 2 * P) continue;
                    A = q - 1;
                }

                long long T = twoT / 2;
                if (A < 0) continue;

                long long H = A / 11;
                long long d = A % 11;

                if (d > 9) continue;
                if (H == 0 && (d == 0 || p == 0)) continue;

                long long X = H * pw[p + 1] + d * P + T;
                if (X < 10 || X > N) continue;

                string s = to_string(X);
                int L = (int)s.size();
                if (p >= L) continue;

                string Ys = s.substr(0, L - 1 - p) + s.substr(L - p);
                if (stoll(Ys) == N - X) {
                    ans[X] = Ys;
                }
            }
        }

        cout << ans.size() << '\n';
        for (const auto &kv : ans) {
            cout << kv.first << " + " << kv.second << " = " << N << '\n';
        }
    }

    return 0;
}
