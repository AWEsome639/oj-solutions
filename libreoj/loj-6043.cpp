#include <bits/stdc++.h>
using namespace std;

const int MaxN = 105;
int n;
int p[MaxN], bel[MaxN], k[MaxN], tmp[MaxN], val[MaxN];
int now;

bool check() {
    for (int i = 1; i <= n; ++i) {
        if (i == bel[i]) tmp[i] = 0;
        val[i] = k[i] * val[bel[i]];
        if (val[i] != 0) {
            now += val[i];
            if (now < 0) return false;
            continue;
        }
        if (k[i] * tmp[bel[i]] < 0) {
            if (--now < 0) return false;
        } else {
            ++now;
        }
        tmp[bel[i]] += k[i];
    }
    return true;
}

void dfs(int t) {
    if (t == n + 1) {
        for (int i = 1; i <= n; ++i) putchar(val[i] == 1 ? '(' : ')');
        putchar('\n');
        exit(0);
    }
    if (val[t]) {
        now += val[t];
        dfs(t + 1);
        now -= val[t];
        return;
    }
    val[t] = 1;
    if (check()) {
        now += val[t];
        dfs(t + 1);
        now -= val[t];
    }
    val[t] = -val[t];
    if (check()) {
        now += val[t];
        dfs(t + 1);
        now -= val[t];
    }
    val[t] = 0;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> p[i];
    for (int i = 1; i <= n; ++i) {
        if (bel[i]) continue;
        bel[i] = i; k[i] = 1;
        for (int j = i; p[j] != i; j = p[j]) {
            bel[p[j]] = i;
            k[p[j]] = -k[j];
        }
        if (p[p[i]] == i) {
            val[i] = 1;
            val[p[i]] = -1;
        }
    }
    dfs(1);
    return 0;
}
// Time: O(2^{n/4} n), Memory: O(n)
