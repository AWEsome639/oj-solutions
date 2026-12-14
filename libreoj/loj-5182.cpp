#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    map<int, long long> cnt;
    int mx = 0;
    for (int i = 0; i < n; i++) {
        int a;
        scanf("%d", &a);
        cnt[a]++;
        mx = max(mx, a);
    }
    for (int a = 0; a <= mx + 60; a++) {
        long long c = cnt[a];
        if (c >= 2) cnt[a + 1] += c / 2;
        if (c % 2 == 0) cnt[a] = 0;
    }
    int ans = 0;
    for (auto &p : cnt) {
        if (p.second > 0) ans = p.first;
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(n log n), Memory: O(n)
