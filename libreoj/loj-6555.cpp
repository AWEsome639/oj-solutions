#include <bits/stdc++.h>
using namespace std;
static const int MAXN = 1000000;
static int cnt[MAXN + 2];
int main() {
    for (long long a = 1; a * a * a <= MAXN; a++)
        for (long long b = a + 1; a * b * b <= MAXN; b++)
            for (long long c = b + 1; a * b * c <= MAXN; c++)
                cnt[a * b * c]++;
    for (int i = 1; i <= MAXN; i++) cnt[i] += cnt[i - 1];
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        printf("%d\n", cnt[n]);
    }
    return 0;
}
