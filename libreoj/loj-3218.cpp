#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<pair<long long, long long> > A(n), B(n);
        long long sa = 0, sb = 0;
        for (int i = 0; i < n; i++) {
            long long l, a, b;
            scanf("%lld%lld%lld", &l, &a, &b);
            A[i] = make_pair(a, l);
            B[i] = make_pair(b, l);
            sa += l * a;
            sb += l * b;
        }
        bool ok = (sa == sb);
        if (ok) {
            sort(A.begin(), A.end());
            sort(B.begin(), B.end());
            long long remAv = 0, remAm = 0, remBv = 0, remBm = 0;
            for (int i = 0; i < n; i++) {
                remAv += A[i].second;
                remAm += A[i].second * A[i].first;
                remBv += B[i].second;
                remBm += B[i].second * B[i].first;
            }
            int i = 0, j = 0;
            while (i < n || j < n) {
                long long t;
                if (j == n || (i < n && A[i].first <= B[j].first)) t = A[i].first;
                else t = B[j].first;
                while (i < n && A[i].first == t) {
                    remAv -= A[i].second;
                    remAm -= A[i].second * A[i].first;
                    i++;
                }
                while (j < n && B[j].first == t) {
                    remBv -= B[j].second;
                    remBm -= B[j].second * B[j].first;
                    j++;
                }
                long long ca = remAm - t * remAv;
                long long cb = remBm - t * remBv;
                if (ca < cb) { ok = false; break; }
            }
        }
        puts(ok ? "TAK" : "NIE");
    }
    return 0;
}
