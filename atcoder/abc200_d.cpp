#include <bits/stdc++.h>
using namespace std;
int main() {
    int N; scanf("%d", &N);
    vector<long long> A(N);
    for (auto &x : A) scanf("%lld", &x);
    int lim = min(N, 8);
    int seen[200]; for (int i = 0; i < 200; i++) seen[i] = -1;
    for (int mask = 1; mask < (1 << lim); mask++) {
        int r = 0;
        for (int i = 0; i < lim; i++) if (mask >> i & 1) r = (r + A[i]) % 200;
        if (seen[r] >= 0) {
            vector<int> b, c;
            for (int i = 0; i < lim; i++) if (seen[r] >> i & 1) b.push_back(i + 1);
            for (int i = 0; i < lim; i++) if (mask >> i & 1) c.push_back(i + 1);
            printf("Yes\n");
            printf("%d", (int)b.size()); for (int x : b) printf(" %d", x); printf("\n");
            printf("%d", (int)c.size()); for (int x : c) printf(" %d", x); printf("\n");
            return 0;
        }
        seen[r] = mask;
    }
    printf("No\n");
    return 0;
}
