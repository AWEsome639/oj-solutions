#include <bits/stdc++.h>
using namespace std;

int cnt[20];
int ans;

bool allZero() {
    for (int i = 3; i <= 17; i++) if (cnt[i]) return false;
    return true;
}

void dfs(int dep) {
    if (dep >= ans) return;
    if (allZero()) { ans = dep; return; }

    // single straight
    for (int i = 3; i <= 15; i++) {
        int j = i;
        while (j <= 15 && cnt[j] >= 1) j++;
        if (j - i >= 5) {
            for (int k = i; k < j; k++) cnt[k]--;
            dfs(dep + 1);
            for (int k = i; k < j; k++) cnt[k]++;
        }
    }
    // double straight
    for (int i = 3; i <= 15; i++) {
        int j = i;
        while (j <= 15 && cnt[j] >= 2) j++;
        if (j - i >= 3) {
            for (int k = i; k < j; k++) cnt[k] -= 2;
            dfs(dep + 1);
            for (int k = i; k < j; k++) cnt[k] += 2;
        }
    }
    // triple straight
    for (int i = 3; i <= 15; i++) {
        int j = i;
        while (j <= 15 && cnt[j] >= 3) j++;
        if (j - i >= 2) {
            for (int k = i; k < j; k++) cnt[k] -= 3;
            dfs(dep + 1);
            for (int k = i; k < j; k++) cnt[k] += 3;
        }
    }
    // four with two singles or two pairs, then plain bomb
    for (int i = 3; i <= 15; i++) {
        if (cnt[i] == 4) {
            cnt[i] = 0;
            // carry two singles
            for (int j = 3; j <= 17; j++) {
                if (cnt[j] >= 1) {
                    cnt[j]--;
                    for (int k = j; k <= 17; k++) {
                        if (cnt[k] >= 1) { cnt[k]--; dfs(dep + 1); cnt[k]++; }
                    }
                    cnt[j]++;
                }
            }
            // carry two pairs
            for (int j = 3; j <= 15; j++) {
                if (cnt[j] >= 2) {
                    cnt[j] -= 2;
                    for (int k = j; k <= 15; k++) {
                        if (cnt[k] >= 2) { cnt[k] -= 2; dfs(dep + 1); cnt[k] += 2; }
                    }
                    cnt[j] += 2;
                }
            }
            dfs(dep + 1);
            cnt[i] = 4;
        }
    }
    // triple with single or pair
    for (int i = 3; i <= 15; i++) {
        if (cnt[i] >= 3) {
            cnt[i] -= 3;
            for (int j = 3; j <= 17; j++) {
                if (cnt[j] >= 1) { cnt[j]--; dfs(dep + 1); cnt[j]++; }
            }
            for (int j = 3; j <= 15; j++) {
                if (cnt[j] >= 2) { cnt[j] -= 2; dfs(dep + 1); cnt[j] += 2; }
            }
            cnt[i] += 3;
        }
    }
    // three only
    for (int i = 3; i <= 15; i++) {
        if (cnt[i] >= 3) { cnt[i] -= 3; dfs(dep + 1); cnt[i] += 3; }
    }
    // pair
    for (int i = 3; i <= 15; i++) {
        if (cnt[i] >= 2) { cnt[i] -= 2; dfs(dep + 1); cnt[i] += 2; }
    }
    // rocket
    if (cnt[16] && cnt[17]) {
        cnt[16]--; cnt[17]--;
        dfs(dep + 1);
        cnt[16]++; cnt[17]++;
    }
    // single
    for (int i = 3; i <= 17; i++) {
        if (cnt[i] >= 1) { cnt[i]--; dfs(dep + 1); cnt[i]++; }
    }
}

int main() {
    int T, N;
    scanf("%d %d", &T, &N);
    while (T--) {
        memset(cnt, 0, sizeof(cnt));
        for (int i = 0; i < N; i++) {
            int a, b;
            scanf("%d %d", &a, &b);
            if (a == 0) {
                if (b == 1) cnt[16]++;
                else cnt[17]++;
            } else if (a == 1) {
                cnt[14]++;
            } else if (a == 2) {
                cnt[15]++;
            } else {
                cnt[a]++;
            }
        }
        ans = N;
        dfs(0);
        printf("%d\n", ans);
    }
    return 0;
}
// Time: O(exponential in hand size), Memory: O(1)
