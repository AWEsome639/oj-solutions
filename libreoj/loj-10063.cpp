// LibreOJ #10063 「一本通 2.4 练习 6」文本生成器 (JSOI 2007)
// AC 自动机 + DP
// 答案 = 26^M - (不含任何单词的长度 M 串个数), 均对 10007 取模
// 不含单词的串: 在 AC 自动机上走, 任何时刻都不能落在
//   「单词结尾」或「fail 链上存在单词结尾」的节点 (建 fail 时下传标记)
#include <cstdio>
#include <cstring>
#include <queue>

static const int MOD = 10007;
static const int MAXNODE = 20000;  // N<=60, 单词长度<=100 => 至多 6001 个节点

static int nxt[MAXNODE][26];  // 建完 fail 后变成完整的转移表 (trie 图)
static int failNode[MAXNODE];
static bool bad[MAXNODE];     // 该节点 / 其 fail 链上是单词结尾
static int dp[MAXNODE];
static int ndp[MAXNODE];

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;

    int cnt = 0;  // 根为 0
    for (int i = 0; i < N; i++) {
        char s[1024];
        if (scanf("%1023s", s) != 1) break;
        int p = 0;
        for (int k = 0; s[k] != '\0'; k++) {
            int c = s[k] - 'A';
            if (c < 0 || c > 25) continue;  // 题面保证只有大写字母, 容错
            if (nxt[p][c] == 0) {
                nxt[p][c] = ++cnt;
            }
            p = nxt[p][c];
        }
        bad[p] = true;
    }

    // BFS 建 fail, 同时把 trie 补成完整转移表, 并下传 bad 标记
    std::queue<int> q;
    for (int c = 0; c < 26; c++) {
        int u = nxt[0][c];
        if (u != 0) {
            failNode[u] = 0;
            q.push(u);
        }
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (bad[failNode[u]]) bad[u] = true;  // 关键: fail 链上的单词标记下传
        for (int c = 0; c < 26; c++) {
            int v = nxt[u][c];
            if (v != 0) {
                failNode[v] = nxt[failNode[u]][c];
                q.push(v);
            } else {
                nxt[u][c] = nxt[failNode[u]][c];  // failNode[u] 所在行已补全
            }
        }
    }
    if (bad[0]) {  // 理论上不会发生 (单词非空)
        printf("0\n");
        return 0;
    }

    // dp[u] = 当前长度下, 走出一条不含任何单词的路径且停在 u 的方案数
    dp[0] = 1;
    for (int step = 0; step < M; step++) {
        memset(ndp, 0, sizeof(int) * (size_t)(cnt + 1));
        for (int u = 0; u <= cnt; u++) {
            if (dp[u] == 0 || bad[u]) continue;
            int val = dp[u];
            for (int c = 0; c < 26; c++) {
                int v = nxt[u][c];
                if (bad[v]) continue;
                int t = ndp[v] + val;
                if (t >= MOD) t -= MOD;
                ndp[v] = t;
            }
        }
        for (int u = 0; u <= cnt; u++) dp[u] = ndp[u];
    }

    int safe = 0;  // 不含任何单词的长度 M 串个数
    for (int u = 0; u <= cnt; u++) {
        if (bad[u]) continue;
        safe += dp[u];
        if (safe >= MOD) safe -= MOD;
    }

    long long total = 1;  // 26^M mod 10007
    for (int i = 0; i < M; i++) total = total * 26 % MOD;

    int ans = (int)((total - safe) % MOD);
    if (ans < 0) ans += MOD;
    printf("%d\n", ans);
    return 0;
}
