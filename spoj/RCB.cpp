/* RCB - Richest_Beggar */
#include <cstdio>
#include <vector>

int main() {
    int N, k;
    if (scanf("%d %d", &N, &k) != 2) return 0;
    std::vector<int> diff(N + 2, 0);
    for (int i = 0; i < k; i++) {
        int l, r;
        scanf("%d %d", &l, &r);
        if (l < 1) l = 1;
        if (r > N) r = N;
        if (l > r) continue;
        diff[l]++;
        diff[r + 1]--;
    }
    std::vector<int> a(N + 1, 0);
    int mx = 0;
    for (int i = 1; i <= N; i++) {
        a[i] = a[i - 1] + diff[i];
        if (a[i] > mx) mx = a[i];
    }
    printf("%d\n", mx);
    bool first = true;
    for (int i = 1; i <= N; i++) {
        if (a[i] == mx) {
            if (!first) printf(" ");
            printf("%d", i);
            first = false;
        }
    }
    printf("\n");
    return 0;
}
