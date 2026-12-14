#include <bits/stdc++.h>
using namespace std;

long long gcd(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    vector<int> c(N + 1);
    for (int i = 1; i <= N; i++) scanf("%d", &c[i]);

    vector<int> cnt(N + 2, 0);
    long long last = 0;
    for (int i = 0; i < M; i++) {
        long long le, re;
        scanf("%lld %lld", &le, &re);
        long long L = ((le + last - 1) % N + N) % N + 1;
        long long R = ((re - last - 1) % N + N) % N + 1;
        if (L > R) swap(L, R);

        vector<int> touched;
        long long same = 0;
        for (int p = (int)L; p <= (int)R; p++) {
            int col = c[p];
            if (cnt[col] == 0) touched.push_back(col);
            same += cnt[col];
            cnt[col]++;
        }
        long long len = R - L + 1;
        long long total = len * (len - 1) / 2;
        if (total == 0 || same == 0) {
            printf("0/1\n");
            last = 1;
        } else {
            long long g = gcd(same, total);
            long long a = same / g, b = total / g;
            printf("%lld/%lld\n", a, b);
            last = a + b;
        }
        for (int col : touched) cnt[col] = 0;
    }
    return 0;
}
// Time: O(N*M), Memory: O(N)
