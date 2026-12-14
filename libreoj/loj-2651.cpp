#include <bits/stdc++.h>
using namespace std;

struct Sym {
    int tag;       // 0: edge length, 1: vertex angle
    long long a, b;
};

bool eq(const Sym &x, const Sym &y) {
    return x.tag == y.tag && x.a == y.a && x.b == y.b;
}

int main() {
    int Tc;
    scanf("%d", &Tc);
    while (Tc--) {
        int n;
        scanf("%d", &n);
        vector<long long> x(n), y(n);
        for (int i = 0; i < n; i++) scanf("%lld %lld", &x[i], &y[i]);

        vector<long long> dx(n), dy(n);
        for (int i = 0; i < n; i++) {
            int j = (i + 1) % n;
            dx[i] = x[j] - x[i];
            dy[i] = y[j] - y[i];
        }

        vector<Sym> T(2 * n), P(2 * n);
        for (int i = 0; i < n; i++) {
            int j = (i + 1) % n;
            long long cr = dx[i] * dy[j] - dy[i] * dx[j];
            long long dt = dx[i] * dx[j] + dy[i] * dy[j];
            long long len = dx[i] * dx[i] + dy[i] * dy[i];
            T[2 * i]     = {0, len, 0};
            T[2 * i + 1] = {1, cr, dt};
        }
        for (int i = 0; i < n; i++) {
            int j = n - 1 - i;
            int p = (j - 1 + n) % n;
            long long cr = dx[j] * dy[p] - dy[j] * dx[p];
            long long dt = dx[j] * dx[p] + dy[j] * dy[p];
            long long len = dx[j] * dx[j] + dy[j] * dy[j];
            P[2 * i]     = {0, len, 0};
            P[2 * i + 1] = {1, -cr, dt};
        }

        vector<int> fail(2 * n, 0);
        for (int i = 1; i < 2 * n; i++) {
            int k = fail[i - 1];
            while (k > 0 && !eq(P[i], P[k])) k = fail[k - 1];
            if (eq(P[i], P[k])) k++;
            fail[i] = k;
        }

        int ans = 0;
        int k = 0;
        for (int i = 0; i < 4 * n; i++) {
            Sym cur = T[i % (2 * n)];
            while (k > 0 && !eq(cur, P[k])) k = fail[k - 1];
            if (eq(cur, P[k])) k++;
            if (k == 2 * n) {
                int start = i - 2 * n + 1;
                if (start < 2 * n) ans++;
                k = fail[k - 1];
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}
// Time: O(n), Memory: O(n)
