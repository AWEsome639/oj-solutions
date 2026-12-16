#include <bits/stdc++.h>
using namespace std;

// 6043 「雅礼集训 2017 Day7」蛐蛐国的修墙方案
// 度数=1 等价于排列每个环上括号必须交替出现（每个点：自身出边 + 前驱入边 = 1）。
// 因此奇环无解（输入保证有解），每个偶环恰有两个方向。
// 二元环固定“较小位置为 '('”：两种方向对前缀和的贡献只差 2，前者逐点支配后者。
// 其余偶环至多 n/4=25 个。按“环内最小位置”升序 DFS 两个方向：
// 给当前环定方向后，下一个环最小位置之前的所有位置所属的环都已确定，
// 可逐位检查前缀和；一旦为负立即剪枝，找到合法序列立即输出。

static const int MAXN = 105;
int n;
int p[MAXN];
int cycId[MAXN], baseSign[MAXN];
int orient[60];
int cycMin[60], cycLen[60];
int order[60], blockR[60], C;
bool done;

static void dfs(int li, int balance) {
    if (done) return;
    if (li == C) {
        char out[MAXN];
        for (int pos = 1; pos <= n; ++pos)
            out[pos - 1] = (orient[cycId[pos]] * baseSign[pos] > 0 ? '(' : ')');
        out[n] = '\n';
        fwrite(out, 1, n + 1, stdout);
        done = true;
        return;
    }
    int c = order[li];
    int L = cycMin[c], R = blockR[li];
    if (cycLen[c] == 2) {
        // fixed to +1
        int b = balance;
        bool ok = true;
        for (int pos = L; pos <= R; ++pos) {
            b += orient[cycId[pos]] * baseSign[pos];
            if (b < 0) { ok = false; break; }
        }
        if (ok) dfs(li + 1, b);
        return;
    }
    for (int t = 0; t < 2; ++t) {
        int s = (t == 0 ? 1 : -1);
        orient[c] = s;
        int b = balance;
        bool ok = true;
        for (int pos = L; pos <= R; ++pos) {
            b += orient[cycId[pos]] * baseSign[pos];
            if (b < 0) { ok = false; break; }
        }
        if (ok) {
            dfs(li + 1, b);
            if (done) return;
        }
    }
    orient[c] = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> n)) return 0;
    for (int i = 1; i <= n; ++i) cin >> p[i];
    vector<char> vis(n + 1, 0);
    vector<int> mins;
    for (int i = 1; i <= n; ++i) {
        if (vis[i]) continue;
        int mn = i, x = i;
        do { if (x < mn) mn = x; x = p[x]; } while (x != i);
        int cid = (int)mins.size();
        int sign = 1;
        x = mn;
        int len = 0;
        do {
            vis[x] = 1;
            cycId[x] = cid;
            baseSign[x] = sign;
            sign = -sign;
            ++len;
            x = p[x];
        } while (x != mn);
        if (len & 1) return 0; // odd cycle: no valid wall (not in test data)
        cycMin[cid] = mn;
        cycLen[cid] = len;
        orient[cid] = (len == 2 ? 1 : 0);
        mins.push_back(mn);
    }
    C = (int)mins.size();
    vector<int> idxs(C);
    for (int i = 0; i < C; ++i) idxs[i] = i;
    sort(idxs.begin(), idxs.end(), [](int a, int b) { return cycMin[a] < cycMin[b]; });
    for (int i = 0; i < C; ++i) order[i] = idxs[i];
    for (int i = 0; i < C; ++i)
        blockR[i] = (i + 1 < C ? cycMin[order[i + 1]] - 1 : n);
    done = false;
    dfs(0, 0);
    return 0;
}
