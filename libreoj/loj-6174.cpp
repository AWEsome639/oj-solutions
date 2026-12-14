#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        char sa[100005], sb[100005];
        scanf("%s %s", sa, sb);
        long long cnt[4] = {0, 0, 0, 0};
        for (int i = 0; sa[i]; i++) {
            if (sa[i] == 'A') cnt[0]++;
            else if (sa[i] == 'C') cnt[1]++;
            else if (sa[i] == 'G') cnt[2]++;
            else cnt[3]++;
        }
        for (int i = 0; sb[i]; i++) {
            if (sb[i] == 'A') cnt[0]++;
            else if (sb[i] == 'C') cnt[1]++;
            else if (sb[i] == 'G') cnt[2]++;
            else cnt[3]++;
        }
        long long ans = 0;
        for (int c = 0; c < 4; c++) ans += cnt[c] / 2;
        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O(|a|+|b|), Memory: O(max len)
