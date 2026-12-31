#include <cstdio>
#include <vector>

int main() {
    const int LIM = 100000;
    std::vector<char> isp(LIM + 2, 1);
    isp[0] = isp[1] = 0;
    for (int i = 2; (long long)i * i <= LIM; ++i)
        if (isp[i])
            for (long long j = (long long)i * i; j <= LIM; j += i) isp[(size_t)j] = 0;
    std::vector<int> pref(LIM + 2, 0);
    for (int x = 1; x <= LIM; ++x) {
        int ok = 0;
        if (x % 2 == 1 && isp[x] && isp[(x + 1) / 2]) ok = 1;
        pref[x] = pref[x - 1] + ok;
    }
    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    while (Q--) {
        int l, r;
        scanf("%d %d", &l, &r);
        printf("%d\n", pref[r] - pref[l - 1]);
    }
    return 0;
}
