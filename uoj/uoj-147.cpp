// UOJ #147 【NOIP2015】斗地主
// 形态：附件只有 ex_landlords*.in/.ans（无 .h + grader.cpp）=> 标准 IO，必须有 main
// 做法：DFS 枚举顺子（单顺/双顺/三顺），叶子用贪心处理 炸弹/四带二/三带一/三带二/对/单/火箭
#include <cstdio>
#include <cstring>
#include <algorithm>

int T, n, ans;
int cnt[20]; // 下标: 3..14 => 3..A, 15 => 2, 16 => 小王, 17 => 大王

static inline int valId(int a, int b) {
    if (a == 0) return (b == 1) ? 16 : 17; // 小王 / 大王
    if (a == 1) return 14;                 // A
    if (a == 2) return 15;                 // 2
    return a;                              // 3..13
}

// 只剩单/对/三/炸/火箭时的最少次数（不含顺子）
int evalRemain() {
    int c[20];
    memcpy(c, cnt, sizeof(c));
    int res = 0;
    if (c[16] > 0 && c[17] > 0) { // 火箭
        c[16]--; c[17]--;
        res++;
    }
    int b[5] = {0, 0, 0, 0, 0};
    for (int i = 3; i <= 17; i++) b[c[i]]++;

    while (b[4] > 0 && b[1] >= 2) { b[4]--; b[1] -= 2; res++; } // 四带二（两单）
    while (b[4] > 0 && b[2] >= 2) { b[4]--; b[2] -= 2; res++; } // 四带二（两对）
    while (b[3] > 0 && b[1] >= 1) { b[3]--; b[1]--; res++; }    // 三带一
    while (b[3] > 0 && b[2] >= 1) { b[3]--; b[2]--; res++; }    // 三带二
    res += b[1] + b[2] + b[3] + b[4];                           // 余下单/对/三/炸各一次
    return res;
}

void dfs(int step) {
    if (step >= ans) return;
    int cur = step + evalRemain();
    if (cur < ans) ans = cur;

    int i, j, k, p;

    // 单顺子：>=5 张连续单牌，3..14（不含 2 和双王）
    for (i = 3; i <= 14; i++) {
        if (cnt[i] < 1) continue;
        j = i;
        while (j <= 14 && cnt[j] >= 1) j++;
        for (k = j - 1; k - i + 1 >= 5; k--) {
            for (p = i; p <= k; p++) cnt[p]--;
            dfs(step + 1);
            for (p = i; p <= k; p++) cnt[p]++;
        }
    }

    // 双顺子：>=3 对连续
    for (i = 3; i <= 14; i++) {
        if (cnt[i] < 2) continue;
        j = i;
        while (j <= 14 && cnt[j] >= 2) j++;
        for (k = j - 1; k - i + 1 >= 3; k--) {
            for (p = i; p <= k; p++) cnt[p] -= 2;
            dfs(step + 1);
            for (p = i; p <= k; p++) cnt[p] += 2;
        }
    }

    // 三顺子：>=2 组连续三张
    for (i = 3; i <= 14; i++) {
        if (cnt[i] < 3) continue;
        j = i;
        while (j <= 14 && cnt[j] >= 3) j++;
        for (k = j - 1; k - i + 1 >= 2; k--) {
            for (p = i; p <= k; p++) cnt[p] -= 3;
            dfs(step + 1);
            for (p = i; p <= k; p++) cnt[p] += 3;
        }
    }
}

int main() {
    if (scanf("%d %d", &T, &n) != 2) return 0;
    while (T--) {
        memset(cnt, 0, sizeof(cnt));
        for (int i = 0; i < n; i++) {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2) return 0;
            cnt[valId(a, b)]++;
        }
        ans = n; // 上界：全部单出
        dfs(0);
        printf("%d\n", ans);
    }
    return 0;
}
