#include <bits/stdc++.h>
using namespace std;

// s: input string, 1-indexed
// nxt: KMP failure array
// cnt: cnt[i] = number of non-empty borders of prefix s[1..i]
static char s[1000005];
static int nxt[1000005];
static int cnt[1000005];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        scanf("%s", s + 1);
        int L = (int)strlen(s + 1);

        // Step 1: build nxt array and border counts
        cnt[0] = 0;
        cnt[1] = 1;
        nxt[1] = 0;
        int k = 0;
        for (int i = 2; i <= L; i++) {
            while (k > 0 && s[k + 1] != s[i]) k = nxt[k];
            if (s[k + 1] == s[i]) k++;
            nxt[i] = k;
            // border chain of prefix i = {k} plus border chain of prefix k
            cnt[i] = cnt[k] + 1;
        }

        // Step 2: second pass, keep the longest border that does not overlap
        long long ans = 1;
        k = 0;
        for (int i = 2; i <= L; i++) {
            while (k > 0 && s[k + 1] != s[i]) k = nxt[k];
            if (s[k + 1] == s[i]) k++;
            // shrink until the prefix of length k and the suffix do not overlap
            while (k * 2 > i) k = nxt[k];
            // num[i] = cnt[k], all borders of length <= k are exactly the
            // border chain of prefix k
            ans = ans * (long long)(cnt[k] + 1) % 1000000007LL;
        }

        printf("%lld\n", ans);
    }
    return 0;
}
