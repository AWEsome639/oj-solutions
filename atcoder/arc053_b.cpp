#include <cstdio>
#include <cstring>

int main() {
    char s[100005];
    if (scanf("%100000s", s) != 1) return 0;
    int cnt[26] = {0};
    for (int i = 0; s[i]; ++i) ++cnt[s[i] - 'a'];
    long long pairs = 0;
    int odd = 0, len = 0;
    for (int c = 0; c < 26; ++c) {
        pairs += cnt[c] / 2;
        if (cnt[c] % 2 == 1) ++odd;
        len += cnt[c];
    }
    if (odd == 0) printf("%d\n", len);
    else printf("%lld\n", 2LL * (pairs / odd) + 1);
    return 0;
}
