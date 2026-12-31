#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    std::vector<long long> a(N);
    for (int i = 0; i < N; ++i) scanf("%lld", &a[i]);
    std::sort(a.begin(), a.end());
    std::vector<long long> pref(N + 1, 0);
    for (int i = 0; i < N; ++i) pref[i + 1] = pref[i] + a[i];
    int bad = -1;
    for (int i = 1; i < N; ++i) {
        if (2 * pref[i] < a[i]) bad = i;
    }
    printf("%d\n", bad == -1 ? N : N - bad);
    return 0;
}
