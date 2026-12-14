#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 100005;
int n, m, k;
int d[MAXN];
ll latest[MAXN], down[MAXN], pref[MAXN];
ll arrive[MAXN], depart[MAXN];
int from[MAXN], to[MAXN];
ll start[MAXN];
int station_end[MAXN], stop_end[MAXN];

void rebuild() {
    arrive[1] = 0;
    for (int i = 1; i <= n; i++) {
        depart[i] = max(arrive[i], latest[i]);
        if (i < n) arrive[i + 1] = depart[i] + d[i];
    }
}

void build_end() {
    station_end[n] = n;
    for (int i = n - 1; i >= 2; i--) {
        station_end[i] = i;
        if (arrive[i] > latest[i]) station_end[i] = station_end[i + 1];
    }
    for (int i = 1; i < n; i++) stop_end[i] = station_end[i + 1];
}

int main() {
    scanf("%d %d %d", &n, &m, &k);
    for (int i = 1; i < n; i++) scanf("%d", &d[i]);
    for (int i = 1; i <= m; i++) {
        scanf("%lld %d %d", &start[i], &from[i], &to[i]);
        latest[from[i]] = max(latest[from[i]], start[i]);
        down[to[i]]++;
    }
    for (int i = 1; i <= n; i++) pref[i] = pref[i - 1] + down[i];
    while (k--) {
        rebuild();
        build_end();
        int best = 0, bg = 0;
        for (int i = 1; i < n; i++) {
            if (d[i] == 0) continue;
            int gain = (int)(pref[stop_end[i]] - pref[i]);
            if (gain > bg) { bg = gain; best = i; }
        }
        if (bg == 0) break;
        d[best]--;
    }
    rebuild();
    ll ans = 0;
    for (int i = 1; i <= m; i++) ans += arrive[to[i]] - start[i];
    printf("%lld\n", ans);
    return 0;
}
// Time: O(kn), Memory: O(n+m)
